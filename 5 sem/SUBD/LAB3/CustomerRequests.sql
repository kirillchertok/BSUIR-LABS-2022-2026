--Получение данных

SELECT * FROM Customers;

SELECT * FROM Customers WHERE registration_date > '2024-01-01';

SELECT * FROM Customers WHERE role_id = 2;

--Добавление данных

INSERT INTO Customers (login, password, email, name, surname, registration_date, role_id, profile_id)
VALUES ('newuser', 'newuserpass', 'newuser@mail.com', 'New', 'User', '2024-11-03', 3, NULL);

--Обновление данных

UPDATE Customers SET email = 'updatedemail@mail.com' WHERE login = 'newuser';

UPDATE Customers SET role_id = 1 WHERE login = 'newuser';

UPDATE Customers SET registration_date = '2024-11-05' WHERE login = 'newuser';


--Удаление данных

DELETE FROM Customers WHERE customer_id = 5;

DELETE FROM Customers WHERE role_id = 3;

DELETE FROM Customers WHERE email = 'newuser@mail.com';


--"Усложненный запрос"

SELECT c.name, c.surname, p.address, r.role_name 
FROM Customers c
JOIN Profiles p ON c.profile_id = p.profile_id
JOIN Roles r ON c.role_id = r.role_id
WHERE c.registration_date > '2024-01-01';