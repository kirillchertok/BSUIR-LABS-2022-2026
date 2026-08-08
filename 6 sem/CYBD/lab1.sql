CREATE TABLE MyTable (
    id NUMBER,
    val NUMBER
);

DECLARE
    TYPE num_array IS TABLE OF NUMBER INDEX BY PLS_INTEGER;
    ids num_array;
    vals num_array;
BEGIN
    FOR i IN 1..10000 LOOP
        ids(i) := i;
        vals(i) := FLOOR(DBMS_RANDOM.VALUE(1, 10001));
    END LOOP;

    FORALL i IN 1..10000
        INSERT INTO MyTable (id, val) VALUES (ids(i), vals(i));
END;
/

CREATE OR REPLACE FUNCTION check_even_odd RETURN VARCHAR2 IS
    even_count NUMBER;
    odd_count NUMBER;
BEGIN
    SELECT COUNT(*) INTO even_count FROM MyTable WHERE MOD(val, 2) = 0;
    SELECT COUNT(*) INTO odd_count FROM MyTable WHERE MOD(val, 2) != 0;

    IF even_count > odd_count THEN
        RETURN 'TRUE';
    ELSIF even_count < odd_count THEN
        RETURN 'FALSE';
    ELSE
        RETURN 'EQUAL';
    END IF;
END;
/

CREATE OR REPLACE FUNCTION generate_insert_command(p_id IN NUMBER) RETURN VARCHAR2 IS
    v_val NUMBER;
    v_insert_command VARCHAR2(200);
BEGIN
    SELECT val INTO v_val FROM MyTable WHERE id = p_id;
    v_insert_command := 'INSERT INTO MyTable (id, val) VALUES (' || p_id || ', ' || v_val || ');';
    RETURN v_insert_command;
END;
/

CREATE OR REPLACE PROCEDURE insert_into_mytable(p_id IN NUMBER, p_val IN NUMBER) IS
BEGIN
    INSERT INTO MyTable (id, val) VALUES (p_id, p_val);
END;
/

CREATE OR REPLACE PROCEDURE update_mytable(p_id IN NUMBER, p_val IN NUMBER) IS
BEGIN
    UPDATE MyTable SET val = p_val WHERE id = p_id;
END;
/

CREATE OR REPLACE PROCEDURE delete_from_mytable(p_id IN NUMBER) IS
BEGIN
    DELETE FROM MyTable WHERE id = p_id;
END;
/

CREATE OR REPLACE FUNCTION calculate_total_reward(p_monthly_salary IN NUMBER, p_bonus_percent IN NUMBER) RETURN NUMBER IS
    v_total_reward NUMBER;
BEGIN
    IF p_monthly_salary IS NULL OR p_bonus_percent IS NULL OR p_bonus_percent < 0 THEN
        RAISE_APPLICATION_ERROR(-20001, 'Некорректные входные данные');
    END IF;

    v_total_reward := (1 + p_bonus_percent / 100) * 12 * p_monthly_salary;
    RETURN v_total_reward;
END;
/

SET SERVEROUTPUT ON;

BEGIN
    DBMS_OUTPUT.PUT_LINE(check_even_odd());
END;
/

BEGIN
    DBMS_OUTPUT.PUT_LINE(generate_insert_command(1));
END;
/

BEGIN
    insert_into_mytable(10001, 12345);
END;
/

BEGIN
    update_mytable(10001, 54321);
END;
/

BEGIN
    delete_from_mytable(2);
END;
/

BEGIN
    DBMS_OUTPUT.PUT_LINE(calculate_total_reward(1000, 10));
END;
/


SELECT * FROM MyTable;
SELECT COUNT(*) FROM MyTable;
TRUNCATE TABLE MyTable;

