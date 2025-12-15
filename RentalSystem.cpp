#include "RentalSystem.h"
#include <iostream>
#include <limits>
#include <fstream>
#include <sstream>

RentalSystem::RentalSystem()
    : nextCarId(1),
      nextRentalId(1),
      currentRole(Role::None),
      carsFile("cars.txt"),
      rentalsFile("rentals.txt") 
{
    loadData();
}

RentalSystem::~RentalSystem() {
    saveData();
}

bool RentalSystem::login() {
    std::cout << "==== Login ====\n";
    std::cout << "1. Admin\n";
    std::cout << "2. Customer (no login)\n";
    std::cout << "Choose: ";

    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (choice == 1) {
        std::string password;
        int attempts = 3;
        while (attempts-- > 0) {
            std::cout << "Enter admin password: ";
            std::getline(std::cin, password);
            if (password == "admin123") {  // simple hard-coded password
                std::cout << "Admin login successful.\n";
                currentRole = Role::Admin;
                return true;
            } else {
                std::cout << "Wrong password. Attempts left: " << attempts << '\n';
            }
        }
        std::cout << "Too many failed attempts. Switching to customer mode.\n";
        currentRole = Role::Customer;
        return true;
    } else if (choice == 2) {
        currentRole = Role::Customer;
        std::cout << "Customer mode.\n";
        return true;
    } else {
        std::cout << "Invalid option. Exiting.\n";
        return false;
    }
}

void RentalSystem::showAdminMenu() const {
    std::cout << "\n==== Car Rental System (Admin) ====\n"
              << "1. Add Car\n"
              << "2. List Cars\n"
              << "3. Rent a Car\n"
              << "4. Return a Car\n"
              << "5. List Rentals\n"
              << "0. Exit\n"
              << "Choose: ";
}

void RentalSystem::showCustomerMenu() const {
    std::cout << "\n==== Car Rental System (Customer) ====\n"
              << "1. List Cars\n"
              << "2. Rent a Car\n"
              << "3. Return a Car\n"
              << "0. Exit\n"
              << "Choose: ";
}

void RentalSystem::showMenu() const {
    if (currentRole == Role::Admin) {
        showAdminMenu();
    } else {
        showCustomerMenu();
    }
}

void RentalSystem::run() {
    if (!login()) {
        return;
    }

    int choice;
    do {
        showMenu();
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear buffer

        if (currentRole == Role::Admin) {
            switch (choice) {
                case 1: addCar(); break;
                case 2: listCars(); break;
                case 3: rentCar(); break;
                case 4: returnCar(); break;
                case 5: listRentals(); break;
                case 0: std::cout << "Exiting...\n"; break;
                default: std::cout << "Invalid option.\n";
            }
        } else { // Customer
            switch (choice) {
                case 1: listCars(); break;
                case 2: rentCar(); break;
                case 3: returnCar(); break;
                case 0: std::cout << "Exiting...\n"; break;
                default: std::cout << "Invalid option.\n";
            }
        }

    } while (choice != 0);
}

// ======================= BASIC OPERATIONS =======================

void RentalSystem::addCar() {
    std::string brand, model;
    double dailyRate;

    std::cout << "Enter brand: ";
    std::getline(std::cin, brand);

    std::cout << "Enter model: ";
    std::getline(std::cin, model);

    std::cout << "Enter daily rate: ";
    std::cin >> dailyRate;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    Car newCar(nextCarId++, brand, model, dailyRate);
    cars.push_back(newCar);

    std::cout << "Car added with ID: " << newCar.getId() << '\n';
}

void RentalSystem::listCars() const {
    if (cars.empty()) {
        std::cout << "No cars in the system.\n";
        return;
    }
    std::cout << "\n--- Cars ---\n";
    for (const auto &car : cars) {
        car.print();
    }
}

Car* RentalSystem::findCarById(int id) {
    for (auto &car : cars) {
        if (car.getId() == id) {
            return &car;
        }
    }
    return nullptr;
}

void RentalSystem::rentCar() {
    if (cars.empty()) {
        std::cout << "No cars available in the system.\n";
        return;
    }

    listCars();

    int carId;
    std::cout << "Enter Car ID to rent: ";
    std::cin >> carId;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    Car* car = findCarById(carId);
    if (!car) {
        std::cout << "Car not found.\n";
        return;
    }
    if (!car->isAvailable()) {
        std::cout << "Car is already rented.\n";
        return;
    }

    std::string customerName;
    int days;

    std::cout << "Enter customer name: ";
    std::getline(std::cin, customerName);

    std::cout << "Enter number of days: ";
    std::cin >> days;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    double totalPrice = days * car->getDailyRate();
    Rental rental(nextRentalId++, carId, customerName, days, totalPrice);
    rentals.push_back(rental);

    car->setAvailable(false);

    std::cout << "Car rented successfully.\n";
    rental.print();
}

void RentalSystem::returnCar() {
    if (rentals.empty()) {
        std::cout << "No active rentals.\n";
        return;
    }

    int rentalId;
    std::cout << "Enter Rental ID to return: ";
    std::cin >> rentalId;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    for (auto it = rentals.begin(); it != rentals.end(); ++it) {
        if (it->getRentalId() == rentalId) {
            Car* car = findCarById(it->getCarId());
            if (car) {
                car->setAvailable(true);
            }
            std::cout << "Car returned. Rental details:\n";
            it->print();
            rentals.erase(it);
            return;
        }
    }
    std::cout << "Rental not found.\n";
}

void RentalSystem::listRentals() const {
    if (rentals.empty()) {
        std::cout << "No rentals.\n";
        return;
    }
    std::cout << "\n--- Rentals ---\n";
    for (const auto &r : rentals) {
        r.print();
    }
}

// ======================= FILE PERSISTENCE =======================

void RentalSystem::loadData() {
    // ---- Load cars ----
    std::ifstream carIn(carsFile);
    if (carIn) {
        std::string line;
        int maxId = 0;
        while (std::getline(carIn, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string idStr, brand, model, rateStr, availStr;

            std::getline(ss, idStr, '|');
            std::getline(ss, brand, '|');
            std::getline(ss, model, '|');
            std::getline(ss, rateStr, '|');
            std::getline(ss, availStr, '|');

            int id = std::stoi(idStr);
            double rate = std::stod(rateStr);
            bool available = (availStr == "1");

            cars.emplace_back(id, brand, model, rate, available);
            if (id > maxId) maxId = id;
        }
        nextCarId = maxId + 1;
    }

    // ---- Load rentals ----
    std::ifstream rentalIn(rentalsFile);
    if (rentalIn) {
        std::string line;
        int maxRentalId = 0;
        while (std::getline(rentalIn, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string rentalIdStr, carIdStr, name, daysStr, priceStr;

            std::getline(ss, rentalIdStr, '|');
            std::getline(ss, carIdStr, '|');
            std::getline(ss, name, '|');
            std::getline(ss, daysStr, '|');
            std::getline(ss, priceStr, '|');

            int rentalId = std::stoi(rentalIdStr);
            int carId = std::stoi(carIdStr);
            int days = std::stoi(daysStr);
            double totalPrice = std::stod(priceStr);

            rentals.emplace_back(rentalId, carId, name, days, totalPrice);
            if (rentalId > maxRentalId) maxRentalId = rentalId;

            // Make sure car is marked unavailable if it's rented
            Car* car = findCarById(carId);
            if (car) {
                car->setAvailable(false);
            }
        }
        nextRentalId = maxRentalId + 1;
    }
}

void RentalSystem::saveData() const {
    // ---- Save cars ----
    std::ofstream carOut(carsFile, std::ios::trunc);
    for (const auto &car : cars) {
        carOut << car.getId() << '|'
               << car.getBrand() << '|'
               << car.getModel() << '|'
               << car.getDailyRate() << '|'
               << (car.isAvailable() ? "1" : "0") << '\n';
    }

    // ---- Save rentals (only active rentals) ----
    std::ofstream rentalOut(rentalsFile, std::ios::trunc);
    for (const auto &r : rentals) {
        rentalOut << r.getRentalId() << '|'
                  << r.getCarId() << '|'
                  << r.getCustomerName() << '|'
                  << r.getDays() << '|'
                  << r.getTotalPrice() << '\n';
    }
}
