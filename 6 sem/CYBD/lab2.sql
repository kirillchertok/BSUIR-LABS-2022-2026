CREATE TABLE GROUPS (
    ID NUMBER PRIMARY KEY,
    NAME VARCHAR2(100),
    C_VAL NUMBER DEFAULT 0
);

CREATE TABLE STUDENTS (
    ID NUMBER PRIMARY KEY,
    NAME VARCHAR2(100),
    GROUP_ID NUMBER
);

-- Триггер для генерации автоинкрементного ключа для таблицы GROUPS
CREATE OR REPLACE TRIGGER groups_bir
BEFORE INSERT ON GROUPS
FOR EACH ROW
BEGIN
    IF :NEW.ID IS NULL THEN
        SELECT groups_seq.NEXTVAL INTO :NEW.ID FROM DUAL;
    END IF;
END;
/

-- Триггер для генерации автоинкрементного ключа для таблицы STUDENTS
CREATE OR REPLACE TRIGGER students_bir
BEFORE INSERT ON STUDENTS
FOR EACH ROW
BEGIN
    IF :NEW.ID IS NULL THEN
        SELECT students_seq.NEXTVAL INTO :NEW.ID FROM DUAL;
    END IF;
END;
/

-- Триггер для проверки уникальности поля GROUP.NAME
CREATE OR REPLACE TRIGGER groups_uniq_name
BEFORE INSERT OR UPDATE ON GROUPS
FOR EACH ROW
DECLARE
    v_count NUMBER;
BEGIN
    IF INSERTING THEN
        SELECT COUNT(*) INTO v_count FROM GROUPS WHERE NAME = :NEW.NAME;
        IF v_count > 0 THEN
            RAISE_APPLICATION_ERROR(-20001, 'Group name must be unique.');
        END IF;
    END IF;

    IF UPDATING AND :OLD.NAME != :NEW.NAME THEN
        SELECT COUNT(*) INTO v_count FROM GROUPS WHERE NAME = :NEW.NAME;
        IF v_count > 0 THEN
            RAISE_APPLICATION_ERROR(-20001, 'Group name must be unique.');
        END IF;
    END IF;
END;
/

CREATE OR REPLACE PACKAGE group_trigger_pkg AS
    skip_update_c_val BOOLEAN := FALSE;
END group_trigger_pkg;
/

--Триггер для каскадного удаления
CREATE OR REPLACE TRIGGER cascade_delete_groups
BEFORE DELETE ON GROUPS
FOR EACH ROW
BEGIN
    group_trigger_pkg.skip_update_c_val := TRUE;

    DELETE FROM STUDENTS WHERE GROUP_ID = :OLD.ID;

    group_trigger_pkg.skip_update_c_val := FALSE;
END;
/

-- Триггер для журналирования действий над таблицей STUDENTS
CREATE TABLE STUDENTS_AUDIT (
    ID NUMBER,
    NAME VARCHAR2(100),
    GROUP_ID NUMBER,
    ACTION VARCHAR2(10),
    ACTION_DATE TIMESTAMP DEFAULT SYSTIMESTAMP
);

CREATE OR REPLACE TRIGGER students_audit_trg
AFTER INSERT OR UPDATE OR DELETE ON STUDENTS
FOR EACH ROW
BEGIN
    IF INSERTING THEN
        INSERT INTO STUDENTS_AUDIT (ID, NAME, GROUP_ID, ACTION, ACTION_DATE)
        VALUES (:NEW.ID, :NEW.NAME, :NEW.GROUP_ID, 'INSERT', SYSTIMESTAMP);
    ELSIF UPDATING THEN
        INSERT INTO STUDENTS_AUDIT (ID, NAME, GROUP_ID, ACTION, ACTION_DATE)
        VALUES (:NEW.ID, :NEW.NAME, :NEW.GROUP_ID, 'UPDATE', SYSTIMESTAMP);
    ELSIF DELETING THEN
        INSERT INTO STUDENTS_AUDIT (ID, NAME, GROUP_ID, ACTION, ACTION_DATE)
        VALUES (:OLD.ID, :OLD.NAME, :OLD.GROUP_ID, 'DELETE', SYSTIMESTAMP);
    END IF;
END;
/

-- Процедура для восстановления информации на указанный временной момент
CREATE OR REPLACE PROCEDURE RestoreStudents(to_time IN TIMESTAMP) IS
BEGIN
    FOR rec IN (
        SELECT * FROM STUDENTS_AUDIT
        WHERE ACTION_DATE > to_time
        ORDER BY ACTION_DATE DESC
        ) LOOP
            IF rec.ACTION = 'INSERT' THEN
                DELETE FROM STUDENTS WHERE ID = rec.ID;
            ELSIF rec.ACTION = 'DELETE' THEN
                INSERT INTO STUDENTS(ID, NAME, GROUP_ID)
                VALUES (rec.ID, rec.NAME, rec.GROUP_ID);
            ELSIF rec.ACTION = 'UPDATE' THEN
                UPDATE STUDENTS
                SET NAME = (
                    SELECT NAME
                    FROM STUDENTS_AUDIT
                    WHERE ID = rec.ID AND ACTION_DATE <= to_time
                    ORDER BY ACTION_DATE DESC FETCH FIRST 1 ROWS ONLY
                ),
                    GROUP_ID = (
                        SELECT GROUP_ID
                        FROM STUDENTS_AUDIT
                        WHERE ID = rec.ID AND ACTION_DATE <= to_time
                        ORDER BY ACTION_DATE DESC FETCH FIRST 1 ROWS ONLY
                    )
                WHERE ID = rec.ID;
            END IF;
        END LOOP;
END;
/

--Триггер для контроля значения C_VAL
CREATE OR REPLACE TRIGGER update_group_count
AFTER INSERT OR DELETE OR UPDATE OF GROUP_ID ON STUDENTS
FOR EACH ROW
BEGIN
    IF group_trigger_pkg.skip_update_c_val THEN
        RETURN;
    END IF;

    IF INSERTING THEN
        UPDATE GROUPS SET C_VAL = C_VAL + 1 WHERE ID = :NEW.GROUP_ID;
    ELSIF DELETING THEN
        UPDATE GROUPS SET C_VAL = C_VAL - 1 WHERE ID = :OLD.GROUP_ID;
    ELSIF UPDATING THEN
        IF :OLD.GROUP_ID != :NEW.GROUP_ID THEN
            UPDATE GROUPS SET C_VAL = C_VAL - 1 WHERE ID = :OLD.GROUP_ID;
            UPDATE GROUPS SET C_VAL = C_VAL + 1 WHERE ID = :NEW.GROUP_ID;
        END IF;
    END IF;
END;
/

UPDATE STUDENTS SET GROUP_ID = 1 WHERE ID = 6;


--Тесты

--Вставка последовательностей
CREATE SEQUENCE groups_seq START WITH 1 INCREMENT BY 1;
CREATE SEQUENCE students_seq START WITH 1 INCREMENT BY 1;

-- Вставка данных в таблицу GROUPS
INSERT INTO GROUPS (NAME) VALUES ('Group A');
INSERT INTO GROUPS (NAME) VALUES ('Group B');
INSERT INTO GROUPS (NAME) VALUES ('Group С');

-- Вставка данных в таблицу STUDENTS
INSERT INTO STUDENTS (NAME, GROUP_ID) VALUES ('Student 1', 1);
INSERT INTO STUDENTS (NAME, GROUP_ID) VALUES ('Student 2', 1);
INSERT INTO STUDENTS (NAME, GROUP_ID) VALUES ('Student 3', 2);
INSERT INTO STUDENTS (NAME, GROUP_ID) VALUES ('Student 4', 2);
INSERT INTO STUDENTS (NAME, GROUP_ID) VALUES ('Student 5', 3);
INSERT INTO STUDENTS (NAME, GROUP_ID) VALUES ('Student 6', 3);

-- Проверка данных
SELECT * FROM GROUPS;
SELECT * FROM STUDENTS;
SELECT * FROM STUDENTS_AUDIT;

--Очистка данных
TRUNCATE TABLE GROUPS;
TRUNCATE TABLE STUDENTS;
TRUNCATE TABLE STUDENTS_AUDIT;

-- Удаление последовательностей
DROP SEQUENCE groups_seq;
DROP SEQUENCE students_seq;

--Удаление триггеров
DROP TRIGGER update_group_count;
DROP TRIGGER students_audit_trg;
DROP TRIGGER groups_uniq_name;
DROP TRIGGER students_bir;
DROP TRIGGER groups_bir;

--Удаление таблиц
DROP TABLE GROUPS;
DROP TABLE STUDENTS;
DROP TABLE STUDENTS_AUDIT;

-- Удаление группы
DELETE FROM GROUPS WHERE ID = 1;

--Удаление студента
DELETE FROM STUDENTS WHERE ID = 6;

-- Восстановление данных на момент до удаления
BEGIN
    RestoreStudents(SYSTIMESTAMP - INTERVAL '2' MINUTE);
END;
/

--

CREATE USER C##MY_USER IDENTIFIED BY a2CVuhrkd8;
GRANT CONNECT, RESOURCE TO C##MY_USER;
ALTER SESSION SET CURRENT_SCHEMA = C##MY_USER;

SELECT SYS_CONTEXT('USERENV', 'CURRENT_SCHEMA') AS CURRENT_SCHEMA FROM DUAL;
SELECT USER FROM DUAL;
SELECT USERNAME FROM ALL_USERS;
SELECT TABLE_NAME FROM USER_TABLES;

ALTER USER C##MY_USER QUOTA UNLIMITED ON USERS;