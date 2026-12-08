#include "rental.hpp"

#include <stdexcept>

namespace rental {
namespace {
bool blank(const std::string& text) {
    return text.find_first_not_of(" \t\r\n") == std::string::npos;
}
}

std::string carStateName(CarState state) {
    switch (state) {
    case CarState::Available: return "Вільний";
    case CarState::Reserved: return "Зарезервований";
    case CarState::Rented: return "В оренді";
    }
    return "Невідомий";
}

Car::Car(int id, const std::string& model, Money dailyRate, int odometer)
    : id_(id), model_(model), dailyRate_(dailyRate), odometer_(odometer) {
    if (id <= 0 || blank(model_) || dailyRate <= 0 || odometer < 0)
        throw std::invalid_argument("Некоректні дані автомобіля.");
}

RentalSystem::RentalSystem()
    : cars_{{1, "Toyota Corolla", 1200, 45000},
            {2, "Skoda Octavia", 1400, 60000},
            {3, "Renault Logan", 900, 72000}} {}

const Car& RentalSystem::car(int id) const {
    for (const Car& car : cars_) {
        if (car.id() == id) return car;
    }
    throw std::invalid_argument("Автомобіль не знайдено.");
}

std::vector<Car> RentalSystem::search(const std::string& query) const {
    std::vector<Car> result;
    for (const Car& car : cars_) {
        if (car.model().find(query) != std::string::npos) {
            result.push_back(car);
        }
    }
    return result;
}

std::vector<Car> RentalSystem::sortedByPrice() const {
    std::vector<Car> result = cars_;
    for (std::size_t i = 0; i < result.size(); ++i) {
        for (std::size_t j = i + 1; j < result.size(); ++j) {
            if (result[j].dailyRate() < result[i].dailyRate() ||
                (result[j].dailyRate() == result[i].dailyRate() && result[j].id() < result[i].id())) {
                Car temp = result[i];
                result[i] = result[j];
                result[j] = temp;
            }
        }
    }
    return result;
}

std::string rentalStateName(RentalState state) {
    switch (state) {
    case RentalState::Selected: return "Обрано авто";
    case RentalState::DocumentsChecked: return "Документи перевірено";
    case RentalState::ContractSigned: return "Договір оформлено";
    case RentalState::Issued: return "Авто видано";
    }
    return "Невідомий";
}

Rental::Rental(int id, int carId, const Customer& customer)
    : id_(id), carId_(carId), customer_(customer) {}

Car& RentalSystem::mutableCar(int id) {
    for (Car& car : cars_) {
        if (car.id() == id) return car;
    }
    throw std::invalid_argument("Автомобіль не знайдено.");
}

const Rental& RentalSystem::rental(int id) const {
    for (const Rental& rental : rentals_) {
        if (rental.id() == id) return rental;
    }
    throw std::invalid_argument("Оренду не знайдено.");
}

Rental& RentalSystem::mutableRental(int id) {
    for (Rental& rental : rentals_) {
        if (rental.id() == id) return rental;
    }
    throw std::invalid_argument("Оренду не знайдено.");
}

int RentalSystem::selectCar(int carId, const std::string& customerName) {
    Car& c = mutableCar(carId);
    if (c.state_ != CarState::Available) {
        throw std::invalid_argument("Автомобіль недоступний.");
    }
    if (blank(customerName)) {
        throw std::invalid_argument("Вкажіть ім'я клієнта.");
    }
    rentals_.push_back(Rental(nextRentalId_, carId, {customerName, "", ""}));
    c.state_ = CarState::Reserved;
    return nextRentalId_++;
}

void RentalSystem::checkDocuments(int id, const std::string& identityDocument,
                                 const std::string& drivingLicense, bool approved) {
    Rental& r = mutableRental(id);
    if (r.state_ != RentalState::Selected) {
        throw std::invalid_argument("Перевірка документів зараз недоступна.");
    }
    if (blank(identityDocument) || blank(drivingLicense)) {
        throw std::invalid_argument("Потрібні документ особи та водійське посвідчення.");
    }
    if (!approved) {
        throw std::invalid_argument("Документи не підтверджено. Виправте дані та повторіть перевірку.");
    }
    r.customer_.identityDocument = identityDocument;
    r.customer_.drivingLicense = drivingLicense;
    r.state_ = RentalState::DocumentsChecked;
}

void RentalSystem::signContract(int id, int days) {
    Rental& r = mutableRental(id);
    if (r.state_ != RentalState::DocumentsChecked) {
        throw std::invalid_argument("Договір можна оформити лише після перевірки документів і тільки один раз.");
    }
    if (days < 1 || days > 365) {
        throw std::invalid_argument("Термін оренди: від 1 до 365 днів.");
    }
    r.days_ = days;
    r.dailyRate_ = car(r.carId_).dailyRate();
    r.state_ = RentalState::ContractSigned;
}

void RentalSystem::issueCar(int id) {
    Rental& r = mutableRental(id);
    if (r.state_ != RentalState::ContractSigned) {
        throw std::invalid_argument("Авто можна видати лише після оформлення договору і тільки один раз.");
    }
    Car& car = mutableCar(r.carId_);
    if (car.state_ != CarState::Reserved) {
        throw std::invalid_argument("Автомобіль має бути зарезервований за цією заявкою.");
    }
    r.startOdometer_ = car.odometer_;
    car.state_ = CarState::Rented;
    r.state_ = RentalState::Issued;
}
}
