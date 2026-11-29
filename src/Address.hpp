#pragma once

#include <string>
#include <tuple>

struct Address {
    std::string city;
    std::string street;
    std::string house;
    int floors;

    auto fields() const { return std::tie(city, street, house, floors); }
    bool operator==(const Address& other) const { return fields() == other.fields(); }

    static Address parse(std::string city, std::string street, std::string house,
                         const std::string& floor);
};
