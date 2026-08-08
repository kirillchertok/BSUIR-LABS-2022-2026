CREATE TABLE Roles (
    role_id SERIAL PRIMARY KEY,
    role_name CHAR(50) NOT NULL,
    role_description TEXT NOT NULL
);
CREATE TABLE Customers (
    customer_id SERIAL PRIMARY KEY,
    login CHAR(20) NOT NULL,
    password CHAR(20) NOT NULL,
    email CHAR(30) NOT NULL,
    name CHAR(30) NOT NULL,
    surname CHAR(30) NOT NULL,
    registration_date DATE NOT NULL,
    role_id INT NOT NULL,
    profile_id INT NOT NULL,
    FOREIGN KEY (role_id) REFERENCES Roles(role_id) ON DELETE RESTRICT
);

CREATE TABLE Profiles (
    profile_id SERIAL PRIMARY KEY,
    address CHAR(100),
    phone_number CHAR(13),
    birthday DATE,
    gender BOOLEAN,
    customer_id INT NOT NULL
);

ALTER TABLE Profiles
ADD FOREIGN KEY (customer_id) REFERENCES Customers(customer_id);

ALTER TABLE Customers
ADD FOREIGN KEY (profile_id) REFERENCES Profiles(profile_id) ON DELETE CASCADE;

CREATE TABLE Orders (
    order_id SERIAL PRIMARY KEY,
    order_date DATE NOT NULL,
    order_sum DECIMAL(10, 2) NOT NULL,
    order_status CHAR(10) NOT NULL,
    customer_id INT,
    FOREIGN KEY (customer_id) REFERENCES Customers(customer_id) ON DELETE SET NULL
);

CREATE TABLE Order_Statuses (
    order_status_id SERIAL PRIMARY KEY,
    previous_status CHAR(50),
    current_status CHAR(50),
    change_date TIMESTAMP,
    customer_id INT NOT NULL,
    order_id INT NOT NULL,
    FOREIGN KEY (customer_id) REFERENCES Customers(customer_id),
    FOREIGN KEY (order_id) REFERENCES Orders(order_id)
);

CREATE TABLE Categories (
    category_id SERIAL PRIMARY KEY,
    category_name CHAR(50) NOT NULL
);

CREATE TABLE Products (
    product_id SERIAL PRIMARY KEY,
    product_name CHAR(30) NOT NULL,
    price DECIMAL(10, 2) NOT NULL,
    product_description TEXT,
    product_weight DOUBLE PRECISION NOT NULL,
    amount_on_storehouse INT NOT NULL,
    receipt TEXT,
    category_id INT NOT NULL,
    FOREIGN KEY (category_id) REFERENCES Categories(category_id)
);

CREATE TABLE Order_Products (
    order_product_id SERIAL PRIMARY KEY,
    amount INT NOT NULL,
    price_when_bought DECIMAL(10, 2) NOT NULL,
    product_id INT NOT NULL,
    order_id INT NOT NULL,
    FOREIGN KEY (product_id) REFERENCES Products(product_id) ON DELETE RESTRICT,
    FOREIGN KEY (order_id) REFERENCES Orders(order_id) ON DELETE CASCADE
);

CREATE TABLE Ingredients (
    ingredient_id SERIAL PRIMARY KEY,
    ingredient_name CHAR(50) NOT NULL,
    amount_on_storehouse INT NOT NULL DEFAULT 0
);

CREATE TABLE Product_Ingredients (
    product_ingredient_id SERIAL PRIMARY KEY,
    ingredient_amount INT NOT NULL,
    product_id INT NOT NULL,
    ingredient_id INT NOT NULL,
    FOREIGN KEY (product_id) REFERENCES Products(product_id) ON DELETE CASCADE,
    FOREIGN KEY (ingredient_id) REFERENCES Ingredients(ingredient_id) ON DELETE SET DEFAULT
);

CREATE TABLE ActionLogs (
    action_id SERIAL PRIMARY KEY,
    action_name CHAR(50) NOT NULL,
    action_date TIMESTAMP NOT NULL,
    action_description TEXT,
    customer_id INT NOT NULL,
    FOREIGN KEY (customer_id) REFERENCES Customers(customer_id)
);

ALTER TABLE Orders
ADD CONSTRAINT check_order_sum_positive CHECK (order_sum > 0);

