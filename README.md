# Car Rental System (Console – C++)

A **console-based Car Rental Management System** written in **C++**, using **CSV / text files** for data persistence.
This project focuses on **Object-Oriented Programming (OOP)** and core business logic, and represents the **base version** before adding any GUI.

---

## Project Goal

This project is designed to:

* Practice C++ OOP concepts
* Build a real-world console application
* Manage data using files (CSV / text)
* Serve as a foundation for a future GUI version

---

## Features

* Add and manage cars
* Store data in files
* Handle rentals
* Rent & return cars
* Clean OOP structure
* Simple console interface

---

## Project Structure

```
CarRentalSystem/
│
├── Car.h
├── Car.cpp
│
├── Rental.h
├── Rental.cpp
│
├── RentalSystem.h
├── RentalSystem.cpp
│
├── main.cpp
│
├── cars.txt
├── rentals.txt
│
└── car_rental.exe
```

---

## File Descriptions

### Car.h / Car.cpp

Represents a **Car** object with the following attributes:

* Car ID
* Brand
* Model
* Daily rate
* Availability status

---

### Rental.h / Rental.cpp

Represents a **Rental transaction**:

* Rental ID
* Car ID
* Customer name
* Rental duration (days)
* Total cost

---

### RentalSystem.h / RentalSystem.cpp

Contains the **core system logic**:

* Stores lists of cars and rentals
* Handles renting and returning cars
* Reads from and writes to files
* Manages overall program flow

---

### main.cpp

The **entry point** of the application:

* Displays menu options
* Handles user input
* Calls `RentalSystem` functions

---

### cars.txt

Stores car data in the following format:

```
id brand model rate availability
```

**Example:**

```
1 BMW S6 112 1
2 Toyota Corolla 80 1
```

---

### rentals.txt

Stores rental records in the format:

```
rentalId carId customerName days total
```

---

## How to Compile

Using **g++** (MinGW / Linux / macOS):

```bash
g++ main.cpp Car.cpp Rental.cpp RentalSystem.cpp -o car_rental
```

---

## How to Run

On Linux / macOS:

```bash
./car_rental
```

On Windows:

```bash
car_rental.exe
```


## How to Compile

Using **g++** (MinGW / Linux / macOS):

```bash
g++ main.cpp Car.cpp Rental.cpp RentalSystem.cpp -o car_rental
```
---
THX
