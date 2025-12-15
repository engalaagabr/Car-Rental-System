#ifndef RENTAL_SYSTEM_H
#define RENTAL_SYSTEM_H

#include <vector>
#include <string>
#include "Car.h"
#include "Rental.h"

class RentalSystem {
private:
    enum class Role {
        None,
        Admin,
        Customer
    };

    std::vector<Car> cars;
    std::vector<Rental> rentals;
    int nextCarId;
    int nextRentalId;
    Role currentRole;

    // Files for persistence
    const std::string carsFile;
    const std::string rentalsFile;

    // Internal helpers
    void showMenu() const;
    void showAdminMenu() const;
    void showCustomerMenu() const;

    void addCar();
    void listCars() const;
    Car* findCarById(int id);

    void rentCar();
    void returnCar();
    void listRentals() const;

    bool login();
    void loadData();
    void saveData() const;

public:
    RentalSystem();
    ~RentalSystem();  // to save data when program ends

    void run();
};

#endif // RENTAL_SYSTEM_H
