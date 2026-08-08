--Получение данных

SELECT * FROM Orders;

SELECT * FROM Orders WHERE order_status = 'Pending';

SELECT * FROM Orders WHERE order_date = '2024-02-02';

--Добавление данных

INSERT INTO Orders (order_date, order_sum, order_status, customer_id) VALUES 
('2024-11-05', 60.00, 'Pending', 1);

INSERT INTO Orders (order_date, order_sum, order_status) VALUES 
('2024-11-06', 100.00, 'Shipped');

--Обновление данных

UPDATE Orders SET order_status = 'Shipped' WHERE order_id = 1;

UPDATE Orders SET order_sum = 80.00 WHERE order_id = 2;

UPDATE Orders SET order_date = '2024-11-08' WHERE order_id = 3;

--Удаление данных

DELETE FROM Orders WHERE order_id = 3;

DELETE FROM Orders WHERE order_status = 'Canceled';

DELETE FROM Orders WHERE order_sum < 50;


--"Усложненный запрос"

SELECT c.name, c.surname, p.address, o.order_date, o.order_sum, o.order_status
FROM Customers c
JOIN Orders o ON c.customer_id = o.customer_id
JOIN Profiles p ON c.profile_id = p.profile_id
WHERE o.order_status = 'Pending' AND o.order_sum > 30;

DO $$
DECLARE
    prev_status CHAR(10);
BEGIN
    SELECT order_status INTO prev_status 
    FROM Orders 
    WHERE order_id = 1; 

    UPDATE Orders
    SET order_status = 'Shipped'
    WHERE order_id = 1;

    INSERT INTO Order_Statuses (previous_status, current_status, change_date, customer_id, order_id)
    VALUES (
        prev_status,
        'Shipped',
        NOW(),
        (SELECT customer_id FROM Orders WHERE order_id = 1),
        1
    );
END $$;
