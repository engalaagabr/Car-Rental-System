#ifndef RENTAL_H
#define RENTAL_H

#include <string>

class Rental {
private:
    int rentalId;
    int carId;
    std::string customerName;
    int days;
    double totalPrice;

public:
    Rental();
    Rental(int rentalId, int carId, const std::string &customerName, int days, double totalPrice);

    int getRentalId() const;
    int getCarId() const;
    std::string getCustomerName() const;
    int getDays() const;
    double getTotalPrice() const;

    void print() const;
};

#endif // RENTAL_H
