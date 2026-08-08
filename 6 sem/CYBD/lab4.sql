ALTER SESSION SET CURRENT_SCHEMA = C##MY_USER;
SELECT SYS_CONTEXT('USERENV', 'CURRENT_SCHEMA') AS CURRENT_SCHEMA FROM DUAL;
SET SERVEROUTPUT ON;

CREATE TABLE CLASSES (
    class_id NUMBER NOT NULL PRIMARY KEY,
    class_name VARCHAR2(50) NOT NULL
);

CREATE TABLE STUDENTS (
    student_id NUMBER NOT NULL PRIMARY KEY,
    full_name VARCHAR2(100) NOT NULL,
    class_id NUMBER,
    average_score NUMBER(4,2)
);

CREATE TABLE TOP_STUDENTS (
    top_id NUMBER NOT NULL PRIMARY KEY,
    student_id NUMBER NOT NULL
);

CREATE TABLE EXPELLED_STUDENTS (
    record_id NUMBER NOT NULL PRIMARY KEY,
    student_id NUMBER NOT NULL
);

BEGIN
   EXECUTE IMMEDIATE 'TRUNCATE TABLE EXPELLED_STUDENTS';
   EXECUTE IMMEDIATE 'TRUNCATE TABLE TOP_STUDENTS';
   EXECUTE IMMEDIATE 'TRUNCATE TABLE STUDENTS';
   EXECUTE IMMEDIATE 'TRUNCATE TABLE CLASSES';
EXCEPTION
   WHEN OTHERS THEN
      DBMS_OUTPUT.PUT_LINE('Error clearing tables: ' || SQLERRM);
END;

BEGIN
   INSERT INTO CLASSES (class_id, class_name) VALUES (1, '10-A');
   INSERT INTO CLASSES (class_id, class_name) VALUES (2, '10-B');
   INSERT INTO CLASSES (class_id, class_name) VALUES (3, '11-A');
   INSERT INTO CLASSES (class_id, class_name) VALUES (4, '11-B');
   INSERT INTO CLASSES (class_id, class_name) VALUES (5, '9-A');
   
   COMMIT;
   DBMS_OUTPUT.PUT_LINE('CLASSES table populated');
EXCEPTION
   WHEN OTHERS THEN
      ROLLBACK;
      DBMS_OUTPUT.PUT_LINE('Error populating CLASSES: ' || SQLERRM);
END;

BEGIN
   -- Class 10-A
   INSERT INTO STUDENTS (student_id, full_name, class_id, average_score) VALUES (1, 'John Smith', 1, 4.5);
   INSERT INTO STUDENTS (student_id, full_name, class_id, average_score) VALUES (2, 'Emily Johnson', 1, 4.8);
   INSERT INTO STUDENTS (student_id, full_name, class_id, average_score) VALUES (3, 'Michael Brown', 1, 3.9);
   
   -- Class 10-B
   INSERT INTO STUDENTS (student_id, full_name, class_id, average_score) VALUES (4, 'Sarah Davis', 2, 4.2);
   INSERT INTO STUDENTS (student_id, full_name, class_id, average_score) VALUES (5, 'David Wilson', 2, 4.6);
   
   -- Class 11-A
   INSERT INTO STUDENTS (student_id, full_name, class_id, average_score) VALUES (6, 'Jessica Taylor', 3, 4.7);
   INSERT INTO STUDENTS (student_id, full_name, class_id, average_score) VALUES (7, 'Robert Anderson', 3, 3.8);
   
   -- Class 11-B
   INSERT INTO STUDENTS (student_id, full_name, class_id, average_score) VALUES (8, 'Jennifer Martinez', 4, 4.9);
   
   -- Class 9-A
   INSERT INTO STUDENTS (student_id, full_name, class_id, average_score) VALUES (9, 'Christopher Thomas', 5, 4.1);
   INSERT INTO STUDENTS (student_id, full_name, class_id, average_score) VALUES (10, 'Amanda Garcia', 5, 3.7);
   
   COMMIT;
   DBMS_OUTPUT.PUT_LINE('STUDENTS table populated');
EXCEPTION
   WHEN OTHERS THEN
      ROLLBACK;
      DBMS_OUTPUT.PUT_LINE('Error populating STUDENTS: ' || SQLERRM);
END;

BEGIN
   INSERT INTO TOP_STUDENTS (top_id, student_id) VALUES (1, 2); -- Emily Johnson
   INSERT INTO TOP_STUDENTS (top_id, student_id) VALUES (2, 5); -- David Wilson
   INSERT INTO TOP_STUDENTS (top_id, student_id) VALUES (3, 8); -- Jennifer Martinez
   
   COMMIT;
   DBMS_OUTPUT.PUT_LINE('TOP_STUDENTS table populated');
EXCEPTION
   WHEN OTHERS THEN
      ROLLBACK;
      DBMS_OUTPUT.PUT_LINE('Error populating TOP_STUDENTS: ' || SQLERRM);
END;

BEGIN
   INSERT INTO EXPELLED_STUDENTS (record_id, student_id) VALUES (1, 7); -- Robert Anderson
   INSERT INTO EXPELLED_STUDENTS (record_id, student_id) VALUES (2, 10); -- Amanda Garcia
   
   COMMIT;
   DBMS_OUTPUT.PUT_LINE('EXPELLED_STUDENTS table populated');
EXCEPTION
   WHEN OTHERS THEN
      ROLLBACK;
      DBMS_OUTPUT.PUT_LINE('Error populating EXPELLED_STUDENTS: ' || SQLERRM);
END;

CREATE OR REPLACE FUNCTION transform_json_array_to_sql(
    p_json_array JSON_ARRAY_T,
    p_is_columns BOOLEAN DEFAULT FALSE
) RETURN VARCHAR2 IS
    v_result VARCHAR2(4000);
    v_value  VARCHAR2(4000);
BEGIN
    FOR i IN 0..p_json_array.get_size()-1 LOOP
        v_value := p_json_array.get_string(i);

        IF NOT p_is_columns THEN
            IF TRIM(TRANSLATE(v_value, '0123456789', ' ')) IS NOT NULL THEN
                v_value := '''' || v_value || '''';
            END IF;
        END IF;

        v_result := v_result || v_value;
        IF i != p_json_array.get_size()-1 THEN
            v_result := v_result || ', ';
        END IF;
    END LOOP;
    RETURN v_result;
END;

SELECT * FROM STUDENTS;
SELECT * FROM CLASSES;
SELECT * FROM TOP_STUDENTS;
SELECT * FROM EXPELLED_STUDENTS;
SELECT * FROM TEST;

--- Task 1

CREATE OR REPLACE PROCEDURE task1(
    p_json IN CLOB,
    p_cursor OUT SYS_REFCURSOR
) IS
    v_query VARCHAR2(4000);
    
    v_json_type VARCHAR2(50);
    v_columns JSON_ARRAY_T;
    v_tables JSON_ARRAY_T;
    v_joins JSON_ARRAY_T;
    v_filters JSON_ARRAY_T;
BEGIN
    BEGIN
        v_json_type := JSON_VALUE(p_json, '$.type');
        v_columns := JSON_ARRAY_T(JSON_QUERY(p_json, '$.columns'));
        v_tables := JSON_ARRAY_T(JSON_QUERY(p_json, '$.tables'));
        v_joins := JSON_ARRAY_T(JSON_QUERY(p_json, '$.joins'));
        v_filters := JSON_ARRAY_T(JSON_QUERY(p_json, '$.filters'));
    EXCEPTION
        WHEN OTHERS THEN
            RAISE_APPLICATION_ERROR(-20002, 'JSON parsing error: ' || SQLERRM);
    END;

    IF v_json_type != 'SELECT' THEN
        RAISE_APPLICATION_ERROR(-20001, 'Query type must be SELECT');
    END IF;

    v_query := 'SELECT ' || transform_json_array_to_sql(v_columns, TRUE);

    v_query := v_query || ' FROM ' || transform_json_array_to_sql(v_tables, TRUE);

    FOR i IN 0..v_joins.get_size()-1 LOOP
        DECLARE
            j_join JSON_OBJECT_T := TREAT(v_joins.get(i) AS JSON_OBJECT_T);
        BEGIN
            v_query := v_query || ' ' || j_join.get_string('type') 
                     || ' ' || j_join.get_string('condition');
        END;
    END LOOP;

    IF v_filters.get_size() > 0 THEN
        v_query := v_query || ' WHERE ';
        FOR i IN 0..v_filters.get_size()-1 LOOP
            DECLARE
                j_filter JSON_OBJECT_T := TREAT(v_filters.get(i) AS JSON_OBJECT_T);
            BEGIN
                v_query := v_query || j_filter.get_string('column')
                        || ' ' || j_filter.get_string('operator')
                        || ' ' || j_filter.get_string('value');
                IF i != v_filters.get_size()-1 THEN
                    v_query := v_query || ' AND ';
                END IF;
            END;
        END LOOP;
    END IF;

    DBMS_OUTPUT.PUT_LINE('Generated SQL: ' || v_query);

    BEGIN
        OPEN p_cursor FOR v_query;
    EXCEPTION
        WHEN OTHERS THEN
            RAISE_APPLICATION_ERROR(-20005, 'SQL execution error: ' || SQLERRM);
    END;
END;

DECLARE
    v_cursor SYS_REFCURSOR;
    v_student_name VARCHAR2(100);
    v_average_score NUMBER;
    v_class_name VARCHAR2(100);
    v_json CLOB;
BEGIN
    v_json := '{
        "type": "SELECT",
        "columns": ["s.full_name", "s.average_score", "c.class_name"],
        "tables": ["STUDENTS s"],
        "joins": [
            {
                "type": "INNER JOIN CLASSES c",
                "condition": "ON s.class_id = c.class_id"
            }
        ],
        "filters": [
            {
                "column": "s.average_score",
                "operator": ">",
                "value": "4.0"
            }
        ]
    }';

    task1(v_json, v_cursor);

    LOOP
        FETCH v_cursor INTO v_student_name, v_average_score, v_class_name;
        EXIT WHEN v_cursor%NOTFOUND;
        DBMS_OUTPUT.PUT_LINE('Student: ' || v_student_name || 
                             ', Average Score: ' || v_average_score || 
                             ', Class: ' || v_class_name);
    END LOOP;

    CLOSE v_cursor;
EXCEPTION
    WHEN OTHERS THEN
        DBMS_OUTPUT.PUT_LINE('Error: ' || SQLERRM);
END;

--- Task 2

DROP PROCEDURE task2;
DROP FUNCTION task2;

CREATE OR REPLACE PROCEDURE task2(
    p_json IN CLOB,
    p_cursor OUT SYS_REFCURSOR,
    p_res OUT VARCHAR2,
    p_is_subquery BOOLEAN DEFAULT FALSE
) IS
    v_query VARCHAR2(32767);
    v_json_type VARCHAR2(50);
    v_columns JSON_ARRAY_T;
    v_tables JSON_ARRAY_T;
    v_joins JSON_ARRAY_T;
    v_filters JSON_ARRAY_T;
    
    FUNCTION process_condition(
        p_condition_json JSON_OBJECT_T,
        p_level NUMBER DEFAULT 0
    ) RETURN VARCHAR2 IS
        v_result VARCHAR2(4000);
        v_condition_type VARCHAR2(50);
        v_subquery_json CLOB;
        v_subquery_cursor SYS_REFCURSOR;
        v_subquery_result VARCHAR2(4000);
        v_query_text VARCHAR2(4000);
        v_query_json JSON_OBJECT_T;
    BEGIN
        IF p_condition_json.has('type') THEN
            v_condition_type := p_condition_json.get_string('type');
        ELSE
            v_condition_type := 'SIMPLE';
        END IF;
        
        CASE v_condition_type
            WHEN 'SIMPLE' THEN
                v_result := p_condition_json.get_string('column') || ' ' || 
                           p_condition_json.get_string('operator') || ' ' || 
                           p_condition_json.get_string('value');
                
            WHEN 'IN', 'NOT IN', 'EXISTS', 'NOT EXISTS' THEN
                IF p_condition_json.has('query') THEN
                    BEGIN
                        v_query_json := p_condition_json.get_object('query');
                        
                        v_subquery_json := v_query_json.to_clob();
                        task2(
                            p_json => v_subquery_json,
                            p_cursor => v_subquery_cursor,
                            p_res => v_subquery_result,
                            p_is_subquery => TRUE
                        );
                        
                        v_result := p_condition_json.get_string('column') || ' ' || 
                                   p_condition_json.get_string('type') || ' (' || v_subquery_result || ')';
                        
                        IF v_subquery_cursor%ISOPEN THEN
                            CLOSE v_subquery_cursor;
                        END IF;
                    EXCEPTION
                        WHEN OTHERS THEN
                            BEGIN
                                v_query_text := p_condition_json.get_string('query');
                                v_result := p_condition_json.get_string('column') || ' ' || 
                                           p_condition_json.get_string('type') || ' (' || v_query_text || ')';
                            EXCEPTION
                                WHEN OTHERS THEN
                                    RAISE_APPLICATION_ERROR(-20011, 'Invalid query format in condition');
                            END;
                    END;
                END IF;
                
            WHEN 'AND', 'OR', 'NOT' THEN
                v_result := '(';
                IF v_condition_type = 'NOT' THEN
                    v_result := v_result || 'NOT ' || 
                               process_condition(
                                   p_condition_json.get_object('operand'), 
                                   p_level + 1
                               );
                ELSE
                    DECLARE
                        v_operands JSON_ARRAY_T := p_condition_json.get_array('operands');
                    BEGIN
                        FOR i IN 0..v_operands.get_size()-1 LOOP
                            v_result := v_result || 
                                       process_condition(
                                           TREAT(v_operands.get(i) AS JSON_OBJECT_T), 
                                           p_level + 1
                                       );
                            IF i < v_operands.get_size()-1 THEN
                                v_result := v_result || ' ' || v_condition_type || ' ';
                            END IF;
                        END LOOP;
                    END;
                END IF;
                v_result := v_result || ')';
                
            ELSE
                RAISE_APPLICATION_ERROR(-20010, 'Unknown condition type: ' || v_condition_type);
        END CASE;
        
        RETURN v_result;
    END process_condition;

BEGIN
    BEGIN
    v_json_type := JSON_VALUE(p_json, '$.type');
    
    v_columns := JSON_ARRAY_T(COALESCE(JSON_QUERY(p_json, '$.columns' RETURNING CLOB), '[]'));
    v_tables := JSON_ARRAY_T(COALESCE(JSON_QUERY(p_json, '$.tables' RETURNING CLOB), '[]'));
    v_joins := JSON_ARRAY_T(COALESCE(JSON_QUERY(p_json, '$.joins' RETURNING CLOB), '[]'));
    v_filters := JSON_ARRAY_T(COALESCE(JSON_QUERY(p_json, '$.filters' RETURNING CLOB), '[]'));
    
    EXCEPTION
        WHEN OTHERS THEN
            RAISE_APPLICATION_ERROR(-20002, 'JSON parsing error: ' || SQLERRM);
    END;

    IF v_json_type != 'SELECT' THEN
        RAISE_APPLICATION_ERROR(-20001, 'Query type must be SELECT');
    END IF;

    v_query := 'SELECT ' || transform_json_array_to_sql(v_columns, TRUE);

    v_query := v_query || ' FROM ' || transform_json_array_to_sql(v_tables, TRUE);

    FOR i IN 0..v_joins.get_size()-1 LOOP
        DECLARE
            j_join JSON_OBJECT_T := TREAT(v_joins.get(i) AS JSON_OBJECT_T);
        BEGIN
            v_query := v_query || ' ' || j_join.get_string('type') || ' ' || j_join.get_string('table');
            IF j_join.has('condition') THEN
                v_query := v_query || ' ON ' || j_join.get_string('condition');
            END IF;
        END;
    END LOOP;

    IF v_filters.get_size() > 0 THEN
        v_query := v_query || ' WHERE ';
        FOR i IN 0..v_filters.get_size()-1 LOOP
            DECLARE
                j_filter JSON_OBJECT_T := TREAT(v_filters.get(i) AS JSON_OBJECT_T);
            BEGIN
                v_query := v_query || process_condition(j_filter);
                IF i < v_filters.get_size()-1 THEN
                    v_query := v_query || ' AND ';
                END IF;
            END;
        END LOOP;
    END IF;

    IF NOT p_is_subquery THEN
        DBMS_OUTPUT.PUT_LINE('Generated SQL: ' || v_query);
    END IF;

    p_res := v_query;

    BEGIN
        OPEN p_cursor FOR v_query;
    EXCEPTION
        WHEN OTHERS THEN
            RAISE_APPLICATION_ERROR(-20005, 'SQL execution error: ' || SQLERRM);
    END;
    
END;

DECLARE
    v_cursor SYS_REFCURSOR;
    v_student_name VARCHAR2(100);
    v_average_score NUMBER;
    v_class_name VARCHAR2(100);
    v_json CLOB;
    v_res VARCHAR2(32767);
BEGIN
    v_json := '{
        "type": "SELECT",
        "columns": ["s.full_name", "s.average_score", "c.class_name"],
        "tables": ["STUDENTS s"],
        "joins": [
            {
                "type": "INNER JOIN CLASSES c",
                "condition": "s.class_id = c.class_id"
            }
        ],
        "filters": [
            {
                "column": "s.average_score",
                "operator": ">",
                "value": "4.0"
            },
            {
                "column": "s.student_id",
                "type": "IN",
                "query": {
                    "type": "SELECT",
                    "columns": ["student_id"],
                    "tables": ["TOP_STUDENTS"]
                }
            },
            {
                "type": "NOT EXISTS",
                "query": "(SELECT 1 FROM EXPELLED_STUDENTS e WHERE e.student_id = s.student_id)"
            }
        ]
    }';

    task2(v_json, v_cursor, v_res);

    LOOP
        FETCH v_cursor INTO v_student_name, v_average_score, v_class_name;
        EXIT WHEN v_cursor%NOTFOUND;
        DBMS_OUTPUT.PUT_LINE('Student: ' || v_student_name || 
                            ', Average Score: ' || v_average_score || 
                            ', Class: ' || v_class_name);
    END LOOP;

    CLOSE v_cursor;
EXCEPTION
    WHEN OTHERS THEN
        DBMS_OUTPUT.PUT_LINE('Error: ' || SQLERRM);
END;

--- Task 3

CREATE OR REPLACE PROCEDURE task3(
    p_json IN CLOB
) IS
    v_query VARCHAR2(4000);
    v_json_type VARCHAR2(50);
    v_table_name VARCHAR2(100);
    v_columns JSON_ARRAY_T;
    v_values JSON_ARRAY_T;
    v_updates JSON_ARRAY_T;
    v_filters JSON_ARRAY_T;
    
    FUNCTION process_condition(
        p_condition_json JSON_OBJECT_T,
        p_level NUMBER DEFAULT 0
    ) RETURN VARCHAR2 IS
        v_result VARCHAR2(4000);
        v_condition_type VARCHAR2(50);
        v_subquery_json CLOB;
        v_subquery_cursor SYS_REFCURSOR;
        v_subquery_result VARCHAR2(4000);
        v_query_text VARCHAR2(4000);
        v_query_json JSON_OBJECT_T;
    BEGIN
        IF p_condition_json.has('type') THEN
            v_condition_type := p_condition_json.get_string('type');
        ELSE
            v_condition_type := 'SIMPLE';
        END IF;
        
        CASE v_condition_type
            WHEN 'SIMPLE' THEN
                v_result := p_condition_json.get_string('column') || ' ' || 
                           p_condition_json.get_string('operator') || ' ' || 
                           p_condition_json.get_string('value');
                
            WHEN 'IN', 'NOT IN', 'EXISTS', 'NOT EXISTS' THEN
                IF p_condition_json.has('query') THEN
                    BEGIN
                        v_query_json := p_condition_json.get_object('query');
                        
                        v_subquery_json := v_query_json.to_clob();
                        DECLARE
                            v_dummy_cursor SYS_REFCURSOR;
                            v_dummy_result VARCHAR2(32767);
                        BEGIN
                            task2(
                                p_json => v_subquery_json,
                                p_cursor => v_dummy_cursor,
                                p_res => v_dummy_result,
                                p_is_subquery => TRUE
                            );
                            
                            IF p_condition_json.has('column') THEN
                                v_result := p_condition_json.get_string('column') || ' ' || 
                                           p_condition_json.get_string('type') || ' (' || v_dummy_result || ')';
                            ELSE
                                v_result := p_condition_json.get_string('type') || ' (' || v_dummy_result || ')';
                            END IF;
                            
                            IF v_dummy_cursor%ISOPEN THEN
                                CLOSE v_dummy_cursor;
                            END IF;
                        END;
                    EXCEPTION
                        WHEN OTHERS THEN
                            BEGIN
                                v_query_text := p_condition_json.get_string('query');
                                IF p_condition_json.has('column') THEN
                                    v_result := p_condition_json.get_string('column') || ' ' || 
                                               p_condition_json.get_string('type') || ' (' || v_query_text || ')';
                                ELSE
                                    v_result := p_condition_json.get_string('type') || ' (' || v_query_text || ')';
                                END IF;
                            EXCEPTION
                                WHEN OTHERS THEN
                                    RAISE_APPLICATION_ERROR(-20011, 'Invalid query format in condition');
                            END;
                    END;
                END IF;
                
            WHEN 'AND', 'OR', 'NOT' THEN
                v_result := '(';
                IF v_condition_type = 'NOT' THEN
                    v_result := v_result || 'NOT ' || 
                               process_condition(
                                   JSON_OBJECT_T(p_condition_json.get_string('operand')), 
                                   p_level + 1
                               );
                ELSE
                    DECLARE
                        v_operands JSON_ARRAY_T := JSON_ARRAY_T(p_condition_json.get_string('operands'));
                    BEGIN
                        FOR i IN 0..v_operands.get_size()-1 LOOP
                            v_result := v_result || 
                                       process_condition(
                                           JSON_OBJECT_T(v_operands.get_string(i)), 
                                           p_level + 1
                                       );
                            IF i < v_operands.get_size()-1 THEN
                                v_result := v_result || ' ' || v_condition_type || ' ';
                            END IF;
                        END LOOP;
                    END;
                END IF;
                v_result := v_result || ')';
                
            ELSE
                RAISE_APPLICATION_ERROR(-20010, 'Unknown condition type: ' || v_condition_type);
        END CASE;
        
        RETURN v_result;
    END process_condition;

BEGIN
    IF NOT IS_JSON(p_json) THEN
        RAISE_APPLICATION_ERROR(-20002, 'Invalid JSON format');
    END IF;

    v_json_type := JSON_VALUE(p_json, '$.type');
    v_table_name := JSON_VALUE(p_json, '$.table');

    IF v_json_type IS NULL OR v_table_name IS NULL THEN
        RAISE_APPLICATION_ERROR(-20002, 'Missing required fields in JSON');
    END IF;

    IF v_json_type = 'INSERT' THEN
        v_columns := JSON_ARRAY_T(JSON_QUERY(p_json, '$.columns' RETURNING CLOB WITH CONDITIONAL ARRAY WRAPPER));
        v_values := JSON_ARRAY_T(JSON_QUERY(p_json, '$.values' RETURNING CLOB WITH CONDITIONAL ARRAY WRAPPER));
        IF v_columns IS NULL OR v_values IS NULL THEN
            RAISE_APPLICATION_ERROR(-20002, 'Missing columns or values for INSERT');
        END IF;
    ELSIF v_json_type = 'UPDATE' THEN
        v_updates := JSON_ARRAY_T(JSON_QUERY(p_json, '$.updates' RETURNING CLOB WITH CONDITIONAL ARRAY WRAPPER));
        v_filters := JSON_ARRAY_T(JSON_QUERY(p_json, '$.filters' RETURNING CLOB WITH CONDITIONAL ARRAY WRAPPER));
        IF v_updates IS NULL THEN
            RAISE_APPLICATION_ERROR(-20002, 'Missing updates for UPDATE');
        END IF;
    ELSIF v_json_type = 'DELETE' THEN
        v_filters := JSON_ARRAY_T(JSON_QUERY(p_json, '$.filters' RETURNING CLOB WITH CONDITIONAL ARRAY WRAPPER));
    ELSE
        RAISE_APPLICATION_ERROR(-20001, 'Unsupported query type: ' || v_json_type);
    END IF;

    IF v_json_type = 'INSERT' THEN
        v_query := 'INSERT INTO ' || v_table_name || ' ('
             || transform_json_array_to_sql(v_columns, TRUE) || ') VALUES ('
             || transform_json_array_to_sql(v_values) || ')';
    ELSIF v_json_type = 'UPDATE' THEN
        v_query := 'UPDATE ' || v_table_name || ' SET ';
        FOR i IN 0..v_updates.get_size()-1 LOOP
            DECLARE
                j_update JSON_OBJECT_T := TREAT(v_updates.get(i) AS JSON_OBJECT_T);
            BEGIN
                v_query := v_query || j_update.get_string('column') || ' = ' || j_update.get_string('value');
                IF i != v_updates.get_size()-1 THEN
                    v_query := v_query || ', ';
                END IF;
            END;
        END LOOP;
        
        IF v_filters.get_size() > 0 THEN
            v_query := v_query || ' WHERE ';
            FOR i IN 0..v_filters.get_size()-1 LOOP
                DECLARE
                    j_filter JSON_OBJECT_T := TREAT(v_filters.get(i) AS JSON_OBJECT_T);
                BEGIN
                    v_query := v_query || process_condition(j_filter);
                    IF i < v_filters.get_size()-1 THEN
                        v_query := v_query || ' AND ';
                    END IF;
                END;
            END LOOP;
        END IF;
    ELSIF v_json_type = 'DELETE' THEN
        v_query := 'DELETE FROM ' || v_table_name;
        IF v_filters.get_size() > 0 THEN
            v_query := v_query || ' WHERE ';
            FOR i IN 0..v_filters.get_size()-1 LOOP
                DECLARE
                    j_filter JSON_OBJECT_T := TREAT(v_filters.get(i) AS JSON_OBJECT_T);
                BEGIN
                    v_query := v_query || process_condition(j_filter);
                    IF i < v_filters.get_size()-1 THEN
                        v_query := v_query || ' AND ';
                    END IF;
                END;
            END LOOP;
        END IF;
    END IF;

    DBMS_OUTPUT.PUT_LINE('Generated SQL: ' || v_query);
    EXECUTE IMMEDIATE v_query;
    COMMIT;
EXCEPTION
    WHEN OTHERS THEN
        RAISE_APPLICATION_ERROR(-20005, 'Error: ' || SQLERRM);
END;

-- INSERT example
DECLARE
    v_json CLOB;
BEGIN
    v_json := '{
        "type": "INSERT",
        "table": "STUDENTS",
        "columns": ["student_id", "full_name", "class_id", "average_score"],
        "values": [11, "John Smith", "1", "4,2"]
    }';
    task3(v_json);
END;

SELECT * FROM STUDENTS;

-- UPDATE example
DECLARE
    v_json CLOB;
BEGIN
    v_json := '{
        "type": "UPDATE",
        "table": "STUDENTS",
        "updates": [
            {
                "column": "average_score",
                "value": "7.0"
            }
        ],
        "filters": [
            {
                "column": "student_id",
                "type": "IN",
                "query": {
                    "type": "SELECT",
                    "columns": ["student_id"],
                    "tables": ["TOP_STUDENTS"]
                }
            }
        ]
    }';
    task3(v_json);
END;

-- DELETE example
DECLARE
    v_json CLOB;
BEGIN
    v_json := '{
        "type": "DELETE",
        "table": "STUDENTS",
        "filters": [
            {
                "column": "student_id",
                "type": "IN",
                "query": "(SELECT student_id FROM EXPELLED_STUDENTS)"
            }
        ]
    }';
    task3(v_json);
END;

--- Task 4

CREATE OR REPLACE PROCEDURE task4(
    p_json IN CLOB
) IS
    v_query VARCHAR2(4000);
    v_json_type VARCHAR2(50);
    v_table_name VARCHAR2(100);
    v_columns JSON_ARRAY_T;
    v_column_def VARCHAR2(4000);
BEGIN
    IF NOT IS_JSON(p_json) THEN
        RAISE_APPLICATION_ERROR(-20002, 'Invalid JSON format');
    END IF;

    v_json_type := JSON_VALUE(p_json, '$.type');
    v_table_name := JSON_VALUE(p_json, '$.table_name');

    IF v_json_type IS NULL OR v_table_name IS NULL THEN
        RAISE_APPLICATION_ERROR(-20002, 'Missing required fields in JSON');
    END IF;

    IF v_json_type = 'CREATE_TABLE' THEN
        v_columns := JSON_ARRAY_T(JSON_QUERY(p_json, '$.columns' RETURNING CLOB WITH CONDITIONAL ARRAY WRAPPER));

        IF v_columns IS NULL OR v_columns.get_size() = 0 THEN
            RAISE_APPLICATION_ERROR(-20002, 'No columns defined for CREATE TABLE');
        END IF;

        v_query := 'CREATE TABLE ' || v_table_name || ' (';
        FOR i IN 0..v_columns.get_size()-1 LOOP
            DECLARE
                j_column JSON_OBJECT_T := TREAT(v_columns.get(i) AS JSON_OBJECT_T);
                v_name VARCHAR2(100);
                v_type VARCHAR2(100);
                v_constraint VARCHAR2(100);
            BEGIN
                v_name := j_column.get_string('name');
                v_type := j_column.get_string('type');
                v_constraint := j_column.get_string('constraint');

                v_column_def := v_name || ' ' || v_type;
                IF v_constraint IS NOT NULL THEN
                    v_column_def := v_column_def || ' ' || v_constraint;
                END IF;

                v_query := v_query || v_column_def;
                IF i != v_columns.get_size()-1 THEN
                    v_query := v_query || ', ';
                END IF;
            END;
        END LOOP;
        v_query := v_query || ')';

    ELSIF v_json_type = 'DROP_TABLE' THEN
        v_query := 'DROP TABLE IF EXISTS ' || v_table_name;

    ELSE
        RAISE_APPLICATION_ERROR(-20001, 'Unsupported DDL operation: ' || v_json_type);
    END IF;

    DBMS_OUTPUT.PUT_LINE('Generated DDL: ' || v_query);

    BEGIN
        EXECUTE IMMEDIATE v_query;
    EXCEPTION
        WHEN OTHERS THEN
            RAISE_APPLICATION_ERROR(-20005, 'DDL execution error: ' || SQLERRM);
    END;
END;

--CREATE TABLE example
DECLARE
    v_json CLOB;
BEGIN
    v_json := '{
        "type": "CREATE_TABLE",
        "table_name": "TEST",
        "columns": [
            {"name": "id", "type": "NUMBER", "constraint": "PRIMARY KEY"},
            {"name": "name", "type": "VARCHAR2(100)", "constraint": "NOT NULL"}
        ]
    }';

    task4(v_json);
END;

SELECT * FROM TEST;

--DROP TABLE example
DECLARE
    v_json CLOB;
BEGIN
    v_json := '{
        "type": "DROP_TABLE",
        "table_name": "TEST"
    }';

    task4(v_json);
END;

--- Task 5
CREATE OR REPLACE PROCEDURE task5(
    p_json IN CLOB
) IS
    v_query VARCHAR2(4000);
    v_json_type VARCHAR2(50);
    v_table_name VARCHAR2(100);
    v_columns JSON_ARRAY_T;
    v_column_def VARCHAR2(4000);
    v_pk_column VARCHAR2(100);
    v_sequence_name VARCHAR2(100);
    v_trigger_name VARCHAR2(100);
BEGIN
    IF NOT IS_JSON(p_json) THEN
        RAISE_APPLICATION_ERROR(-20002, 'Invalid JSON format');
    END IF;

    v_json_type := JSON_VALUE(p_json, '$.type');
    v_table_name := JSON_VALUE(p_json, '$.table_name');

    IF v_json_type IS NULL OR v_table_name IS NULL THEN
        RAISE_APPLICATION_ERROR(-20002, 'Missing required fields in JSON');
    END IF;

    IF v_json_type = 'CREATE_TABLE' THEN
        v_columns := JSON_ARRAY_T(JSON_QUERY(p_json, '$.columns' RETURNING CLOB WITH CONDITIONAL ARRAY WRAPPER));

        IF v_columns IS NULL OR v_columns.get_size() = 0 THEN
            RAISE_APPLICATION_ERROR(-20002, 'No columns defined for CREATE TABLE');
        END IF;

        v_query := 'CREATE TABLE ' || v_table_name || ' (';
        FOR i IN 0..v_columns.get_size()-1 LOOP
            DECLARE
                j_column JSON_OBJECT_T := TREAT(v_columns.get(i) AS JSON_OBJECT_T);
                v_name VARCHAR2(100);
                v_type VARCHAR2(100);
                v_constraint VARCHAR2(100);
                v_auto_increment BOOLEAN;
            BEGIN
                v_name := j_column.get_string('name');
                v_type := j_column.get_string('type');
                v_constraint := j_column.get_string('constraint');
                v_auto_increment := j_column.get_boolean('auto_increment');

                IF v_auto_increment THEN
                    IF v_pk_column IS NOT NULL THEN
                        RAISE_APPLICATION_ERROR(-20003, 'Only one auto_increment column allowed');
                    END IF;
                    v_pk_column := v_name;
                END IF;

                v_column_def := v_name || ' ' || v_type;
                IF v_constraint IS NOT NULL THEN
                    v_column_def := v_column_def || ' ' || v_constraint;
                END IF;

                v_query := v_query || v_column_def;
                IF i != v_columns.get_size()-1 THEN
                    v_query := v_query || ', ';
                END IF;
            END;
        END LOOP;
        v_query := v_query || ')';

        DBMS_OUTPUT.PUT_LINE('Generated DDL (Table): ' || v_query);
        EXECUTE IMMEDIATE v_query;

        IF v_pk_column IS NOT NULL THEN
            v_sequence_name := v_table_name || '_SEQ';
            v_trigger_name := v_table_name || '_TRG';

            v_query := 'CREATE SEQUENCE ' || v_sequence_name || ' START WITH 1 INCREMENT BY 1 NOCACHE';
            DBMS_OUTPUT.PUT_LINE('Generated DDL (Sequence): ' || v_query);
            EXECUTE IMMEDIATE v_query;
            
            v_query := 'CREATE OR REPLACE TRIGGER ' || v_trigger_name || 
                       ' BEFORE INSERT ON ' || v_table_name || 
                       ' FOR EACH ROW ' ||
                       ' BEGIN ' ||
                       '   :NEW.' || v_pk_column || ' := ' || v_sequence_name || '.NEXTVAL;' ||
                       ' END;';
            DBMS_OUTPUT.PUT_LINE('Generated DDL (Trigger): ' || v_query);
            EXECUTE IMMEDIATE v_query;
        END IF;

    ELSIF v_json_type = 'DROP_TABLE' THEN
        v_query := 'DROP TABLE ' || v_table_name;
        DBMS_OUTPUT.PUT_LINE('Generated DDL: ' || v_query);
        EXECUTE IMMEDIATE v_query;

    ELSE
        RAISE_APPLICATION_ERROR(-20001, 'Unsupported DDL operation: ' || v_json_type);
    END IF;

EXCEPTION
    WHEN OTHERS THEN
        RAISE_APPLICATION_ERROR(-20005, 'DDL execution error: ' || SQLERRM);
END;

--CREATE TABLE example
DECLARE
    v_json CLOB;
BEGIN
    v_json := '{
        "type": "CREATE_TABLE",
        "table_name": "TEST",
        "columns": [
            {"name": "id", "type": "NUMBER", "constraint": "PRIMARY KEY", "auto_increment": true},
            {"name": "name", "type": "VARCHAR2(100)", "constraint": "NOT NULL"}
        ]
    }';

    task5(v_json);
END;

-- INSERT example
DECLARE
    v_json CLOB;
BEGIN
    v_json := '{
        "type": "INSERT",
        "table": "TEST",
        "columns": ["name"],
        "values": ["1"]
    }';
    task3(v_json);
    
    v_json := '{
        "type": "INSERT",
        "table": "TEST",
        "columns": ["name"],
        "values": ["2"]
    }';
    task3(v_json);
END;

SELECT * FROM TEST;

DROP TABLE TEST;
TRUNCATE TABLE TEST;
DROP TRIGGER TEST_TRG;
DROP SEQUENCE TEST_SEQ;
