#include "plate.h"
#include <algorithm>
#include <string_view>

const PlateRule* ruleFor(const std::string& type) {
    static const Car car;
    static const Motorcycle bike;
    static const Trailer trailer;
    if (type == "1") return &car;
    if (type == "2") return &bike;
    if (type == "3") return &trailer;
    return nullptr;
}

std::string PlateRule::check(const std::string& number, const Regions& regions) const {
    auto split = number.find(' ');
    if (split == std::string::npos) return "Формат";
    std::string_view serial(number.data(), split);
    const auto pattern = mask();
    // В UTF-8 каждый символ имеет один начальный байт.
    size_t length = std::count_if(serial.begin(), serial.end(), [](unsigned char c) {
        return (c & 0xC0) != 0x80;
    });
    if (length != pattern.size()) return "Формат";

    static const std::set<std::string_view> letters = {
        "А", "В", "Е", "К", "М", "Н", "О", "Р", "С", "Т", "У", "Х"
    };
    bool nonzero = false;
    for (char token : pattern) {
        if (serial.empty()) return "Формат";
        if (token == 'L') {
            // Каждая разрешённая кириллическая буква занимает два байта.
            if (serial.size() < 2 || !letters.count(serial.substr(0, 2)))
                return "Буква";
            serial.remove_prefix(2);
        } else {
            char c = serial.front();
            if (c < '0' || c > '9') return "Цифра";
            if (c != '0') nonzero = true;
            serial.remove_prefix(1);
        }
    }
    if (!serial.empty()) return "Формат";
    if (!nonzero) return "Нулевая серия";
    if (!regions.count(number.substr(split + 1))) return "Регион";
    return "OK";
}
