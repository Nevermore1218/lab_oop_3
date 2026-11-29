#include "Reader.hpp"

#include <array>
#include <fstream>
#include <stdexcept>
#include <utility>

namespace {
using Row = std::array<std::string, 4>;

Row splitRow(const std::string& line) {
    Row row;
    std::size_t pos = 0;
    for (std::size_t i = 0; i < row.size(); ++i) {
        auto& field = row[i];
        if (pos < line.size() && line[pos] == '"') {
            ++pos;
            while (true) {
                auto quote = line.find('"', pos);
                if (quote == std::string::npos)
                    throw std::runtime_error("Незакрытая кавычка");
                field.append(line, pos, quote - pos);
                pos = quote + 1;
                if (pos == line.size() || line[pos] != '"') break;
                field += '"';
                ++pos;
            }
        } else {
            auto start = pos;
            pos = line.find_first_of(";\"", start);
            if (pos == std::string::npos) pos = line.size();
            field = line.substr(start, pos - start);
        }
        if (i + 1 < row.size()) {
            if (pos == line.size() || line[pos++] != ';')
                throw std::runtime_error("Ожидался разделитель ;");
        } else if (pos != line.size()) {
            throw std::runtime_error("Лишние данные в строке");
        }
    }
    return row;
}
}

void CsvReader::read(const std::string& path, const Consumer& consume) const {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Не удалось открыть CSV");
    std::string line;
    std::size_t number = 0;
    while (std::getline(file, line)) {
        ++number;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        try {
            if (number == 1) {
                if (line.compare(0, 3, "\xEF\xBB\xBF") == 0) line.erase(0, 3);
                if (splitRow(line) != Row{"city", "street", "house", "floor"})
                    throw std::runtime_error("Ожидаются поля city;street;house;floor");
            } else if (!line.empty()) {
                auto row = splitRow(line);
                consume(Address::parse(std::move(row[0]), std::move(row[1]),
                                       std::move(row[2]), row[3]));
            }
        } catch (const std::runtime_error& e) {
            throw std::runtime_error("CSV, строка " + std::to_string(number) + ": " + e.what());
        }
    }
    if (file.bad() || !number) throw std::runtime_error("Ошибка чтения или пустой CSV");
}
