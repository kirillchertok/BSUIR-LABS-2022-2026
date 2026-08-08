ALTER SESSION SET CURRENT_SCHEMA = C##MY_USER;
SELECT SYS_CONTEXT('USERENV', 'CURRENT_SCHEMA') AS CURRENT_SCHEMA FROM DUAL;
SET SERVEROUTPUT ON;

--- 1

CREATE TABLE CUSTOMERS (
    CUSTOMER_ID NUMBER PRIMARY KEY,
    NAME VARCHAR2(100) NOT NULL,
    EMAIL VARCHAR2(150) UNIQUE,
    CREATED_AT TIMESTAMP DEFAULT SYSTIMESTAMP
);

CREATE TABLE ORDERS (
    ORDER_ID NUMBER PRIMARY KEY,
    CUSTOMER_ID NUMBER,
    ORDER_DATE TIMESTAMP DEFAULT SYSTIMESTAMP,
    TOTAL_AMOUNT NUMBER(10,2),
    CONSTRAINT FK_ORDERS_CUSTOMERS FOREIGN KEY (CUSTOMER_ID) REFERENCES CUSTOMERS(CUSTOMER_ID) ON DELETE CASCADE
);

CREATE TABLE ORDER_ITEMS (
    ITEM_ID NUMBER PRIMARY KEY,
    ORDER_ID NUMBER,
    PRODUCT_NAME VARCHAR2(255) NOT NULL,
    QUANTITY NUMBER(10) NOT NULL,
    PRICE NUMBER(10,2) NOT NULL,
    CONSTRAINT FK_ORDER_ITEMS_ORDERS FOREIGN KEY (ORDER_ID) REFERENCES ORDERS(ORDER_ID) ON DELETE CASCADE
);

BEGIN
   INSERT INTO CUSTOMERS (CUSTOMER_ID, NAME, EMAIL) VALUES (1, 'Customer_1', 'customer1@example.com');
   INSERT INTO CUSTOMERS (CUSTOMER_ID, NAME, EMAIL) VALUES (2, 'Customer_2', 'customer2@example.com');
   INSERT INTO CUSTOMERS (CUSTOMER_ID, NAME, EMAIL) VALUES (3, 'Customer_3', 'customer3@example.com');
   INSERT INTO CUSTOMERS (CUSTOMER_ID, NAME, EMAIL) VALUES (4, 'Customer_4', 'customer4@example.com');
   INSERT INTO CUSTOMERS (CUSTOMER_ID, NAME, EMAIL) VALUES (5, 'Customer_5', 'customer5@example.com');
   
   INSERT INTO ORDERS (ORDER_ID, CUSTOMER_ID, TOTAL_AMOUNT) VALUES (1, 1, 100.00);
   INSERT INTO ORDERS (ORDER_ID, CUSTOMER_ID, TOTAL_AMOUNT) VALUES (2, 2, 200.00);
   INSERT INTO ORDERS (ORDER_ID, CUSTOMER_ID, TOTAL_AMOUNT) VALUES (3, 3, 150.00);
   INSERT INTO ORDERS (ORDER_ID, CUSTOMER_ID, TOTAL_AMOUNT) VALUES (4, 4, 250.00);
   INSERT INTO ORDERS (ORDER_ID, CUSTOMER_ID, TOTAL_AMOUNT) VALUES (5, 5, 300.00);
   
   INSERT INTO ORDER_ITEMS (ITEM_ID, ORDER_ID, PRODUCT_NAME, QUANTITY, PRICE) VALUES (1, 1, 'Item_1', 1, 50.00);
   INSERT INTO ORDER_ITEMS (ITEM_ID, ORDER_ID, PRODUCT_NAME, QUANTITY, PRICE) VALUES (2, 1, 'Item_2', 2, 25.00);
   INSERT INTO ORDER_ITEMS (ITEM_ID, ORDER_ID, PRODUCT_NAME, QUANTITY, PRICE) VALUES (3, 2, 'Item_3', 1, 100.00);
   INSERT INTO ORDER_ITEMS (ITEM_ID, ORDER_ID, PRODUCT_NAME, QUANTITY, PRICE) VALUES (4, 3, 'Item_4', 3, 50.00);
   INSERT INTO ORDER_ITEMS (ITEM_ID, ORDER_ID, PRODUCT_NAME, QUANTITY, PRICE) VALUES (5, 4, 'Item_5', 1, 250.00);
   
   COMMIT;
   DBMS_OUTPUT.PUT_LINE('Tables populated successfully');
EXCEPTION
   WHEN OTHERS THEN
      ROLLBACK;
      DBMS_OUTPUT.PUT_LINE('Error populating tables: ' || SQLERRM);
END;
/

TRUNCATE TABLE CUSTOMERS;
TRUNCATE TABLE ORDERS;
TRUNCATE TABLE ORDER_ITEMS;
   
TRUNCATE TABLE CUSTOMERS_LOG;
TRUNCATE TABLE ORDERS_LOG;
TRUNCATE TABLE ORDER_ITEMS_LOG;
   
TRUNCATE TABLE REPORT_HISTORY;

DROP TABLE CUSTOMERS_LOG;
DROP TABLE ORDERS_LOG;
DROP TABLE ORDER_ITEMS_LOG;

SELECT * FROM ORDERS;
SELECT * FROM CUSTOMERS;
SELECT * FROM CUSTOMERS_LOG;

--- 2
CREATE TABLE CUSTOMERS_LOG (
    LOG_ID NUMBER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    OPERATION_TYPE VARCHAR2(10),
    CUSTOMER_ID NUMBER,
    NAME_OLD VARCHAR2(100),
    NAME_NEW VARCHAR2(100),
    EMAIL_OLD VARCHAR2(150),
    EMAIL_NEW VARCHAR2(150),
    CHANGED_AT TIMESTAMP DEFAULT SYSTIMESTAMP,
	IS_REVERTED NUMBER(1) DEFAULT 0
);

CREATE TABLE ORDERS_LOG (
    LOG_ID NUMBER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    OPERATION_TYPE VARCHAR2(10),
    ORDER_ID NUMBER,
    CUSTOMER_ID_OLD NUMBER,
    CUSTOMER_ID_NEW NUMBER,
    ORDER_DATE_OLD TIMESTAMP,
    ORDER_DATE_NEW TIMESTAMP,
    TOTAL_AMOUNT_OLD NUMBER(10,2),
    TOTAL_AMOUNT_NEW NUMBER(10,2),
    CHANGED_AT TIMESTAMP DEFAULT SYSTIMESTAMP,
	IS_REVERTED NUMBER(1) DEFAULT 0
);

CREATE TABLE ORDER_ITEMS_LOG (
    LOG_ID NUMBER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    OPERATION_TYPE VARCHAR2(10),
    ITEM_ID NUMBER,
    ORDER_ID_OLD NUMBER,
    ORDER_ID_NEW NUMBER,
    PRODUCT_NAME_OLD VARCHAR2(255),
    PRODUCT_NAME_NEW VARCHAR2(255),
    QUANTITY_OLD NUMBER(10),
    QUANTITY_NEW NUMBER(10),
    PRICE_OLD NUMBER(10,2),
    PRICE_NEW NUMBER(10,2),
    CHANGED_AT TIMESTAMP DEFAULT SYSTIMESTAMP,
	IS_REVERTED NUMBER(1) DEFAULT 0
);

CREATE OR REPLACE TRIGGER TRG_CUSTOMERS_LOG 
AFTER INSERT OR UPDATE OR DELETE ON CUSTOMERS 
FOR EACH ROW 
BEGIN
    IF INSERTING THEN
        INSERT INTO CUSTOMERS_LOG (OPERATION_TYPE, CUSTOMER_ID, NAME_NEW, EMAIL_NEW, CHANGED_AT)
        VALUES ('INSERT', :NEW.CUSTOMER_ID, :NEW.NAME, :NEW.EMAIL, SYSTIMESTAMP);

    ELSIF UPDATING THEN
        INSERT INTO CUSTOMERS_LOG (OPERATION_TYPE, CUSTOMER_ID, NAME_OLD, NAME_NEW, EMAIL_OLD, EMAIL_NEW, CHANGED_AT)
        VALUES ('UPDATE', :OLD.CUSTOMER_ID, :OLD.NAME, :NEW.NAME, :OLD.EMAIL, :NEW.EMAIL, SYSTIMESTAMP);

    ELSIF DELETING THEN
        INSERT INTO CUSTOMERS_LOG (OPERATION_TYPE, CUSTOMER_ID, NAME_OLD, EMAIL_OLD, CHANGED_AT)
        VALUES ('DELETE', :OLD.CUSTOMER_ID, :OLD.NAME, :OLD.EMAIL, SYSTIMESTAMP);
    END IF;
END;

CREATE OR REPLACE TRIGGER TRG_ORDERS_LOG 
AFTER INSERT OR UPDATE OR DELETE ON ORDERS 
FOR EACH ROW 
BEGIN
    IF INSERTING THEN
        INSERT INTO ORDERS_LOG (OPERATION_TYPE, ORDER_ID, CUSTOMER_ID_NEW, ORDER_DATE_NEW, TOTAL_AMOUNT_NEW, CHANGED_AT)
        VALUES ('INSERT', :NEW.ORDER_ID, :NEW.CUSTOMER_ID, :NEW.ORDER_DATE, :NEW.TOTAL_AMOUNT, SYSTIMESTAMP);

    ELSIF UPDATING THEN
        INSERT INTO ORDERS_LOG (OPERATION_TYPE, ORDER_ID, CUSTOMER_ID_OLD, CUSTOMER_ID_NEW, ORDER_DATE_OLD, ORDER_DATE_NEW, TOTAL_AMOUNT_OLD, TOTAL_AMOUNT_NEW, CHANGED_AT)
        VALUES ('UPDATE', :OLD.ORDER_ID, :OLD.CUSTOMER_ID, :NEW.CUSTOMER_ID, :OLD.ORDER_DATE, :NEW.ORDER_DATE, :OLD.TOTAL_AMOUNT, :NEW.TOTAL_AMOUNT, SYSTIMESTAMP);

    ELSIF DELETING THEN
        INSERT INTO ORDERS_LOG (OPERATION_TYPE, ORDER_ID, CUSTOMER_ID_OLD, ORDER_DATE_OLD, TOTAL_AMOUNT_OLD, CHANGED_AT)
        VALUES ('DELETE', :OLD.ORDER_ID, :OLD.CUSTOMER_ID, :OLD.ORDER_DATE, :OLD.TOTAL_AMOUNT, SYSTIMESTAMP);
    END IF;
END;

CREATE OR REPLACE TRIGGER TRG_ORDER_ITEMS_LOG 
AFTER INSERT OR UPDATE OR DELETE ON ORDER_ITEMS 
FOR EACH ROW 
BEGIN
    IF INSERTING THEN
        INSERT INTO ORDER_ITEMS_LOG (OPERATION_TYPE, ITEM_ID, ORDER_ID_NEW, PRODUCT_NAME_NEW, QUANTITY_NEW, PRICE_NEW, CHANGED_AT)
        VALUES ('INSERT', :NEW.ITEM_ID, :NEW.ORDER_ID, :NEW.PRODUCT_NAME, :NEW.QUANTITY, :NEW.PRICE, SYSTIMESTAMP);

    ELSIF UPDATING THEN
        INSERT INTO ORDER_ITEMS_LOG (OPERATION_TYPE, ITEM_ID, ORDER_ID_OLD, ORDER_ID_NEW, PRODUCT_NAME_OLD, PRODUCT_NAME_NEW, QUANTITY_OLD, QUANTITY_NEW, PRICE_OLD, PRICE_NEW, CHANGED_AT)
        VALUES ('UPDATE', :OLD.ITEM_ID, :OLD.ORDER_ID, :NEW.ORDER_ID, :OLD.PRODUCT_NAME, :NEW.PRODUCT_NAME, :OLD.QUANTITY, :NEW.QUANTITY, :OLD.PRICE, :NEW.PRICE, SYSTIMESTAMP);

    ELSIF DELETING THEN
        INSERT INTO ORDER_ITEMS_LOG (OPERATION_TYPE, ITEM_ID, ORDER_ID_OLD, PRODUCT_NAME_OLD, QUANTITY_OLD, PRICE_OLD, CHANGED_AT)
        VALUES ('DELETE', :OLD.ITEM_ID, :OLD.ORDER_ID, :OLD.PRODUCT_NAME, :OLD.QUANTITY, :OLD.PRICE, SYSTIMESTAMP);
    END IF;
END;

SELECT * FROM ORDER_ITEMS;
SELECT * FROM CUSTOMERS;
SELECT * FROM ORDERS;
SELECT * FROM CUSTOMERS_LOG;

INSERT INTO CUSTOMERS (CUSTOMER_ID, NAME, EMAIL) 
VALUES (6, 'Customer_6', 'customer6@example.com');

UPDATE CUSTOMERS 
SET EMAIL = 'test2@example.com' 
WHERE CUSTOMER_ID = 2;

DELETE FROM CUSTOMERS WHERE customer_id=1;

INSERT INTO ORDERS (ORDER_ID, CUSTOMER_ID, ORDER_DATE, TOTAL_AMOUNT) 
VALUES (6, 3, SYSTIMESTAMP, 1500.00);

UPDATE ORDERS 
SET TOTAL_AMOUNT = 2550.00 
WHERE ORDER_ID = 2;

DELETE FROM ORDERS WHERE ORDER_ID=1;

INSERT INTO ORDER_ITEMS (ITEM_ID, ORDER_ID, PRODUCT_NAME, QUANTITY, PRICE) 
VALUES (6, 4, 'Item_6', 1, 1500.00);

UPDATE ORDER_ITEMS 
SET QUANTITY = 2, PRICE = 1275.00 
WHERE ITEM_ID = 5;

DELETE FROM ORDER_ITEMS WHERE item_id=4;

-- 3

CREATE OR REPLACE PACKAGE rollback_pkg AS
    PROCEDURE rollback_to_datetime(p_target_time TIMESTAMP);
    PROCEDURE rollback_by_interval(p_interval_ms NUMBER);
END rollback_pkg;

CREATE OR REPLACE PACKAGE BODY rollback_pkg AS

    PROCEDURE rollback_to_datetime(p_target_time TIMESTAMP) IS
        CURSOR c_customer_logs IS
            SELECT * FROM CUSTOMERS_LOG 
            WHERE CHANGED_AT >= p_target_time AND IS_REVERTED = 0;
        
        CURSOR c_order_logs IS
            SELECT * FROM ORDERS_LOG 
            WHERE CHANGED_AT >= p_target_time AND IS_REVERTED = 0;
        
        CURSOR c_order_items_logs IS
            SELECT * FROM ORDER_ITEMS_LOG 
            WHERE CHANGED_AT >= p_target_time AND IS_REVERTED = 0;
        
        v_customer_log CUSTOMERS_LOG%ROWTYPE;
        v_order_log ORDERS_LOG%ROWTYPE;
        v_order_item_log ORDER_ITEMS_LOG%ROWTYPE;
    BEGIN
        
        FOR v_customer_log IN c_customer_logs LOOP
            BEGIN
                IF v_customer_log.OPERATION_TYPE = 'INSERT' THEN
                    BEGIN
                        DELETE FROM CUSTOMERS WHERE CUSTOMER_ID = v_customer_log.CUSTOMER_ID;
                        DBMS_OUTPUT.PUT_LINE('Удаление клиента с ID ' || v_customer_log.CUSTOMER_ID || ' выполнено успешно.');
                    EXCEPTION
                        WHEN OTHERS THEN
                            DBMS_OUTPUT.PUT_LINE('Ошибка при удалении клиента с ID ' || v_customer_log.CUSTOMER_ID || ' при операции INSERT: ' || SQLERRM);
                    END;
                END IF;
                
                IF v_customer_log.OPERATION_TYPE = 'DELETE' THEN
                    BEGIN
                        INSERT INTO CUSTOMERS (CUSTOMER_ID, NAME, EMAIL, CREATED_AT)
                        VALUES (v_customer_log.CUSTOMER_ID, v_customer_log.NAME_OLD, v_customer_log.EMAIL_OLD, v_customer_log.CHANGED_AT);
                        DBMS_OUTPUT.PUT_LINE('Восстановление клиента с ID ' || v_customer_log.CUSTOMER_ID || ' выполнено успешно.');
                    EXCEPTION
                        WHEN DUP_VAL_ON_INDEX THEN
                            DBMS_OUTPUT.PUT_LINE('Ошибка восстановления: клиент с ID ' || v_customer_log.CUSTOMER_ID || ' уже существует (DUP_VAL_ON_INDEX).');
                        WHEN OTHERS THEN
                            DBMS_OUTPUT.PUT_LINE('Ошибка при восстановлении клиента с ID ' || v_customer_log.CUSTOMER_ID || ' при операции DELETE: ' || SQLERRM);
                    END;
                END IF;
                
                IF v_customer_log.OPERATION_TYPE = 'UPDATE' THEN
                    BEGIN
                        UPDATE CUSTOMERS
                        SET NAME = v_customer_log.NAME_OLD, EMAIL = v_customer_log.EMAIL_OLD
                        WHERE CUSTOMER_ID = v_customer_log.CUSTOMER_ID;
                        DBMS_OUTPUT.PUT_LINE('Откат обновлений для клиента с ID ' || v_customer_log.CUSTOMER_ID || ' выполнен успешно.');
                    EXCEPTION
                        WHEN NO_DATA_FOUND THEN
                            DBMS_OUTPUT.PUT_LINE('Ошибка при откате обновлений: клиент с ID ' || v_customer_log.CUSTOMER_ID || ' не найден для обновления.');
                        WHEN OTHERS THEN
                            DBMS_OUTPUT.PUT_LINE('Ошибка при откате обновлений для клиента с ID ' || v_customer_log.CUSTOMER_ID || ': ' || SQLERRM);
                    END;
                END IF;
                
                UPDATE CUSTOMERS_LOG 
                SET IS_REVERTED = 1 
                WHERE LOG_ID = v_customer_log.LOG_ID;
            EXCEPTION
                WHEN OTHERS THEN
                    DBMS_OUTPUT.PUT_LINE('Ошибка при обработке клиента с ID ' || v_customer_log.CUSTOMER_ID || ': ' || SQLERRM);
            END;
        END LOOP;

        FOR v_order_log IN c_order_logs LOOP
            BEGIN
                IF v_order_log.OPERATION_TYPE = 'INSERT' THEN
                    BEGIN
                        DELETE FROM ORDERS WHERE ORDER_ID = v_order_log.ORDER_ID;
                        DBMS_OUTPUT.PUT_LINE('Удаление заказа с ID ' || v_order_log.ORDER_ID || ' выполнено успешно.');
                    EXCEPTION
                        WHEN OTHERS THEN
                            DBMS_OUTPUT.PUT_LINE('Ошибка при удалении заказа с ID ' || v_order_log.ORDER_ID || ' при операции INSERT: ' || SQLERRM);
                    END;
                END IF;
                
                IF v_order_log.OPERATION_TYPE = 'DELETE' THEN
                    BEGIN
                        INSERT INTO ORDERS (ORDER_ID, CUSTOMER_ID, ORDER_DATE, TOTAL_AMOUNT)
                        VALUES (v_order_log.ORDER_ID, v_order_log.CUSTOMER_ID_OLD, v_order_log.ORDER_DATE_OLD, v_order_log.TOTAL_AMOUNT_OLD);
                        DBMS_OUTPUT.PUT_LINE('Восстановление заказа с ID ' || v_order_log.ORDER_ID || ' выполнено успешно.');
                    EXCEPTION
                        WHEN DUP_VAL_ON_INDEX THEN
                            DBMS_OUTPUT.PUT_LINE('Ошибка восстановления: заказ с ID ' || v_order_log.ORDER_ID || ' уже существует (DUP_VAL_ON_INDEX).');
                        WHEN OTHERS THEN
                            DBMS_OUTPUT.PUT_LINE('Ошибка при восстановлении заказа с ID ' || v_order_log.ORDER_ID || ' при операции DELETE: ' || SQLERRM);
                    END;
                END IF;
                
                IF v_order_log.OPERATION_TYPE = 'UPDATE' THEN
                    BEGIN
                        UPDATE ORDERS
                        SET CUSTOMER_ID = v_order_log.CUSTOMER_ID_OLD,
                            ORDER_DATE = v_order_log.ORDER_DATE_OLD,
                            TOTAL_AMOUNT = v_order_log.TOTAL_AMOUNT_OLD
                        WHERE ORDER_ID = v_order_log.ORDER_ID;
                        DBMS_OUTPUT.PUT_LINE('Откат обновлений для заказа с ID ' || v_order_log.ORDER_ID || ' выполнен успешно.');
                    EXCEPTION
                        WHEN NO_DATA_FOUND THEN
                            DBMS_OUTPUT.PUT_LINE('Ошибка при откате обновлений: заказ с ID ' || v_order_log.ORDER_ID || ' не найден для обновления.');
                        WHEN OTHERS THEN
                            DBMS_OUTPUT.PUT_LINE('Ошибка при откате обновлений для заказа с ID ' || v_order_log.ORDER_ID || ': ' || SQLERRM);
                    END;
                END IF;

                UPDATE ORDERS_LOG 
                SET IS_REVERTED = 1 
                WHERE LOG_ID = v_order_log.LOG_ID;
            EXCEPTION
                WHEN OTHERS THEN
                    DBMS_OUTPUT.PUT_LINE('Ошибка при обработке заказа с ID ' || v_order_log.ORDER_ID || ': ' || SQLERRM);
            END;
        END LOOP;

        FOR v_order_item_log IN c_order_items_logs LOOP
            BEGIN
                IF v_order_item_log.OPERATION_TYPE = 'INSERT' THEN
                    BEGIN
                        DELETE FROM ORDER_ITEMS WHERE ITEM_ID = v_order_item_log.ITEM_ID;
                        DBMS_OUTPUT.PUT_LINE('Удаление позиции заказа с ITEM_ID ' || v_order_item_log.ITEM_ID || ' выполнено успешно.');
                    EXCEPTION
                        WHEN OTHERS THEN
                            DBMS_OUTPUT.PUT_LINE('Ошибка при удалении позиции заказа с ITEM_ID ' || v_order_item_log.ITEM_ID || ' при операции INSERT: ' || SQLERRM);
                    END;
                END IF;

                IF v_order_item_log.OPERATION_TYPE = 'DELETE' THEN
                    BEGIN
                        INSERT INTO ORDER_ITEMS (ITEM_ID, ORDER_ID, PRODUCT_NAME, QUANTITY, PRICE)
                        VALUES (v_order_item_log.ITEM_ID, v_order_item_log.ORDER_ID_OLD, v_order_item_log.PRODUCT_NAME_OLD, v_order_item_log.QUANTITY_OLD, v_order_item_log.PRICE_OLD);
                        DBMS_OUTPUT.PUT_LINE('Восстановление позиции заказа с ITEM_ID ' || v_order_item_log.ITEM_ID || ' выполнено успешно.');
                    EXCEPTION
                        WHEN DUP_VAL_ON_INDEX THEN
                            DBMS_OUTPUT.PUT_LINE('Ошибка восстановления: позиция заказа с ITEM_ID ' || v_order_item_log.ITEM_ID || ' уже существует (DUP_VAL_ON_INDEX).');
                        WHEN OTHERS THEN
                            DBMS_OUTPUT.PUT_LINE('Ошибка при восстановлении позиции заказа с ITEM_ID ' || v_order_item_log.ITEM_ID || ' при операции DELETE: ' || SQLERRM);
                    END;
                END IF;

                IF v_order_item_log.OPERATION_TYPE = 'UPDATE' THEN
                    BEGIN
                        UPDATE ORDER_ITEMS
                        SET ORDER_ID = v_order_item_log.ORDER_ID_OLD,
                            PRODUCT_NAME = v_order_item_log.PRODUCT_NAME_OLD,
                            QUANTITY = v_order_item_log.QUANTITY_OLD,
                            PRICE = v_order_item_log.PRICE_OLD
                        WHERE ITEM_ID = v_order_item_log.ITEM_ID;
                        DBMS_OUTPUT.PUT_LINE('Откат обновлений для позиции заказа с ITEM_ID ' || v_order_item_log.ITEM_ID || ' выполнен успешно.');
                    EXCEPTION
                        WHEN NO_DATA_FOUND THEN
                            DBMS_OUTPUT.PUT_LINE('Ошибка при откате обновлений: позиция заказа с ITEM_ID ' || v_order_item_log.ITEM_ID || ' не найдена для обновления.');
                        WHEN OTHERS THEN
                            DBMS_OUTPUT.PUT_LINE('Ошибка при откате обновлений для позиции заказа с ITEM_ID ' || v_order_item_log.ITEM_ID || ': ' || SQLERRM);
                    END;
                END IF;
                
                UPDATE ORDER_ITEMS_LOG 
                SET IS_REVERTED = 1 
                WHERE LOG_ID = v_order_item_log.LOG_ID;
            EXCEPTION
                WHEN OTHERS THEN
                    DBMS_OUTPUT.PUT_LINE('Ошибка при обработке позиции заказа с ITEM_ID ' || v_order_item_log.ITEM_ID || ': ' || SQLERRM);
            END;
        END LOOP;

        COMMIT;
    EXCEPTION
        WHEN OTHERS THEN
            DBMS_OUTPUT.PUT_LINE('Ошибка при откате изменений: ' || SQLERRM);
            ROLLBACK;
    END rollback_to_datetime;

    PROCEDURE rollback_by_interval(p_interval_ms NUMBER) IS
        v_target_time TIMESTAMP;
    BEGIN
        v_target_time := SYSTIMESTAMP - NUMTODSINTERVAL(p_interval_ms / 1000, 'SECOND');
        rollback_to_datetime(v_target_time);
    END rollback_by_interval;

END rollback_pkg;

CREATE OR REPLACE PACKAGE rollback_pkg AS
    -- Перегруженная процедура
    PROCEDURE perform_rollback(p_target TIMESTAMP);
    PROCEDURE perform_rollback(p_interval_ms NUMBER);
END rollback_pkg;
/

CREATE OR REPLACE PACKAGE BODY rollback_pkg AS

    -- Общая внутренняя процедура для выполнения отката
    PROCEDURE do_rollback(p_target_time TIMESTAMP) IS
        CURSOR c_customer_logs IS
            SELECT * FROM CUSTOMERS_LOG 
            WHERE CHANGED_AT >= p_target_time AND IS_REVERTED = 0;
        
        CURSOR c_order_logs IS
            SELECT * FROM ORDERS_LOG 
            WHERE CHANGED_AT >= p_target_time AND IS_REVERTED = 0;
        
        CURSOR c_order_items_logs IS
            SELECT * FROM ORDER_ITEMS_LOG 
            WHERE CHANGED_AT >= p_target_time AND IS_REVERTED = 0;
        
        v_customer_log CUSTOMERS_LOG%ROWTYPE;
        v_order_log ORDERS_LOG%ROWTYPE;
        v_order_item_log ORDER_ITEMS_LOG%ROWTYPE;
    BEGIN
        -- Обработка CUSTOMERS
        FOR v_customer_log IN c_customer_logs LOOP
            BEGIN
                IF v_customer_log.OPERATION_TYPE = 'INSERT' THEN
                    DELETE FROM CUSTOMERS WHERE CUSTOMER_ID = v_customer_log.CUSTOMER_ID;
                ELSIF v_customer_log.OPERATION_TYPE = 'DELETE' THEN
                    INSERT INTO CUSTOMERS (CUSTOMER_ID, NAME, EMAIL, CREATED_AT)
                    VALUES (v_customer_log.CUSTOMER_ID, v_customer_log.NAME_OLD, v_customer_log.EMAIL_OLD, v_customer_log.CHANGED_AT);
                ELSIF v_customer_log.OPERATION_TYPE = 'UPDATE' THEN
                    UPDATE CUSTOMERS
                    SET NAME = v_customer_log.NAME_OLD, EMAIL = v_customer_log.EMAIL_OLD
                    WHERE CUSTOMER_ID = v_customer_log.CUSTOMER_ID;
                END IF;
                
                UPDATE CUSTOMERS_LOG SET IS_REVERTED = 1 WHERE LOG_ID = v_customer_log.LOG_ID;
            EXCEPTION
                WHEN OTHERS THEN
                    DBMS_OUTPUT.PUT_LINE('Ошибка при обработке клиента с ID ' || v_customer_log.CUSTOMER_ID || ': ' || SQLERRM);
            END;
        END LOOP;

        -- Обработка ORDERS
        FOR v_order_log IN c_order_logs LOOP
            BEGIN
                IF v_order_log.OPERATION_TYPE = 'INSERT' THEN
                    DELETE FROM ORDERS WHERE ORDER_ID = v_order_log.ORDER_ID;
                ELSIF v_order_log.OPERATION_TYPE = 'DELETE' THEN
                    INSERT INTO ORDERS (ORDER_ID, CUSTOMER_ID, ORDER_DATE, TOTAL_AMOUNT)
                    VALUES (v_order_log.ORDER_ID, v_order_log.CUSTOMER_ID_OLD, v_order_log.ORDER_DATE_OLD, v_order_log.TOTAL_AMOUNT_OLD);
                ELSIF v_order_log.OPERATION_TYPE = 'UPDATE' THEN
                    UPDATE ORDERS
                    SET CUSTOMER_ID = v_order_log.CUSTOMER_ID_OLD,
                        ORDER_DATE = v_order_log.ORDER_DATE_OLD,
                        TOTAL_AMOUNT = v_order_log.TOTAL_AMOUNT_OLD
                    WHERE ORDER_ID = v_order_log.ORDER_ID;
                END IF;
                
                UPDATE ORDERS_LOG SET IS_REVERTED = 1 WHERE LOG_ID = v_order_log.LOG_ID;
            EXCEPTION
                WHEN OTHERS THEN
                    DBMS_OUTPUT.PUT_LINE('Ошибка при обработке заказа с ID ' || v_order_log.ORDER_ID || ': ' || SQLERRM);
            END;
        END LOOP;

        -- Обработка ORDER_ITEMS
        FOR v_order_item_log IN c_order_items_logs LOOP
            BEGIN
                IF v_order_item_log.OPERATION_TYPE = 'INSERT' THEN
                    DELETE FROM ORDER_ITEMS WHERE ITEM_ID = v_order_item_log.ITEM_ID;
                ELSIF v_order_item_log.OPERATION_TYPE = 'DELETE' THEN
                    INSERT INTO ORDER_ITEMS (ITEM_ID, ORDER_ID, PRODUCT_NAME, QUANTITY, PRICE)
                    VALUES (v_order_item_log.ITEM_ID, v_order_item_log.ORDER_ID_OLD, v_order_item_log.PRODUCT_NAME_OLD, v_order_item_log.QUANTITY_OLD, v_order_item_log.PRICE_OLD);
                ELSIF v_order_item_log.OPERATION_TYPE = 'UPDATE' THEN
                    UPDATE ORDER_ITEMS
                    SET ORDER_ID = v_order_item_log.ORDER_ID_OLD,
                        PRODUCT_NAME = v_order_item_log.PRODUCT_NAME_OLD,
                        QUANTITY = v_order_item_log.QUANTITY_OLD,
                        PRICE = v_order_item_log.PRICE_OLD
                    WHERE ITEM_ID = v_order_item_log.ITEM_ID;
                END IF;
                
                UPDATE ORDER_ITEMS_LOG SET IS_REVERTED = 1 WHERE LOG_ID = v_order_item_log.LOG_ID;
            EXCEPTION
                WHEN OTHERS THEN
                    DBMS_OUTPUT.PUT_LINE('Ошибка при обработке позиции заказа с ITEM_ID ' || v_order_item_log.ITEM_ID || ': ' || SQLERRM);
            END;
        END LOOP;

        COMMIT;
        DBMS_OUTPUT.PUT_LINE('Откат до ' || TO_CHAR(p_target_time, 'YYYY-MM-DD HH24:MI:SS') || ' выполнен успешно.');
    EXCEPTION
        WHEN OTHERS THEN
            DBMS_OUTPUT.PUT_LINE('Ошибка при откате изменений: ' || SQLERRM);
            ROLLBACK;
    END do_rollback;

    -- Вариант с датой-временем
    PROCEDURE perform_rollback(p_target TIMESTAMP) IS
    BEGIN
        DBMS_OUTPUT.PUT_LINE('Выполняю откат до указанного времени: ' || TO_CHAR(p_target, 'YYYY-MM-DD HH24:MI:SS'));
        do_rollback(p_target);
    END perform_rollback;

    -- Вариант с интервалом в миллисекундах
    PROCEDURE perform_rollback(p_interval_ms NUMBER) IS
        v_target_time TIMESTAMP;
    BEGIN
        v_target_time := SYSTIMESTAMP - NUMTODSINTERVAL(p_interval_ms / 1000, 'SECOND');
        DBMS_OUTPUT.PUT_LINE('Выполняю откат на ' || p_interval_ms || ' мс назад (до ' || TO_CHAR(v_target_time, 'YYYY-MM-DD HH24:MI:SS') || ')');
        do_rollback(v_target_time);
    END perform_rollback;

END rollback_pkg;
/

BEGIN
    rollback_pkg.perform_rollback(TO_TIMESTAMP('2025-04-23 17:44:56', 'YYYY-MM-DD HH24:MI:SS'));
END;
/

BEGIN
    rollback_pkg.perform_rollback(300000);
END;
/

SELECT * FROM CUSTOMERS;
SELECT * FROM ORDERS;

--- 4

CREATE TABLE REPORT_HISTORY (
    REPORT_TIMESTAMP TIMESTAMP PRIMARY KEY,
    REPORT_CONTENT CLOB                    
);

CREATE OR REPLACE PROCEDURE generate_change_report(p_start_time TIMESTAMP DEFAULT NULL) IS
    v_report_time TIMESTAMP := SYSTIMESTAMP;
    v_last_report_time TIMESTAMP;
    v_html CLOB;

    v_insert_customers NUMBER := 0;
    v_update_customers NUMBER := 0;
    v_delete_customers NUMBER := 0;

    v_insert_orders NUMBER := 0;
    v_update_orders NUMBER := 0;
    v_delete_orders NUMBER := 0;

    v_insert_order_items NUMBER := 0;
    v_update_order_items NUMBER := 0;
    v_delete_order_items NUMBER := 0;
BEGIN
    SELECT MAX(REPORT_TIMESTAMP) INTO v_last_report_time FROM REPORT_HISTORY;

    IF p_start_time IS NOT NULL THEN
        v_last_report_time := p_start_time;
    END IF;

    IF v_last_report_time IS NULL THEN
        v_last_report_time := SYSTIMESTAMP - INTERVAL '1' DAY;
    END IF;

    SELECT COUNT(*) INTO v_insert_customers FROM CUSTOMERS_LOG WHERE OPERATION_TYPE = 'INSERT' AND CHANGED_AT >= v_last_report_time AND IS_REVERTED = 0;
    SELECT COUNT(*) INTO v_update_customers FROM CUSTOMERS_LOG WHERE OPERATION_TYPE = 'UPDATE' AND CHANGED_AT >= v_last_report_time AND IS_REVERTED = 0;
    SELECT COUNT(*) INTO v_delete_customers FROM CUSTOMERS_LOG WHERE OPERATION_TYPE = 'DELETE' AND CHANGED_AT >= v_last_report_time AND IS_REVERTED = 0;

    SELECT COUNT(*) INTO v_insert_orders FROM ORDERS_LOG WHERE OPERATION_TYPE = 'INSERT' AND CHANGED_AT >= v_last_report_time AND IS_REVERTED = 0;
    SELECT COUNT(*) INTO v_update_orders FROM ORDERS_LOG WHERE OPERATION_TYPE = 'UPDATE' AND CHANGED_AT >= v_last_report_time AND IS_REVERTED = 0;
    SELECT COUNT(*) INTO v_delete_orders FROM ORDERS_LOG WHERE OPERATION_TYPE = 'DELETE' AND CHANGED_AT >= v_last_report_time AND IS_REVERTED = 0;

    SELECT COUNT(*) INTO v_insert_order_items FROM ORDER_ITEMS_LOG WHERE OPERATION_TYPE = 'INSERT' AND CHANGED_AT >= v_last_report_time AND IS_REVERTED = 0;
    SELECT COUNT(*) INTO v_update_order_items FROM ORDER_ITEMS_LOG WHERE OPERATION_TYPE = 'UPDATE' AND CHANGED_AT >= v_last_report_time AND IS_REVERTED = 0;
    SELECT COUNT(*) INTO v_delete_order_items FROM ORDER_ITEMS_LOG WHERE OPERATION_TYPE = 'DELETE' AND CHANGED_AT >= v_last_report_time AND IS_REVERTED = 0;

    v_html := '<html><head><title>Отчет об изменениях</title></head><body>';
    v_html := v_html || '<h2>Отчет об изменениях с ' || TO_CHAR(v_last_report_time, 'YYYY-MM-DD HH24:MI:SS') || ' по ' || TO_CHAR(v_report_time, 'YYYY-MM-DD HH24:MI:SS') || '</h2>';
    
    v_html := v_html || '<table border="1"><tr><th>Таблица</th><th>INSERT</th><th>UPDATE</th><th>DELETE</th></tr>';
    v_html := v_html || '<tr><td>CUSTOMERS</td><td>' || v_insert_customers || '</td><td>' || v_update_customers || '</td><td>' || v_delete_customers || '</td></tr>';
    v_html := v_html || '<tr><td>ORDERS</td><td>' || v_insert_orders || '</td><td>' || v_update_orders || '</td><td>' || v_delete_orders || '</td></tr>';
    v_html := v_html || '<tr><td>ORDER_ITEMS</td><td>' || v_insert_order_items || '</td><td>' || v_update_order_items || '</td><td>' || v_delete_order_items || '</td></tr>';
    v_html := v_html || '</table></body></html>';

    INSERT INTO REPORT_HISTORY (REPORT_TIMESTAMP, REPORT_CONTENT) 
    VALUES (v_report_time, v_html);

    COMMIT;

    DBMS_OUTPUT.PUT_LINE('Отчет успешно сформирован и сохранен.');
EXCEPTION
    WHEN OTHERS THEN
        DBMS_OUTPUT.PUT_LINE('Ошибка при генерации отчета: ' || SQLERRM);
        ROLLBACK;
END generate_change_report;

SELECT * FROM REPORT_HISTORY;

BEGIN
    generate_change_report;
END;

BEGIN
    generate_change_report(TO_TIMESTAMP('2025-05-27 20:00:00', 'YYYY-MM-DD HH24:MI:SS'));
END;
/
