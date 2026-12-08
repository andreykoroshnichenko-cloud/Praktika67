#pragma once

#include <string>
#include <vector>

namespace rental {
using Money = long long;
enum class CarState { Available, Reserved, Rented };
std::string carStateName(CarState state);

class Car {
public:
    Car(int id, const std::string& model, Money dailyRate, int odometer);
    int id() const { return id_; }
    const std::string& model() const { return model_; }
    Money dailyRate() const { return dailyRate_; }
    int odometer() const { return odometer_; }
    CarState state() const { return state_; }
private:
    int id_;
    std::string model_;
    Money dailyRate_;
    int odometer_;
    CarState state_ = CarState::Available;
    friend class RentalSystem;
};

enum class RentalState { Selected, DocumentsChecked, ContractSigned, Issued };
std::string rentalStateName(RentalState state);

struct Customer {
    std::string name;
    std::string identityDocument;
    std::string drivingLicense;
};

class Rental {
public:
    int id() const { return id_; }
    int carId() const { return carId_; }
    const Customer& customer() const { return customer_; }
    RentalState state() const { return state_; }
    int days() const { return days_; }
    int startOdometer() const { return startOdometer_; }
    Money dailyRate() const { return dailyRate_; }
    Money contractCost() const { return dailyRate_ * days_; }
private:
    Rental(int id, int carId, const Customer& customer);
    int id_;
    int carId_;
    Customer customer_;
    RentalState state_ = RentalState::Selected;
    int days_ = 0;
    int startOdometer_ = 0;
    Money dailyRate_ = 0;
    friend class RentalSystem;
};

class RentalSystem {
public:
    RentalSystem();
    const std::vector<Car>& cars() const { return cars_; }
    const Car& car(int id) const;
    std::vector<Car> search(const std::string& query) const;
    std::vector<Car> sortedByPrice() const;
    const std::vector<Rental>& rentals() const { return rentals_; }
    const Rental& rental(int id) const;
    int selectCar(int carId, const std::string& customerName);
    void checkDocuments(int id, const std::string& identityDocument,
                        const std::string& drivingLicense, bool approved);
    void signContract(int id, int days);
    void issueCar(int id);
private:
    std::vector<Car> cars_;
    std::vector<Rental> rentals_;
    int nextRentalId_ = 1;
    Car& mutableCar(int id);
    Rental& mutableRental(int id);
};
}
