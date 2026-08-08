CREATE INDEX idx_role_name ON Roles(role_name);

CREATE INDEX idx_customer_login ON Customers(login);
CREATE INDEX idx_customer_email ON Customers(email);
CREATE INDEX idx_customer_role_id ON Customers(role_id);

CREATE INDEX idx_profile_customer_id ON Profiles(customer_id);

CREATE INDEX idx_order_customer_id ON Orders(customer_id);
CREATE INDEX idx_order_date ON Orders(order_date);

CREATE INDEX idx_order_status_customer_id ON Order_Statuses(customer_id);
CREATE INDEX idx_order_status_order_id ON Order_Statuses(order_id);

CREATE INDEX idx_category_name ON Categories(category_name);

CREATE INDEX idx_product_category_id ON Products(category_id);
CREATE INDEX idx_product_name ON Products(product_name);

CREATE INDEX idx_order_product_order_id ON Order_Products(order_id);
CREATE INDEX idx_order_product_product_id ON Order_Products(product_id);

CREATE INDEX idx_ingredient_name ON Ingredients(ingredient_name);

CREATE INDEX idx_product_ingredient_product_id ON Product_Ingredients(product_id);
CREATE INDEX idx_product_ingredient_ingredient_id ON Product_Ingredients(ingredient_id);

CREATE INDEX idx_actionlog_customer_id ON ActionLogs(customer_id);
CREATE INDEX idx_actionlog_date ON ActionLogs(action_date);

SELECT * FROM pg_indexes WHERE tablename = 'categories';
