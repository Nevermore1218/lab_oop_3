#include "Statistics.hpp"

#include <algorithm>
#include <ostream>
#include <utility>
#include <vector>

std::size_t Statistics::AddressHash::operator()(const Address& address) const {
    std::hash<std::string> hash;
    std::size_t result = hash(address.city);
    result = result * 31 + hash(address.street);
    result = result * 31 + hash(address.house);
    return result * 31 + std::hash<int>{}(address.floors);
}

void Statistics::add(Address address) {
    auto [entry, inserted] = occurrences_.try_emplace(std::move(address), 0);
    ++entry->second;
    if (inserted) {
        const auto& unique = entry->first;
        auto& counts = buildings_[unique.city];
        if (unique.floors <= static_cast<int>(counts.size()))
            ++counts[unique.floors - 1];
    }
}

void Statistics::print(std::ostream& out) const {
    std::vector<decltype(occurrences_)::const_iterator> duplicates;
    for (auto it = occurrences_.begin(); it != occurrences_.end(); ++it) {
        if (it->second > 1) duplicates.push_back(it);
    }
    std::sort(duplicates.begin(), duplicates.end(), [](auto left, auto right) {
        return left->first.fields() < right->first.fields();
    });
    out << "Дублирующиеся записи (всего вхождений):\n";
    if (duplicates.empty()) out << "Нет\n";
    for (auto entry : duplicates) {
        const auto& a = entry->first;
        out << a.city << ", " << a.street << ", д. " << a.house << ", этажей: "
            << a.floors << " — " << entry->second << '\n';
    }
    out << "Количество зданий по этажности:\nГород\t1 этаж\t2 этажа\t3 этажа\t4 этажа\t5 этажей\n";
    for (const auto& [city, counts] : buildings_) {
        out << city;
        for (auto count : counts) out << '\t' << count;
        out << '\n';
    }
}
