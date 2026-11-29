#pragma once

#include "Address.hpp"
#include <array>
#include <iosfwd>
#include <map>
#include <unordered_map>

class Statistics {
public:
    void add(Address address);
    void print(std::ostream& out) const;

private:
    struct AddressHash {
        std::size_t operator()(const Address& address) const;
    };
    std::unordered_map<Address, std::size_t, AddressHash> occurrences_;
    std::map<std::string, std::array<std::size_t, 5>> buildings_;
};
