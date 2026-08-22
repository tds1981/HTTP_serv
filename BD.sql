CREATE DATABASE  html_serv
  WITH OWNER = postgres
       ENCODING = 'UTF8'
       LC_COLLATE = 'ru_RU.UTF-8'
       LC_CTYPE = 'ru_RU.UTF-8';


CREATE TABLE Log (
  id1 SERIAL PRIMARY KEY,
  time TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  IP VARCHAR(20) NOT NULL,
  port  INTEGER, 
  Sock  INTEGER,
  nameFile VARCHAR(300),   
  request TEXT,
  received INTEGER,
  sended INTEGER  
);
