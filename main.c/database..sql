
CREATE DATABASE IF NOT EXISTS news_app_db;

USE news_app_db;

-- Category table
CREATE TABLE categories (
    category_id INT AUTO_INCREMENT PRIMARY KEY,
    category_name VARCHAR(100) NOT NULL UNIQUE
);

-- Interest table
CREATE TABLE interests (
    interest_id INT AUTO_INCREMENT PRIMARY KEY,
    interest_name VARCHAR(100) NOT NULL UNIQUE
);

-- Main news table
CREATE TABLE news (
    news_id INT AUTO_INCREMENT PRIMARY KEY,
    headline VARCHAR(500) NOT NULL,
    interest_id INT NOT NULL,
    category_id INT NOT NULL,
    news_details TEXT NOT NULL,
    reported_by VARCHAR(150),
    reported_date DATE NOT NULL,
    published_date DATE NOT NULL,

    FOREIGN KEY (interest_id)
        REFERENCES interests(interest_id),

    FOREIGN KEY (category_id)
        REFERENCES categories(category_id)
);

-- Insert default categories
INSERT INTO categories (category_name) VALUES
('Politics'),
('Sports'),
('Technology'),
('Education'),
('Business'),
('Entertainment'),
('Health'),
('Science');

-- Insert sample interests
INSERT INTO interests (interest_name) VALUES
('Cricket'),
('Football'),
('Artificial Intelligence'),
('Examinations'),
('Government'),
('Stock Market'),
('Movies'),
('Medical Research');

-- Verify database
SHOW TABLES;

SELECT * FROM categories;
SELECT * FROM interests;
SELECT * FROM news;
