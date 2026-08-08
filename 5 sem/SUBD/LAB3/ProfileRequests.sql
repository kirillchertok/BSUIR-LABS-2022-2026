--Получение данных

SELECT * FROM Profiles;

SELECT * FROM Profiles WHERE birthday > '2000-01-01';

SELECT * FROM Profiles WHERE gender = TRUE;


--Добавление данных

INSERT INTO Profiles (address, phone_number, birthday, gender) VALUES 
('Street 123', '+375291234567', '1990-05-15', TRUE);

--Обновление данных

UPDATE Profiles SET address = 'New Street 789' WHERE profile_id = 1;

UPDATE Profiles SET phone_number = '+375293333444' WHERE profile_id = 2;

UPDATE Profiles SET birthday = '2001-01-01' WHERE profile_id = 3;


--Удаление данных

DELETE FROM Profiles WHERE profile_id = 3;

DELETE FROM Profiles WHERE address IS NULL;

DELETE FROM Profiles WHERE phone_number = '+375293333444';


--"Усложненный запрос"

SELECT c.name, c.surname, p.address, o.order_date, o.order_sum
FROM Customers c
JOIN Profiles p ON c.profile_id = p.profile_id
JOIN Orders o ON c.customer_id = o.customer_id
WHERE o.order_sum > 30;