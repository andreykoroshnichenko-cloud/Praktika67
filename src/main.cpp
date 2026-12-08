#include "rental.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace rental;
namespace {
struct EndOfInput {};
std::string readText(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) throw EndOfInput{};
    return line;
}
Money readNumber(const std::string& prompt, Money min, Money max) {
    while (true) {
        std::istringstream input(readText(prompt));
        Money value;
        if (input >> value) {
            input >> std::ws;
            if (input.eof() && value >= min && value <= max) return value;
        }
        std::cout << "Введіть ціле число від " << min << " до " << max << ".\n";
    }
}
void showCars(const std::vector<Car>& cars) {
    for (const Car& c : cars)
        std::cout << c.id() << ": " << c.model() << " | " << c.dailyRate()
                  << " грн/доба | " << c.odometer() << " км | " << carStateName(c.state()) << '\n';
    if (cars.empty()) std::cout << "Нічого не знайдено.\n";
}
int readId() { return static_cast<int>(readNumber("ID заявки: ", 1, 1000000000)); }
void showRentals(const RentalSystem& system) {
    for (const Rental& r : system.rentals())
        std::cout << "Заявка #" << r.id() << " | авто #" << r.carId() << " | "
                  << r.customer().name << " | " << rentalStateName(r.state()) << '\n';
    if (system.rentals().empty()) std::cout << "Заявок поки немає.\n";
}
void showContract(const RentalSystem& system, int id) {
    const Rental& r = system.rental(id);
    if (r.state() != RentalState::ContractSigned && r.state() != RentalState::Issued) {
        throw std::invalid_argument("Договір ще не оформлено.");
    }
    const Car& car = system.car(r.carId());
    std::cout << "\nДоговір #" << r.id()
              << "\nКлієнт: " << r.customer().name
              << "\nАвтомобіль: " << car.model() << " (ID " << car.id() << ")"
              << "\nТермін: " << r.days() << " днів"
              << "\nТариф: " << r.dailyRate() << " грн/доба"
              << "\nВартість оренди за договором: " << r.contractCost() << " грн\n";
}
}

int main() {
    RentalSystem system;
    std::cout << "Система оренди автомобіля. Навчальна симуляція.\n";
    try {
        while (true) {
            std::cout << "\n1. Автомобілі\n2. Пошук моделі (з урахуванням регістру)\n"
                         "3. Сортування за ціною\n";
            std::cout << "4. Обрати авто\n5. Перевірити документи\n6. Список заявок\n";
            std::cout << "7. Оформити договір\n8. Переглянути договір\n9. Видати автомобіль\n0. Вихід\n";
            const int choice = readNumber("> ", 0, 9);
            if (choice == 0) break;
            try {
                switch (choice) {
                case 1: showCars(system.cars()); break;
                case 2: showCars(system.search(readText("Частина назви: "))); break;
                case 3: showCars(system.sortedByPrice()); break;
                case 4: {
                    const int carId = static_cast<int>(readNumber("ID авто: ", 1, 1000000000));
                    const std::string name = readText("Ім'я клієнта: ");
                    const int id = system.selectCar(carId, name);
                    std::cout << "Створено заявку #" << id << '\n';
                    break;
                }
                case 5: {
                    const int id = readId();
                    const std::string identity = readText("Навчальний номер документа особи: ");
                    const std::string license = readText("Навчальний номер посвідчення водія: ");
                    const bool approved = readNumber("Оператор підтверджує чинність? 1/0: ", 0, 1) == 1;
                    system.checkDocuments(id, identity, license, approved);
                    std::cout << "Документи підтверджено.\n";
                    break;
                }
                case 6: showRentals(system); break;
                case 7: {
                    const int id = readId();
                    const Rental& r = system.rental(id);
                    if (r.state() != RentalState::DocumentsChecked) {
                        throw std::invalid_argument("Договір можна оформити лише після перевірки документів і тільки один раз.");
                    }
                    const Car& car = system.car(r.carId());
                    const int days = static_cast<int>(readNumber("Кількість днів (1–365): ", 1, 365));
                    std::cout << "Клієнт: " << r.customer().name
                              << "\nАвтомобіль: " << car.model()
                              << "\nТариф: " << car.dailyRate() << " грн/доба"
                              << "\nВартість оренди: " << car.dailyRate() * days << " грн\n";
                    if (readNumber("Підтвердити оформлення договору? 1/0: ", 0, 1) == 1) {
                        system.signContract(id, days);
                        showContract(system, id);
                    } else {
                        std::cout << "Оформлення договору не підтверджено.\n";
                    }
                    break;
                }
                case 8: showContract(system, readId()); break;
                case 9: {
                    const int id = readId();
                    const Rental& r = system.rental(id);
                    if (r.state() != RentalState::ContractSigned) {
                        throw std::invalid_argument("Авто можна видати лише після оформлення договору і тільки один раз.");
                    }
                    const Car& car = system.car(r.carId());
                    std::cout << "Клієнт: " << r.customer().name
                              << "\nАвтомобіль: " << car.model()
                              << "\nОдометр при видачі: " << car.odometer() << " км\n";
                    if (readNumber("Підтвердити видачу автомобіля? 1/0: ", 0, 1) == 1) {
                        system.issueCar(id);
                        std::cout << "Автомобіль видано клієнту. Початковий одометр: "
                                  << r.startOdometer() << " км\n";
                    } else {
                        std::cout << "Видачу автомобіля не підтверджено.\n";
                    }
                    break;
                }
                default: std::cout << "Невідомий пункт меню.\n";
                }
            } catch (const std::exception& e) {
                std::cout << "Помилка: " << e.what() << '\n';
            }
        }
    } catch (const EndOfInput&) {
        std::cout << "\nВведення завершено.\n";
    }
}
