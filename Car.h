#ifndef CAR_H
#define CAR_H

#include <string>

class Car {
private:
    int id;
    std::string brand;
    std::string model;
    double dailyRate;
    bool available;

public:
    Car();
    Car(int id, const std::string &brand, const std::string &model, double dailyRate);
    // New: constructor that also sets availability (used when loading from file)
    Car(int id, const std::string &brand, const std::string &model, double dailyRate, bool available);

    int getId() const;
    std::string getBrand() const;
    std::string getModel() const;
    double getDailyRate() const;
    bool isAvailable() const;

    void setAvailable(bool status);

    void print() const;
};

#endif // CAR_H
