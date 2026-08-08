-- SELECT * 
-- FROM Customers
-- WHERE email LIKE '%user%' 
--   AND registration_date > '2024-01-01';

SELECT * 
FROM Customers
WHERE role_id IN ((SELECT role_id FROM Roles WHERE role_name IN ('admin', 'user')));

INSERT INTO Customers (login, password, email, name, surname, registration_date, role_id, profile_id) VALUES 
('user4', 'pass4', 'user4@mail.com', 'Kirill2', 'Chertok2', '2024-02-02', 1, NULL);

INSERT INTO Profiles (address, phone_number, birthday, gender, customer_id) VALUES 
('123123 Street', '+375291111111', '2006-05-23', TRUE, NULL);

UPDATE Profiles SET customer_id = 1 WHERE address = '123123 Street';

UPDATE Customers SET profile_id = 1 WHERE login = 'user4';

SELECT * FROM Roles

-- SELECT customer_id, name, surname, email 
-- FROM Customers 
-- WHERE EXISTS (
--     SELECT 1 
--     FROM Orders 
--     WHERE Orders.customer_id = Customers.customer_id 
--       AND order_status = 'Pending'
-- );

-- SELECT Customers.name, Orders.order_id, Orders.order_sum 
-- FROM Customers 
-- INNER JOIN Orders ON Customers.customer_id = Orders.customer_id;

-- SELECT Customers.name, Profiles.address 
-- FROM Customers 
-- LEFT JOIN Profiles ON Customers.customer_id = Profiles.customer_id;

-- SELECT Categories.category_name, Products.product_name 
-- FROM Categories 
-- FULL JOIN Products ON Categories.category_id = Products.category_id;

-- SELECT Customers.name, Products.product_name 
-- FROM Customers 
-- CROSS JOIN Products;

-- SELECT role_id, COUNT(customer_id) AS customer_count 
-- FROM Customers 
-- GROUP BY role_id;

-- SELECT customer_id, order_sum, 
--        SUM(order_sum) OVER (PARTITION BY customer_id) AS total_spent 
-- FROM Orders;

-- SELECT category_id, AVG(price) AS avg_price 
-- FROM Products 
-- GROUP BY category_id 
-- HAVING AVG(price) > 2;

-- SELECT product_name AS item, price 
-- FROM Products 
-- UNION 
-- SELECT ingredient_name AS item, NULL AS price 
-- FROM Ingredients;

-- SELECT name, surname 
-- FROM Customers 
-- WHERE EXISTS (
--     SELECT 1 
--     FROM Orders 
--     WHERE Orders.customer_id = Customers.customer_id 
--       AND Orders.order_sum > 10
-- );

-- INSERT INTO ActionLogs (action_name, action_date, action_description, customer_id)
-- SELECT 'Order Created', order_date, 'New order placed', customer_id 
-- FROM Orders 
-- WHERE order_date = CURRENT_DATE;

-- SELECT order_id, 
--        CASE 
--            WHEN order_sum > 100 THEN 'High' 
--            WHEN order_sum BETWEEN 50 AND 100 THEN 'Medium' 
--            ELSE 'Low' 
--        END AS order_size 
-- FROM Orders;

-- EXPLAIN SELECT * FROM Orders WHERE order_sum > 10;