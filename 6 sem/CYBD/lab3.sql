SELECT NAME, OPEN_MODE FROM V$PDBS;
ALTER SESSION SET CONTAINER = FREEPDB1;

CREATE USER DEV_SCHEMA IDENTIFIED BY dev_pass;
CREATE USER PROD_SCHEMA IDENTIFIED BY prod_pass;

GRANT CONNECT, RESOURCE TO DEV_SCHEMA;
GRANT CONNECT, RESOURCE TO PROD_SCHEMA;
GRANT CREATE VIEW, CREATE SYNONYM, CREATE SEQUENCE, CREATE TRIGGER TO DEV_SCHEMA;
GRANT CREATE VIEW, CREATE SYNONYM, CREATE SEQUENCE, CREATE TRIGGER TO PROD_SCHEMA;

ALTER SESSION SET CURRENT_SCHEMA = DEV_SCHEMA;
ALTER SESSION SET CURRENT_SCHEMA = PROD_SCHEMA;
ALTER SESSION SET CURRENT_SCHEMA = SYS;

ALTER USER DEV_SCHEMA QUOTA UNLIMITED ON USERS;
ALTER USER PROD_SCHEMA QUOTA UNLIMITED ON USERS;

SELECT SYS_CONTEXT('USERENV', 'CURRENT_SCHEMA') AS CURRENT_SCHEMA FROM DUAL;
SELECT USER FROM DUAL;

-- DEV ---
CREATE TABLE DEV_ONLY_TABLE (
    id NUMBER PRIMARY KEY,
    name VARCHAR2(100)
);

CREATE TABLE CHANGED_TABLE (
    id NUMBER PRIMARY KEY,
    description VARCHAR2(255)
);

CREATE TABLE SAME_TABLE (
    id NUMBER PRIMARY KEY,
    name VARCHAR2(100)
);

CREATE TABLE LOOP_A (
    id NUMBER PRIMARY KEY,
    loop_b_id NUMBER
);

CREATE TABLE LOOP_B (
    id NUMBER PRIMARY KEY,
    loop_a_id NUMBER,
    FOREIGN KEY (loop_a_id) REFERENCES LOOP_A(id)
);

ALTER TABLE LOOP_A ADD CONSTRAINT fk_loop_b FOREIGN KEY (loop_b_id) REFERENCES LOOP_B(id);

--- PROD ---
CREATE TABLE CHANGED_TABLE (
    id NUMBER PRIMARY KEY
);

CREATE TABLE SAME_TABLE (
    id NUMBER PRIMARY KEY,
    name VARCHAR2(100)
);


CREATE OR REPLACE FUNCTION GET_TABLES_LIST(schema_name VARCHAR2) RETURN SYS.ODCIVARCHAR2LIST IS
    tables_list SYS.ODCIVARCHAR2LIST := SYS.ODCIVARCHAR2LIST();
BEGIN
    SELECT CAST(COLLECT(table_name) AS SYS.ODCIVARCHAR2LIST)
    INTO tables_list
    FROM all_tables
    WHERE owner = UPPER(schema_name);
    
    RETURN tables_list;
END GET_TABLES_LIST;

CREATE OR REPLACE FUNCTION TABLE_DIFFERENT(
    dev_schema VARCHAR2, 
    prod_schema VARCHAR2, 
    table_to_compare VARCHAR2
) RETURN BOOLEAN AUTHID CURRENT_USER IS
    cnt NUMBER := 0;
BEGIN
    SELECT COUNT(*) INTO cnt
    FROM (
        SELECT column_name, data_type, data_length, data_precision, data_scale, nullable
        FROM all_tab_columns
        WHERE owner = 'DEV_SCHEMA' AND table_name = UPPER(table_to_compare)
        MINUS
        SELECT column_name, data_type, data_length, data_precision, data_scale, nullable
        FROM all_tab_columns
        WHERE owner = 'PROD_SCHEMA' AND table_name = table_to_compare
    );
    
    RETURN (cnt > 0);
END TABLE_DIFFERENT;

CREATE OR REPLACE TYPE VARCHAR2_TABLE AS TABLE OF VARCHAR2(30);

CREATE OR REPLACE FUNCTION GET_FOREIGN_KEYS(
    schema_name VARCHAR2,
    table_list VARCHAR2_TABLE
) RETURN SYS.ODCIVARCHAR2LIST AUTHID CURRENT_USER IS
    fk_list SYS.ODCIVARCHAR2LIST := SYS.ODCIVARCHAR2LIST();
BEGIN
    FOR rec IN (
        SELECT a.table_name AS child_table, 
               b.table_name AS parent_table
        FROM all_constraints a
        JOIN all_constraints b ON a.r_constraint_name = b.constraint_name
        WHERE a.constraint_type = 'R'
          AND a.owner = UPPER(schema_name)
          AND b.owner = UPPER(schema_name)
          AND a.table_name IN (SELECT * FROM TABLE(table_list))
          AND b.table_name IN (SELECT * FROM TABLE(table_list))
    ) LOOP
        fk_list.EXTEND;
        fk_list(fk_list.LAST) := rec.child_table || '->' || rec.parent_table;
    END LOOP;
    RETURN fk_list;
END GET_FOREIGN_KEYS;

CREATE OR REPLACE PROCEDURE TOPO_SORT(
    tables_list IN SYS.ODCIVARCHAR2LIST,
    dependencies IN SYS.ODCIVARCHAR2LIST,
    sorted_list OUT SYS.ODCIVARCHAR2LIST,
    cyclic_detected OUT BOOLEAN
) AUTHID DEFINER IS
    visited SYS.ODCIVARCHAR2LIST := SYS.ODCIVARCHAR2LIST();
    visiting SYS.ODCIVARCHAR2LIST := SYS.ODCIVARCHAR2LIST();

    FUNCTION CONTAINS(
        list SYS.ODCIVARCHAR2LIST,
        item VARCHAR2
    ) RETURN BOOLEAN IS
    BEGIN
        FOR i IN 1..list.COUNT LOOP
            IF list(i) = item THEN
                RETURN TRUE;
            END IF;
        END LOOP;
        RETURN FALSE;
    END CONTAINS;

    PROCEDURE VISIT(
        t VARCHAR2,
        visiting IN OUT SYS.ODCIVARCHAR2LIST,
        visited IN OUT SYS.ODCIVARCHAR2LIST,
        sorted_list IN OUT SYS.ODCIVARCHAR2LIST
    ) IS
    BEGIN
        IF CONTAINS(visiting, t) THEN
            cyclic_detected := TRUE;
            RETURN;
        END IF;

        IF CONTAINS(visited, t) THEN
            RETURN;
        END IF;

        visiting.EXTEND;
        visiting(visiting.LAST) := t;
        FOR i IN 1..dependencies.COUNT LOOP
            DECLARE
                child_table VARCHAR2(30);
                parent_table VARCHAR2(30);
            BEGIN
                child_table := SUBSTR(dependencies(i), 1, INSTR(dependencies(i), '->') - 1);
                parent_table := SUBSTR(dependencies(i), INSTR(dependencies(i), '->') + 2);
                IF child_table = t THEN
                    VISIT(parent_table, visiting, visited, sorted_list);
                END IF;
            END;
        END LOOP;

        FOR i IN 1..visiting.COUNT LOOP
            IF visiting(i) = t THEN
                visiting(i) := NULL;
                EXIT;
            END IF;
        END LOOP;

        visited.EXTEND;
        visited(visited.LAST) := t;
        sorted_list.EXTEND;
        sorted_list(sorted_list.LAST) := t;
    END VISIT;

BEGIN
    cyclic_detected := FALSE;
    sorted_list := SYS.ODCIVARCHAR2LIST();

    FOR i IN 1..tables_list.COUNT LOOP
        IF NOT CONTAINS(visited, tables_list(i)) THEN
            VISIT(tables_list(i), visiting, visited, sorted_list);
        END IF;
    END LOOP;

END TOPO_SORT;

CREATE OR REPLACE PROCEDURE COMPARE_SCHEMAS(
    dev_schema_name IN VARCHAR2, 
    prod_schema_name IN VARCHAR2
) AUTHID CURRENT_USER IS
    dev_tables SYS.ODCIVARCHAR2LIST := GET_TABLES_LIST(dev_schema_name);
    prod_tables SYS.ODCIVARCHAR2LIST := GET_TABLES_LIST(prod_schema_name);
    missing_tables SYS.ODCIVARCHAR2LIST := SYS.ODCIVARCHAR2LIST();
    different_tables SYS.ODCIVARCHAR2LIST := SYS.ODCIVARCHAR2LIST();
    combined_tables SYS.ODCIVARCHAR2LIST := SYS.ODCIVARCHAR2LIST();
    dependencies SYS.ODCIVARCHAR2LIST;
    sorted_tables SYS.ODCIVARCHAR2LIST;
    cyclic_flag BOOLEAN;
    table_list_v2 VARCHAR2_TABLE := VARCHAR2_TABLE();

    FUNCTION CONTAINS(
        list SYS.ODCIVARCHAR2LIST,
        item VARCHAR2
    ) RETURN BOOLEAN IS
    BEGIN
        FOR i IN 1..list.COUNT LOOP
            IF list(i) = item THEN
                RETURN TRUE;
            END IF;
        END LOOP;
        RETURN FALSE;
    END CONTAINS;
    BEGIN
    
    FOR i IN 1..dev_tables.COUNT LOOP
        IF NOT CONTAINS(prod_tables, dev_tables(i)) THEN
            missing_tables.EXTEND;
            missing_tables(missing_tables.LAST) := dev_tables(i);
        ELSIF TABLE_DIFFERENT(dev_schema_name, prod_schema_name, dev_tables(i)) THEN
            different_tables.EXTEND;
            different_tables(different_tables.LAST) := dev_tables(i);
        END IF;
    END LOOP;
    
    combined_tables := missing_tables;
    FOR i IN 1..different_tables.COUNT LOOP
        combined_tables.EXTEND;
        combined_tables(combined_tables.LAST) := different_tables(i);
    END LOOP;
    
    table_list_v2.EXTEND(combined_tables.COUNT);
    FOR i IN 1..combined_tables.COUNT LOOP
        table_list_v2(i) := combined_tables(i);
    END LOOP;
    
    dependencies := GET_FOREIGN_KEYS(dev_schema_name, table_list_v2);
    
    TOPO_SORT(combined_tables, dependencies, sorted_tables, cyclic_flag);
    
    DBMS_OUTPUT.PUT_LINE('Таблицы, отсутствующие в ' || prod_schema_name);
    FOR i IN 1..missing_tables.COUNT LOOP
        DBMS_OUTPUT.PUT_LINE(missing_tables(i));
    END LOOP;
    
    DBMS_OUTPUT.PUT_LINE('Таблицы с измененной структурой:');
    FOR i IN 1..different_tables.COUNT LOOP
        DBMS_OUTPUT.PUT_LINE(different_tables(i));
    END LOOP;
    
    IF cyclic_flag THEN
        DBMS_OUTPUT.PUT_LINE('Обнаружены циклические зависимости!');
    ELSE
        DBMS_OUTPUT.PUT_LINE('Рекомендуемый порядок создания таблиц:');
    END IF;
    FOR i IN 1..sorted_tables.COUNT LOOP
            DBMS_OUTPUT.PUT_LINE(sorted_tables(i));
    END LOOP;
END COMPARE_SCHEMAS;

BEGIN
    COMPARE_SCHEMAS('DEV_SCHEMA', 'PROD_SCHEMA');
END;

--- Task 2

CREATE OR REPLACE FUNCTION OBJECT_DIFFERENT(
    dev_schema VARCHAR2, 
    prod_schema VARCHAR2, 
    object_name VARCHAR2, 
    object_type VARCHAR2
) RETURN BOOLEAN IS
    dev_ddl CLOB;
    prod_ddl CLOB;
BEGIN
    BEGIN
        dev_ddl := DBMS_METADATA.GET_DDL(
            object_type => object_type,
            name => object_name,
            schema => dev_schema
        );
    EXCEPTION
        WHEN OTHERS THEN dev_ddl := NULL;
    END;

    BEGIN
        prod_ddl := DBMS_METADATA.GET_DDL(
            object_type => object_type,
            name => object_name,
            schema => prod_schema
        );
    EXCEPTION
        WHEN OTHERS THEN prod_ddl := NULL;
    END;

    IF dev_ddl IS NULL AND prod_ddl IS NULL THEN RETURN FALSE; END IF;
    
    IF dev_ddl IS NULL OR prod_ddl IS NULL THEN RETURN TRUE; END IF;

    dev_ddl := REGEXP_REPLACE(LOWER(dev_ddl), '"\w+"\.', '');
    prod_ddl := REGEXP_REPLACE(LOWER(prod_ddl), '"\w+"\.', '');
    dev_ddl := REGEXP_REPLACE(LOWER(dev_ddl), '\s+', '');
    prod_ddl := REGEXP_REPLACE(LOWER(prod_ddl), '\s+', '');

    RETURN dev_ddl <> prod_ddl;
END OBJECT_DIFFERENT;


CREATE OR REPLACE PROCEDURE COMPARE_SCHEMAS_V2(
    dev_schema_name IN VARCHAR2, 
    prod_schema_name IN VARCHAR2
) IS
    TYPE obj_info IS RECORD (
        name VARCHAR2(128),
        type VARCHAR2(30)
    );
    
    TYPE obj_table IS TABLE OF obj_info;
    
    dev_objects obj_table;
    prod_objects obj_table;
    all_objects obj_table;
    
    different_objects SYS.ODCIVARCHAR2LIST := SYS.ODCIVARCHAR2LIST();
    
    dev_tables SYS.ODCIVARCHAR2LIST := GET_TABLES_LIST(dev_schema_name);
    prod_tables SYS.ODCIVARCHAR2LIST := GET_TABLES_LIST(prod_schema_name);
    missing_tables SYS.ODCIVARCHAR2LIST := SYS.ODCIVARCHAR2LIST();
    different_tables SYS.ODCIVARCHAR2LIST := SYS.ODCIVARCHAR2LIST();
    combined_tables SYS.ODCIVARCHAR2LIST := SYS.ODCIVARCHAR2LIST();
    dependencies SYS.ODCIVARCHAR2LIST;
    sorted_tables SYS.ODCIVARCHAR2LIST;
    cyclic_flag BOOLEAN;
    table_list_v2 VARCHAR2_TABLE := VARCHAR2_TABLE();
    
    FUNCTION CONTAINS(
        list SYS.ODCIVARCHAR2LIST,
        item VARCHAR2
    ) RETURN BOOLEAN IS
    BEGIN
        FOR i IN 1..list.COUNT LOOP
            IF list(i) = item THEN
                RETURN TRUE;
            END IF;
        END LOOP;
        RETURN FALSE;
    END CONTAINS;
BEGIN
    SELECT object_name, object_type
    BULK COLLECT INTO dev_objects
    FROM all_objects
    WHERE owner = UPPER(dev_schema_name)
      AND object_type IN ('INDEX', 'PROCEDURE', 'FUNCTION', 'PACKAGE', 'PACKAGE BODY')
      AND object_name NOT LIKE 'BIN$%'
      AND object_name NOT LIKE 'SYS%';
      
    SELECT object_name, object_type
    BULK COLLECT INTO prod_objects
    FROM all_objects
    WHERE owner = UPPER(prod_schema_name)
      AND object_type IN ('INDEX', 'PROCEDURE', 'FUNCTION', 'PACKAGE', 'PACKAGE BODY')
      AND object_name NOT LIKE 'BIN$%'
      AND object_name NOT LIKE 'SYS%';

    all_objects := dev_objects MULTISET UNION prod_objects;
    
    FOR i IN 1..all_objects.COUNT LOOP
        DECLARE
            obj obj_info := all_objects(i);
            dev_exists BOOLEAN := FALSE;
            prod_exists BOOLEAN := FALSE;
            is_different BOOLEAN := FALSE;
        BEGIN
            FOR j IN 1..dev_objects.COUNT LOOP
                IF dev_objects(j).name = obj.name AND dev_objects(j).type = obj.type THEN
                    dev_exists := TRUE;
                    EXIT;
                END IF;
            END LOOP;
            
            FOR j IN 1..prod_objects.COUNT LOOP
                IF prod_objects(j).name = obj.name AND prod_objects(j).type = obj.type THEN
                    prod_exists := TRUE;
                    EXIT;
                END IF;
            END LOOP;
            
            IF dev_exists <> prod_exists THEN
                is_different := TRUE;
            ELSE
                is_different := OBJECT_DIFFERENT(
                    dev_schema_name,
                    prod_schema_name,
                    obj.name,
                    obj.type
                );
            END IF;
            
            IF is_different THEN
                different_objects.EXTEND;
                different_objects(different_objects.LAST) := 
                    RPAD(obj.type, 15) || ' : ' || obj.name;
            END IF;
        END;
    END LOOP;

    FOR i IN 1..dev_tables.COUNT LOOP
        IF NOT CONTAINS(prod_tables, dev_tables(i)) THEN
            missing_tables.EXTEND;
            missing_tables(missing_tables.LAST) := dev_tables(i);
        ELSIF TABLE_DIFFERENT(dev_schema_name, prod_schema_name, dev_tables(i)) THEN
            different_tables.EXTEND;
            different_tables(different_tables.LAST) := dev_tables(i);
        END IF;
    END LOOP;
    
    combined_tables := missing_tables;
    FOR i IN 1..different_tables.COUNT LOOP
        combined_tables.EXTEND;
        combined_tables(combined_tables.LAST) := different_tables(i);
    END LOOP;
    
    table_list_v2.EXTEND(combined_tables.COUNT);
    FOR i IN 1..combined_tables.COUNT LOOP
        table_list_v2(i) := combined_tables(i);
    END LOOP;
    
    dependencies := GET_FOREIGN_KEYS(dev_schema_name, table_list_v2);
    
    TOPO_SORT(combined_tables, dependencies, sorted_tables, cyclic_flag);
    
    DBMS_OUTPUT.PUT_LINE(CHR(10) || 'Результат сравнения:');
    
    IF different_objects.COUNT > 0 THEN
        DBMS_OUTPUT.PUT_LINE('Обнаружены различия в следующих объектах:');
        FOR i IN 1..different_objects.COUNT LOOP
            DBMS_OUTPUT.PUT_LINE(different_objects(i));
        END LOOP;
    ELSE
        DBMS_OUTPUT.PUT_LINE('Различий в объектах не обнаружено.');
    END IF;
    
    DBMS_OUTPUT.PUT_LINE('Таблицы, отсутствующие в Prod:');
    FOR i IN 1..missing_tables.COUNT LOOP
        DBMS_OUTPUT.PUT_LINE(missing_tables(i));
    END LOOP;
    
    DBMS_OUTPUT.PUT_LINE('Таблицы с измененной структурой:');
    FOR i IN 1..different_tables.COUNT LOOP
        DBMS_OUTPUT.PUT_LINE(different_tables(i));
    END LOOP;
    
    IF cyclic_flag THEN
        DBMS_OUTPUT.PUT_LINE('Обнаружены циклические зависимости!');
    ELSE
        DBMS_OUTPUT.PUT_LINE('Рекомендуемый порядок создания таблиц:');
    END IF;
    FOR i IN 1..sorted_tables.COUNT LOOP
            DBMS_OUTPUT.PUT_LINE(sorted_tables(i));
    END LOOP;
END COMPARE_SCHEMAS_V2;


--- DEV ---
CREATE INDEX idx_changed_table_desc ON CHANGED_TABLE(description);

CREATE OR REPLACE FUNCTION get_table_count RETURN NUMBER IS
    cnt NUMBER;
BEGIN
    SELECT COUNT(*) INTO cnt FROM CHANGED_TABLE;
    RETURN cnt;
END get_table_count;

CREATE OR REPLACE PROCEDURE clear_table IS
BEGIN
    DELETE FROM CHANGED_TABLE;
    COMMIT;
END clear_table;

CREATE OR REPLACE PACKAGE dev_package AS
    FUNCTION get_table_count RETURN NUMBER;
    PROCEDURE clear_table;
END dev_package;

CREATE OR REPLACE PACKAGE BODY dev_package AS
    FUNCTION get_table_count RETURN NUMBER IS
        cnt NUMBER;
    BEGIN
        SELECT COUNT(*) INTO cnt FROM CHANGED_TABLE;
        RETURN cnt;
    END get_table_count;

    PROCEDURE clear_table IS
    BEGIN
        DELETE FROM CHANGED_TABLE;
        COMMIT;
    END clear_table;
END dev_package;


--- PROD ---
CREATE OR REPLACE FUNCTION get_table_count RETURN NUMBER IS
    cnt NUMBER;
BEGIN
    SELECT COUNT(*) INTO cnt FROM CHANGED_TABLE;
    RETURN cnt;
END get_table_count;

CREATE OR REPLACE PROCEDURE clear_table IS
BEGIN
    DELETE FROM CHANGED_TABLE;
    COMMIT;
END clear_table;

CREATE OR REPLACE PACKAGE prod_package AS
    FUNCTION get_table_count RETURN NUMBER;
    PROCEDURE clear_table;
END prod_package;

CREATE OR REPLACE PACKAGE BODY prod_package AS
    FUNCTION get_table_count RETURN NUMBER IS
        cnt NUMBER;
    BEGIN
        SELECT COUNT(id) INTO cnt FROM CHANGED_TABLE;
        RETURN cnt;
    END get_table_count;

    PROCEDURE clear_table IS
    BEGIN
        DELETE FROM CHANGED_TABLE;
        COMMIT;
    END clear_table;
END prod_package;

SET SERVEROUTPUT ON;

BEGIN
    COMPARE_SCHEMAS_V2('DEV_SCHEMA', 'PROD_SCHEMA');
END;

--- Task 3

CREATE OR REPLACE FUNCTION get_ddl(
    schema_name IN VARCHAR2,
    object_name IN VARCHAR2,
    object_type IN VARCHAR2
) RETURN CLOB AUTHID CURRENT_USER IS
        createdDDL CLOB;
    BEGIN
        BEGIN
            IF object_type = 'PACKAGE BODY' THEN
                SELECT DBMS_METADATA.GET_DDL('PACKAGE', object_name, schema_name)
                INTO createdDDL
                FROM DUAL;
            ELSE
                SELECT DBMS_METADATA.GET_DDL(object_type, object_name, schema_name)
                INTO createdDDL
                FROM DUAL;
            END IF;
        EXCEPTION
            WHEN OTHERS THEN
                createdDDL := '-- Ошибка при получении DDL для объекта: ' || object_name || ' (' || object_type || ')'
                    || CHR(10) || '-- Сообщение об ошибке: ' || SQLERRM;
        END;
        RETURN createdDDL;
END get_ddl;

CREATE OR REPLACE PROCEDURE COMPARE_SCHEMAS_V3(
    dev_schema_name IN VARCHAR2, 
    prod_schema_name IN VARCHAR2,
    ddl_script OUT CLOB
) AUTHID DEFINER IS
    TYPE obj_info IS RECORD (
        name VARCHAR2(128),
        type VARCHAR2(30)
    );
    
    TYPE obj_table IS TABLE OF obj_info;
    
    dev_objects obj_table;
    prod_objects obj_table;
    all_objects obj_table;
    
    different_objects SYS.ODCIVARCHAR2LIST := SYS.ODCIVARCHAR2LIST();
    objects_to_drop SYS.ODCIVARCHAR2LIST := SYS.ODCIVARCHAR2LIST();
    
    dev_tables SYS.ODCIVARCHAR2LIST := GET_TABLES_LIST(dev_schema_name);
    prod_tables SYS.ODCIVARCHAR2LIST := GET_TABLES_LIST(prod_schema_name);
    missing_tables SYS.ODCIVARCHAR2LIST := SYS.ODCIVARCHAR2LIST();
    different_tables SYS.ODCIVARCHAR2LIST := SYS.ODCIVARCHAR2LIST();
    combined_tables SYS.ODCIVARCHAR2LIST := SYS.ODCIVARCHAR2LIST();
    dependencies SYS.ODCIVARCHAR2LIST;
    sorted_tables SYS.ODCIVARCHAR2LIST;
    cyclic_flag BOOLEAN;
    table_list_v2 VARCHAR2_TABLE := VARCHAR2_TABLE();
    
    FUNCTION CONTAINS(
        list SYS.ODCIVARCHAR2LIST,
        item VARCHAR2
    ) RETURN BOOLEAN IS
    BEGIN
        FOR i IN 1..list.COUNT LOOP
            IF list(i) = item THEN
                RETURN TRUE;
            END IF;
        END LOOP;
        RETURN FALSE;
    END CONTAINS;

BEGIN
    ddl_script := '';

    SELECT object_name, object_type
    BULK COLLECT INTO dev_objects
    FROM all_objects
    WHERE owner = 'DEV_SCHEMA'
      AND object_type IN ('INDEX', 'PROCEDURE', 'FUNCTION', 'PACKAGE', 'PACKAGE BODY')
      AND object_name NOT LIKE 'BIN$%'
      AND object_name NOT LIKE 'SYS%';
      
    SELECT object_name, object_type
    BULK COLLECT INTO prod_objects
    FROM all_objects
    WHERE owner = 'PROD_SCHEMA'
      AND object_type IN ('INDEX', 'PROCEDURE', 'FUNCTION', 'PACKAGE', 'PACKAGE BODY')
      AND object_name NOT LIKE 'BIN$%'
      AND object_name NOT LIKE 'SYS%';
      
    all_objects := dev_objects MULTISET UNION prod_objects;
    
    FOR i IN 1..all_objects.COUNT LOOP
        DECLARE
            obj obj_info := all_objects(i);
            dev_exists BOOLEAN := FALSE;
            prod_exists BOOLEAN := FALSE;
            is_different BOOLEAN := FALSE;
        BEGIN
            FOR j IN 1..dev_objects.COUNT LOOP
                IF dev_objects(j).name = obj.name AND dev_objects(j).type = obj.type THEN
                    dev_exists := TRUE;
                    EXIT;
                END IF;
            END LOOP;
            
            FOR j IN 1..prod_objects.COUNT LOOP
                IF prod_objects(j).name = obj.name AND prod_objects(j).type = obj.type THEN
                    prod_exists := TRUE;
                    EXIT;
                END IF;
            END LOOP;
            
            IF dev_exists <> prod_exists THEN
                is_different := TRUE;
            ELSE
                is_different := OBJECT_DIFFERENT(
                    dev_schema_name,
                    prod_schema_name,
                    obj.name,
                    obj.type
                );
            END IF;
                
            IF is_different THEN
                    different_objects.EXTEND;
                    different_objects(different_objects.LAST) := 
                        RPAD(obj.type, 15) || ' : ' || obj.name;
            END IF;
            
            IF dev_exists AND NOT prod_exists THEN
                ddl_script := ddl_script || CHR(10) || '-- Создание объекта: ' || obj.name || ' (' || obj.type || ')' || CHR(10);
                IF obj.type = 'PACKAGE BODY' THEN
                    ddl_script := ddl_script || get_ddl('DEV_SCHEMA', obj.name, 'PACKAGE') || ';' || CHR(10);
                ELSE
                    ddl_script := ddl_script || get_ddl('DEV_SCHEMA', obj.name, obj.type) || ';' || CHR(10);
                END IF;
            ELSIF NOT dev_exists AND prod_exists THEN
                objects_to_drop.EXTEND;
                objects_to_drop(objects_to_drop.LAST) := obj.name || ' (' || obj.type || ')';
            ELSE
                IF is_different THEN
                    ddl_script := ddl_script || CHR(10) || '-- Обновление объекта: ' || obj.name || ' (' || obj.type || ')' || CHR(10);
                    IF obj.type = 'PACKAGE BODY' THEN
                        ddl_script := ddl_script || get_ddl('DEV_SCHEMA', obj.name, 'PACKAGE') || ';' || CHR(10);
                    ELSE
                        ddl_script := ddl_script || get_ddl('DEV_SCHEMA', obj.name, obj.type) || ';' || CHR(10);
                    END IF;
                END IF;
            END IF;
        END;
    END LOOP;

    FOR i IN 1..dev_tables.COUNT LOOP
        IF NOT CONTAINS(prod_tables, dev_tables(i)) THEN
            missing_tables.EXTEND;
            missing_tables(missing_tables.LAST) := dev_tables(i);
        ELSIF TABLE_DIFFERENT(dev_schema_name, prod_schema_name, dev_tables(i)) THEN
            different_tables.EXTEND;
            different_tables(different_tables.LAST) := dev_tables(i);
        END IF;
    END LOOP;
    
    combined_tables := missing_tables;
    FOR i IN 1..different_tables.COUNT LOOP
        combined_tables.EXTEND;
        combined_tables(combined_tables.LAST) := different_tables(i);
    END LOOP;
    
    table_list_v2.EXTEND(combined_tables.COUNT);
    FOR i IN 1..combined_tables.COUNT LOOP
        table_list_v2(i) := combined_tables(i);
    END LOOP;
    
    dependencies := GET_FOREIGN_KEYS(dev_schema_name, table_list_v2);
    
    TOPO_SORT(combined_tables, dependencies, sorted_tables, cyclic_flag);
    
    FOR i IN 1..sorted_tables.COUNT LOOP
        ddl_script := ddl_script || CHR(10) || '-- Создание/обновление таблицы: ' || sorted_tables(i) || CHR(10);
        ddl_script := ddl_script || get_ddl('DEV_SCHEMA', sorted_tables(i), 'TABLE') || ';' || CHR(10);
    END LOOP;
    
    IF objects_to_drop.COUNT > 0 THEN
        ddl_script := ddl_script || CHR(10) || '-- Удаление объектов, отсутствующих в dev:' || CHR(10);
        FOR i IN 1..objects_to_drop.COUNT LOOP
            ddl_script := ddl_script || 'DROP ' || objects_to_drop(i) || ';' || CHR(10);
        END LOOP;
    END IF;

    DBMS_OUTPUT.PUT_LINE(CHR(10) || 'Результат сравнения:');
    
    IF different_objects.COUNT > 0 THEN
        DBMS_OUTPUT.PUT_LINE('Обнаружены различия в следующих объектах:');
        FOR i IN 1..different_objects.COUNT LOOP
            DBMS_OUTPUT.PUT_LINE(different_objects(i));
        END LOOP;
    ELSE
        DBMS_OUTPUT.PUT_LINE('Различий в объектах не обнаружено.');
    END IF;
    
    DBMS_OUTPUT.PUT_LINE('Таблицы, отсутствующие в Prod:');
    FOR i IN 1..missing_tables.COUNT LOOP
        DBMS_OUTPUT.PUT_LINE(missing_tables(i));
    END LOOP;
    
    DBMS_OUTPUT.PUT_LINE('Таблицы с измененной структурой:');
    FOR i IN 1..different_tables.COUNT LOOP
        DBMS_OUTPUT.PUT_LINE(different_tables(i));
    END LOOP;
    
    IF cyclic_flag THEN
        DBMS_OUTPUT.PUT_LINE('Обнаружены циклические зависимости!');
    ELSE
        DBMS_OUTPUT.PUT_LINE('Рекомендуемый порядок создания таблиц:');
    END IF;
    FOR i IN 1..sorted_tables.COUNT LOOP
        DBMS_OUTPUT.PUT_LINE(sorted_tables(i));
    END LOOP;
END COMPARE_SCHEMAS_V3;

SET SERVEROUTPUT ON;

DECLARE
    ddl_script CLOB;
BEGIN
    COMPARE_SCHEMAS_V3(
        'DEV_SCHEMA',
        'PROD_SCHEMA',
        ddl_script => ddl_script
    );

    DBMS_OUTPUT.PUT_LINE('DDL-скрипт для синхронизации:');
    DBMS_OUTPUT.PUT_LINE(ddl_script);
END;

SELECT table_name, column_name, data_type, data_length, nullable
FROM all_tab_columns
WHERE owner = 'PROD_SCHEMA'
ORDER BY table_name, column_id;

CREATE TABLE "PROD_SCHEMA"."DEV_ONLY_TABLE" 
   (	"ID" NUMBER, 
	"NAME" VARCHAR2(100), 
	 PRIMARY KEY ("ID")
  USING INDEX PCTFREE 10 INITRANS 2 MAXTRANS 255 
  TABLESPACE "USERS"  ENABLE
   ) SEGMENT CREATION DEFERRED 
  PCTFREE 10 PCTUSED 40 INITRANS 1 MAXTRANS 255 
 NOCOMPRESS LOGGING
  TABLESPACE "USERS" ;
  
  CREATE TABLE "PROD_SCHEMA"."LOOP_B" 
   (	"ID" NUMBER, 
	"LOOP_A_ID" NUMBER, 
	 PRIMARY KEY ("ID")
  USING INDEX PCTFREE 10 INITRANS 2 MAXTRANS 255 
  TABLESPACE "USERS"  ENABLE, 
	 FOREIGN KEY ("LOOP_A_ID")
	  REFERENCES "DEV_SCHEMA"."LOOP_A" ("ID") ENABLE
   ) SEGMENT CREATION DEFERRED 
  PCTFREE 10 PCTUSED 40 INITRANS 1 MAXTRANS 255 
 NOCOMPRESS LOGGING
  TABLESPACE "USERS" ;
  
  
  CREATE TABLE "PROD_SCHEMA"."LOOP_A" 
   (	"ID" NUMBER, 
	"LOOP_B_ID" NUMBER, 
	 PRIMARY KEY ("ID")
  USING INDEX PCTFREE 10 INITRANS 2 MAXTRANS 255 
  TABLESPACE "USERS"  ENABLE, 
	 CONSTRAINT "FK_LOOP_B" FOREIGN KEY ("LOOP_B_ID")
	  REFERENCES "DEV_SCHEMA"."LOOP_B" ("ID") ENABLE
   ) SEGMENT CREATION DEFERRED 
  PCTFREE 10 PCTUSED 40 INITRANS 1 MAXTRANS 255 
 NOCOMPRESS LOGGING
  TABLESPACE "USERS" ;


