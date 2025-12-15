#include "Car.h"
#include <iostream>

Car::Car() : id(0), brand(""), model(""), dailyRate(0.0), available(true) {}

Car::Car(int id, const std::string &brand, const std::string &model, double dailyRate)
    : id(id), brand(brand), model(model), dailyRate(dailyRate), available(true) {}

Car::Car(int id, const std::string &brand, const std::string &model, double dailyRate, bool available)
    : id(id), brand(brand), model(model), dailyRate(dailyRate), available(available) {}

int Car::getId() const {
    return id;
}

std::string Car::getBrand() const {
    return brand;
}

std::string Car::getModel() const {
    return model;
}

double Car::getDailyRate() const {
    return dailyRate;
}

bool Car::isAvailable() const {
    return available;
}

void Car::setAvailable(bool status) {
    available = status;
}

void Car::print() const {
    std::cout << "ID: " << id
              << " | " << brand << " " << model
              << " | Rate: " << dailyRate
              << " | " << (available ? "Available" : "Rented")
              << '\n';
}
