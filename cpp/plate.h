#pragma once
#include <set>
#include <string>

using Regions = std::set<std::string>;

class PlateRule {
public:
    virtual ~PlateRule() = default;
    virtual std::string mask() const = 0;
    std::string check(const std::string& number, const Regions& regions) const;
};

class Car final : public PlateRule {
public:
    std::string mask() const override { return "LDDDLL"; }
};

class Motorcycle final : public PlateRule {
public:
    std::string mask() const override { return "DDDDLL"; }
};

class Trailer final : public PlateRule {
public:
    std::string mask() const override { return "LLDDDD"; }
};

const PlateRule* ruleFor(const std::string& type);
