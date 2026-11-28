create database online_store
go

use online_store

create table [product]
(
product_ID int primary key identity(1,1),
title nvarchar(100) not null,
[description] nvarchar(500) null,
price decimal(10,2) not null,
stock_quantity int not null,
seller nvarchar(100) not null,
)

create table product_images
(
product_image_ID int primary key identity(1,1),
[image] varbinary(max) null,
product_ID int foreign key references product(product_ID) not null
)

create table customer 
(
customer_ID int primary key identity(1,1),
name nvarchar(100) not null,
username nvarchar(100) not null,
passwordHash nvarchar(100) not null,
shipping_address nvarchar(500) not null,
email nvarchar(100) not null,
phoneNumber nvarchar(100) not null
)

alter table customer 
add unique (username)

create table review 
(
review_ID int primary key identity(1,1),
title nvarchar(100) not null,
description nvarchar(max) null,
rating_score int not null,
timestamp datetime2 not null,
product_ID int foreign key references product(product_ID) not null,
customer_ID int foreign key references customer(customer_ID) not null
)

alter table review 
add unique(product_Id,customer_ID)


alter table review
add check (rating_score between 1 and 5)

create table Order_status
(
order_status_ID int primary key identity(1,1),
title nvarchar(100) not null
)

create table [Order]
(
order_ID int primary key identity(1,1),
details nvarchar(500) not null,
order_datetime datetime2 not null,
shippingmethod nvarchar(200) not null,
order_status int foreign key references order_status(order_status_ID) check(order_status in (1,2,3,4,5,6)) not null,
customer_ID int foreign key references customer(customer_ID) not null
)

--i didnt know how to create the computed table total_price , did we say it is a normal table or computed ? 
create table order_line_item
(
order_line_item_ID int primary key identity(1,1),
price_at_time decimal(10,2) not null,
quantity int not null,
product_ID int foreign key references product(product_ID) not null,
order_ID int foreign key references [order](order_ID) not null
)

create table payment 
(
payment_ID int primary key identity(1,1),
amount decimal(10,2) not null,
payment_datetime datetime2 not null,
payment_method nvarchar(100) not null,
order_ID int foreign key references [order](order_ID) not null
)


create table delivery_status 
(
delivery_status_ID int primary key identity(1,1),
title nvarchar(100) not null
)

create table shipping 
(
shipping_ID int primary key identity(1,1),
notes nvarchar(500) null,
carrier_details nvarchar(500) not null,
tracking_number int null,
estimated_delivery_date datetime2 null,
actual_delivery_date datetime2 null,
delivery_status_ID int foreign key references delivery_status(delivery_status_id) not null check (delivery_status_Id in (1,2,3,4,5,6,7)),
order_ID int foreign key references [order](order_ID) not null
)

alter table [order]
add default sysdatetime() for order_datetime

alter table [payment]
add default sysdatetime() for payment_datetime


alter table shipping 
alter column tracking_number nvarchar(100) null


USE online_store;
GO

ALTER TABLE customer
ADD CONSTRAINT UQ_Customer_Email UNIQUE (email);

ALTER TABLE order_line_item
ADD CONSTRAINT UQ_OrderLineItem_Order_Product UNIQUE (order_ID, product_ID);
GO