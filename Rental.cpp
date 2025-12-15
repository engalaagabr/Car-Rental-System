#include "Rental.h"
#include <iostream>

Rental::Rental()
    : rentalId(0), carId(0), customerName(""), days(0), totalPrice(0.0) {}

Rental::Rental(int rentalId, int carId, const std::string &customerName, int days, double totalPrice)
    : rentalId(rentalId), carId(carId), customerName(customerName), days(days), totalPrice(totalPrice) {}

int Rental::getRentalId() const {
    return rentalId;
}

int Rental::getCarId() const {
    return carId;
}

std::string Rental::getCustomerName() const {
    return customerName;
}

int Rental::getDays() const {
    return days;
}

double Rental::getTotalPrice() const {
    return totalPrice;
}

void Rental::print() const {
    std::cout << "Rental ID: " << rentalId
              << " | Car ID: " << carId
              << " | Customer: " << customerName
              << " | Days: " << days
              << " | Total: " << totalPrice
              << '\n';
}
