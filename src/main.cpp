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
}

int main() {
    RentalSystem system;
    std::cout << "Система оренди автомобіля. Навчальна симуляція.\n";
    try {
        while (true) {
            std::cout << "\n1. Автомобілі\n2. Пошук моделі (з урахуванням регістру)\n"
                         "3. Сортування за ціною\n";
            std::cout << "4. Обрати авто\n5. Перевірити документи\n6. Список заявок\n";
            std::cout << "0. Вихід\n";
            const int choice = readNumber("> ", 0, 6);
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
