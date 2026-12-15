#include "plate.h"
#include <codecvt>
#include <locale>
#include <stdexcept>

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
    std::u32string serial;
    try {
        std::wstring_convert<std::codecvt_utf8<char32_t>, char32_t> decoder;
        serial = decoder.from_bytes(number.substr(0, split));
        if (decoder.converted() != split) return "Формат";
    } catch (const std::range_error&) {
        return "Формат";
    }

    const std::u32string letters = U"АВЕКМНОРСТУХ";
    const auto pattern = mask();
    if (serial.size() != pattern.size()) return "Формат";
    bool nonzero = false;
    for (size_t i = 0; i < serial.size(); ++i) {
        char32_t c = serial[i];
        if (pattern[i] == 'L') {
            if (letters.find(c) == std::u32string::npos) return "Буква";
        } else {
            if (c < U'0' || c > U'9') return "Цифра";
            if (c != U'0') nonzero = true;
        }
    }
    if (!nonzero) return "Нулевая серия";
    if (!regions.count(number.substr(split + 1))) return "Регион";
    return "OK";
}
