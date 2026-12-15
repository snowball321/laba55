#include "plate.h"
#include <fstream>
#include <iostream>
#include <map>

int main() {
    std::ifstream file("regions.txt");
    Regions regions;
    std::string code;
    while (file >> code) regions.insert(code);
    if (regions.empty()) {
        std::cerr << "Не удалось загрузить regions.txt\n";
        return 1;
    }
    std::map<std::string, std::string> parking;
    std::string action, type, number;
    while (std::cout << "1 Проверка | 2 Въезд | 3 Выезд | 4 На парковке | 0 Выход\n"
           && std::getline(std::cin, action) && action != "0") {
        if (action == "4") {
            std::cout << "Всего: " << parking.size() << '\n';
            for (const auto& [plate, kind] : parking)
                std::cout << kind << " — " << plate << '\n';
            continue;
        }
        if (action != "1" && action != "2" && action != "3") {
            std::cout << "Неизвестная команда\n";
            continue;
        }
        std::cout << "1 Автомобиль | 2 Мотоцикл | 3 Прицеп\n";
        if (!std::getline(std::cin, type)) break;
        auto rule = ruleFor(type);
        if (!rule) {
            std::cout << "Неизвестный тип\n";
            continue;
        }
        std::cout << "Номер (А055АЕ 54 / 1234АВ 54 / АВ1234 54):\n";
        if (!std::getline(std::cin, number)) break;
        auto result = rule->check(number, regions);
        if (result != "OK") std::cout << "Ошибка: " << result << '\n';
        else if (action == "1") std::cout << "OK\n";
        else if (action == "2") {
            std::string kind = type == "1" ? "Автомобиль" : type == "2" ? "Мотоцикл" : "Прицеп";
            std::cout << (parking.emplace(number, kind).second ? "Въезд" : "Уже на парковке") << '\n';
        } else std::cout << (parking.erase(number) ? "Выезд" : "Номер не найден") << '\n';
    }
}
