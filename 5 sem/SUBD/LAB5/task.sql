CREATE OR REPLACE FUNCTION update_order_sum()
RETURNS TRIGGER AS $$
BEGIN
    UPDATE Orders
    SET order_sum = (
        SELECT SUM(amount * price_when_bought)
        FROM Order_products
        WHERE order_id = NEW.order_id
    )
    WHERE order_id = NEW.order_id;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_update_order_sum
AFTER INSERT OR UPDATE ON Order_products
FOR EACH ROW
EXECUTE FUNCTION update_order_sum();

-----------------------------------------

CREATE OR REPLACE FUNCTION log_user_action()
RETURNS TRIGGER AS $$
BEGIN
    INSERT INTO ActionLogs(action_name, action_date, action_description, customer_id)
    VALUES (TG_OP, CURRENT_TIMESTAMP, CONCAT('Operation on table: ', TG_TABLE_NAME), NEW.customer_id);
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_log_user_action
AFTER INSERT OR UPDATE OR DELETE ON Customers
FOR EACH ROW
EXECUTE FUNCTION log_user_action();

------------------------------------------

CREATE OR REPLACE FUNCTION validate_order_status()
RETURNS TRIGGER AS $$
BEGIN
    IF (NEW.current_status NOT IN ('Created', 'Processing', 'Shipped', 'Completed', 'Canceled')) THEN
        RAISE EXCEPTION 'Invalid order status: %', NEW.current_status;
    END IF;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE OR REPLACE TRIGGER trg_validate_order_status
BEFORE INSERT OR UPDATE ON Order_Statuses
FOR EACH ROW
EXECUTE FUNCTION validate_order_status();

--------------------------------------------

CREATE OR REPLACE FUNCTION create_initial_order_status()
RETURNS TRIGGER AS $$
BEGIN
    INSERT INTO Order_Statuses (previous_status, current_status, change_date, order_id, customer_id)
    VALUES (
        'Created',       
        'Processing',      
        CURRENT_TIMESTAMP,
        NEW.order_id,         
        NEW.customer_id 
    );

    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE OR REPLACE TRIGGER trg_create_initial_order_status
AFTER INSERT ON "orders"
FOR EACH ROW
EXECUTE FUNCTION create_initial_order_status();

--------------------------------------------

CREATE OR REPLACE FUNCTION update_existing_order_status()
RETURNS TRIGGER AS $$
BEGIN
    UPDATE Order_Statuses
    SET
        previous_status = current_status,
        current_status = NEW.order_status,
        change_date = CURRENT_TIMESTAMP
    WHERE order_id = NEW.order_id;

    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE OR REPLACE TRIGGER trg_update_existing_order_status
AFTER UPDATE OF order_status ON "orders"
FOR EACH ROW
EXECUTE FUNCTION update_existing_order_status();

--------------------------------------------

CREATE OR REPLACE PROCEDURE add_new_order(
    IN customer_id INT,
	IN order_sum DECIMAL,
    IN product_ids INT[],
    IN amounts INT[],
    IN prices DECIMAL[]
)
LANGUAGE plpgsql
AS $$
DECLARE
    new_order_id INT;
BEGIN
    INSERT INTO Orders (order_date, order_sum, order_status, customer_id)
    VALUES (CURRENT_DATE, order_sum, 'Processing', customer_id)
    RETURNING order_id INTO new_order_id;

    FOR i IN 1..array_length(product_ids, 1) LOOP
        INSERT INTO Order_products (order_id, product_id, amount, price_when_bought)
        VALUES (new_order_id, product_ids[i], amounts[i], prices[i]);
    END LOOP;

END;
$$;

-------------------------------------------

CREATE OR REPLACE FUNCTION get_popular_products(
    top_limit INT
)
RETURNS TABLE(product_id INT, product_name TEXT, order_count INT)
LANGUAGE plpgsql
AS $$
BEGIN
    RETURN QUERY
    SELECT 
        p.product_id AS product_id,
        p.product_name::TEXT AS product_name,
        COUNT(op.product_id)::INT AS order_count
    FROM 
        Order_products op
    JOIN 
        Products p ON p.product_id = op.product_id
    JOIN 
        Orders o ON o.order_id = op.order_id
    WHERE 
        o.order_date >= (CURRENT_DATE - INTERVAL '1 month')
    GROUP BY 
        p.product_id, p.product_name
    ORDER BY 
        order_count DESC
    LIMIT top_limit;
END;
$$;

--------------------------------------------------

CREATE OR REPLACE FUNCTION get_sales_summary()
RETURNS TABLE(total_sales NUMERIC, average_check NUMERIC, total_orders INT)
LANGUAGE plpgsql
AS $$
BEGIN
    RETURN QUERY
    SELECT 
        SUM(Orders.order_sum) AS total_sales,
        AVG(Orders.order_sum) AS average_check,
        COUNT(Orders.order_id)::INT AS total_orders
    FROM 
        Orders
    WHERE 
        Orders.order_date >= (CURRENT_DATE - INTERVAL '1 month');
END;
$$;

-------------------------------------------------

CREATE OR REPLACE FUNCTION get_product_sales()
RETURNS TABLE (
    product_id INT,
    product_name TEXT,
    total_sold NUMERIC
)
LANGUAGE plpgsql
AS $$
BEGIN
    RETURN QUERY
    SELECT 
        p.id AS product_id,
        p.name AS product_name,
        SUM(op.amount) AS total_sold
    FROM 
        Order_products op
    JOIN 
        Products p ON p.id = op.product_id
    JOIN 
        Orders o ON o.id = op.order_id
    WHERE 
        o.order_date >= (CURRENT_DATE - INTERVAL '1 month')
    GROUP BY 
        p.id, p.name
    ORDER BY 
        total_sold DESC;
END;
$$;

-------------------------------------------

SELECT
    tgname AS trigger_name,
    tgrelid::regclass AS table_name, 
    tgtype,                         
    tgfoid::regprocedure AS function_name 
FROM pg_trigger
WHERE NOT tgisinternal;

SELECT
    proname AS procedure_name,
    proowner::regrole AS owner,
    prolang::regtype AS language,
    pronargs AS num_arguments, 
    proargtypes::regtype[] AS argument_types,
    prorettype::regtype AS return_type
FROM pg_proc
WHERE pronamespace = 'public'::regnamespace 
  AND prokind = 'p';
  
SELECT
    proname AS function_name,  
    proowner::regrole AS owner,     
    prolang::regtype AS language,   
    pronargs AS num_arguments,     
    proargtypes::regtype[] AS argument_types,
    prorettype::regtype AS return_type      
FROM pg_proc
WHERE pronamespace = 'public'::regnamespace
  AND prokind = 'f';

-------------------------------------------

INSERT INTO Orders (order_date, order_sum, order_status, customer_id) VALUES (CURRENT_TIMESTAMP, 1, 'Created', 1);

INSERT INTO Order_products (order_id, product_id, amount, price_when_bought)
VALUES (8, 1, 2, 50), (8, 2, 1, 100);

SELECT * FROM Customers

UPDATE Customers SET name = 'Lox' WHERE customer_id = 1;

SELECT * FROM ActionLogs

SELECT * FROM "order_statuses"

SELECT * FROM Orders

SELECT * FROM Customers

SELECT * FROM Roles

SELECT * FROM order_products op JOIN products p ON op.product_id = p.product_id WHERE op.order_id = 14

SELECT * FROM Products

SELECT * FROM Ingredients

SELECT * FROM get_popular_products(5)

SELECT * FROM get_sales_summary();
