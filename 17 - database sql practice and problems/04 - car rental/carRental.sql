create database car_rental
go

use car_rental


create table vehicle_category
(
vehicleCategoryID int primary key identity(1,1),
title nvarchar(100) not null
)


create table FuelType
(
fuelTypeID int primary key identity(1,1),
fuelTitle nvarchar(100) not null
)

create table vehicle 
(
vehicleID int primary key identity(1,1),
make nvarchar(100) not null,
[year] nvarchar(100) null,
[model] varchar(100) not null,
rentalRate decimal(10,2) not null default(60), --made the default price for any registered new car is 60 dollar per day 
plateNumber nvarchar(100) null, -- might have a new car that i didnt register for license yet
mileage decimal(10,2) not null,
is_avaliable bit not null,
vehicleCategoryID int foreign key references vehicle_Category(vehiclecategoryID) not null,
fueltypeID int foreign key references fueltype(fueltypeID) not null
)

create table customer 
(
customerID int primary key identity(1,1),
phoneNumber nvarchar(100) not null,
licenseNumber nvarchar(100) not null,
name nvarchar(100) not null
)

create table rental 
(
rentalID int primary key identity(1,1),
rent_start_date date not null,
rent_end_date date not null,
actual_returned_date date  null,
initial_check_notes nvarchar(max) null,
returned_check_notes nvarchar(max) null,
pickup_location nvarchar(max) not null,
dropoff_location nvarchar(max) not null,
initial_total_amount decimal(10,2) not null,
additional_charges decimal(10,2) null,
locked_daily_rental_rate decimal(10,2) not null,
final_amount decimal(10,2) null,
initial_mileage decimal(10,2) not null,
returned_mileage decimal(10,2) null,
customerID int foreign key references customer(customerID) not null,
vehicleID int foreign key references vehicle(vehicleId) not null
)


create table payment 
(
paymentID int primary key identity(1,1),
amount decimal(10,2) not null,
type tinyint not null,  --0 for payment 1 for refund 
paymentdate datetime2 not null,
paymentmethod nvarchar(100) not null,
rentalID int foreign key references rental(rentalID) not null
)

alter table customer 
add unique (licensenumber)

CREATE UNIQUE INDEX UQ_Vehicle_PlateNumber 
ON vehicle(plateNumber) 
WHERE plateNumber IS NOT NULL;


alter table vehicle
alter column year int not null

alter table vehicle 
alter column model nvarchar(100) not null


exec sp_rename 'vehicle.is_avaliable' ,'is_available' ,'column';

alter table vehicle 
add default 1 for is_available

alter table payment 
add default sysdatetime() for paymentdate


alter table payment 
add check (type in (1,0))

alter table rental 
add check (rent_end_date >= rent_start_date)

alter table rental
add check (returned_mileage is null  OR  returned_mileage >= initial_mileage)

