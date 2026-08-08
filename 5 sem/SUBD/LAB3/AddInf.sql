INSERT INTO Roles (role_name, role_description) VALUES 
('admin', 'Administrator role'), 
('user', 'Regular user role'),
('worker', 'Worker role');

INSERT INTO Categories (category_name) VALUES
('Cakes'),
('Pastries'),
('Cookies');

ALTER TABLE Customers ALTER COLUMN profile_id DROP NOT NULL;
ALTER TABLE Profiles ALTER COLUMN customer_id DROP NOT NULL;

INSERT INTO Customers (login, password, email, name, surname, registration_date, role_id, profile_id) VALUES 
('user1', 'pass1', 'user1@mail.com', 'Kirill', 'Chertok', '2024-10-17', 1, NULL),
('user2', 'pass2', 'user2@mail.com', 'Pavel', 'Admetko', '2024-10-18', 2, NULL),
('user3', 'pass3', 'user3@mail.com', 'Athur', 'Supron', '2024-10-19', 3, NULL);

INSERT INTO Profiles (address, phone_number, birthday, gender, customer_id) VALUES 
('123 Street', '+375291111111', '2005-03-25', TRUE, NULL),
('456 Street', '+375292222222', '2005-07-27', TRUE, NULL),
('789 Street', '+375293333333', '2005-03-01', TRUE, NULL);

UPDATE Profiles SET customer_id = 1 WHERE phone_number = '375291111111';
UPDATE Profiles SET customer_id = 2 WHERE phone_number = '375292222222';
UPDATE Profiles SET customer_id = 3 WHERE phone_number = '375293333333';

UPDATE Customers SET profile_id = 1 WHERE login = 'user1';
UPDATE Customers SET profile_id = 2 WHERE login = 'user2';
UPDATE Customers SET profile_id = 3 WHERE login = 'user3';


INSERT INTO Orders (order_date, order_sum, order_status, customer_id) VALUES
('2024-02-01', 50.00, 'Pending', 1),
('2024-02-02', 75.50, 'Shipped', 2),
('2024-02-03', 30.00, 'Canceled', 3);

INSERT INTO Order_Statuses (previous_status, current_status, change_date, customer_id, order_id) VALUES
('Pending', 'Shipped', '2024-02-02 15:00:00', 2, 2),
('Pending', 'Cancelled', '2024-02-04 12:00:00', 3, 3);

INSERT INTO Products (product_name, price, product_description, product_weight, amount_on_storehouse, receipt, category_id) VALUES
('Chocolate Cake', 29.99, 'Rich chocolate cake with ganache frosting', 1.5, 20, 'Chocolate cake receipt', 1),
('Croissant', 2.50, 'Flaky and buttery croissant', 0.1, 50, 'Croissant receipt', 2),
('Oatmeal Cookies', 1.99, 'Delicious oatmeal cookies with raisins', 0.05, 100, 'Cookie receipt', 3);

INSERT INTO Order_Products (amount, price_when_bought, product_id, order_id) VALUES
(1, 29.99, 1, 1),
(3, 2.50, 2, 2),
(5, 1.99, 3, 3);

INSERT INTO Ingredients (ingredient_name, amount_on_storehouse) VALUES
('Flour', 200),
('Sugar', 150),
('Butter', 100);

INSERT INTO Product_Ingredients (ingredient_amount, product_id, ingredient_id) VALUES
(2, 1, 1),
(1, 2, 2),
(1, 3, 3);

INSERT INTO ActionLogs (action_name, action_date, action_description, customer_id) VALUES
('Order Placed', '2024-01-01 08:00:00', 'Customer placed an order', 1),
('Order Confirmed', '2024-02-01 10:00:00', 'Order has been confirmed', 1),
('Order Cancelled', '2024-02-04 12:00:00', 'Customer cancelled the order', 3);