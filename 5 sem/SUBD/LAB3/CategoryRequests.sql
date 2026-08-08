--Получение данных

SELECT * FROM Roles;

SELECT role_description FROM Roles WHERE role_name = 'admin';

SELECT * FROM Roles WHERE role_id > 1;

--Добавление данных

INSERT INTO Roles (role_name, role_description) VALUES ('manager', 'Manager role');

--Обновление данных

UPDATE Roles SET role_description = 'Updated user role' WHERE role_name = 'user';

UPDATE Roles SET role_name = 'employee' WHERE role_name = 'worker';

UPDATE Roles SET role_id = role_id + 1 WHERE role_name = 'admin';

--Удаление данных

DELETE FROM Roles WHERE role_name = 'guest';

DELETE FROM Roles WHERE role_id = 4;

--"Усложненный запрос"

SELECT c.name, c.surname, r.role_name 
FROM Customers c
JOIN Roles r ON c.role_id = r.role_id
WHERE r.role_name = 'admin';