#include "Address.hpp"

#include <charconv>
#include <stdexcept>
#include <utility>

Address Address::parse(std::string city, std::string street, std::string house,
                       const std::string& floor) {
    if (city.empty() || street.empty() || house.empty())
        throw std::runtime_error("Пустое поле адреса");
    int count = 0;
    const char* end = floor.data() + floor.size();
    auto result = std::from_chars(floor.data(), end, count);
    if (result.ec != std::errc{} || result.ptr != end || count < 1)
        throw std::runtime_error("Некорректная этажность: " + floor);
    return {std::move(city), std::move(street), std::move(house), count};
}
