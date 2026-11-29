#include "Console.hpp"
#include "Reader.hpp"
#include "Statistics.hpp"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>

namespace {
std::unique_ptr<Reader> readerFor(const std::string& path) {
    auto ext = std::filesystem::path(path).extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), [](char c) {
        return c >= 'A' && c <= 'Z' ? static_cast<char>(c + ('a' - 'A')) : c;
    });
    if (ext == ".csv") return std::make_unique<CsvReader>();
    if (ext == ".xml") return std::make_unique<XmlReader>();
    throw std::runtime_error("Поддерживаются файлы .csv и .xml");
}
}

void runConsole(std::istream& input, std::ostream& output) {
    std::string path;
    while (true) {
        output << "Введите путь к CSV/XML или exit для выхода:\n" << std::flush;
        if (!std::getline(input, path) || path == "exit") return;
        try {
            auto reader = readerFor(path);
            Statistics statistics;
            auto start = std::chrono::steady_clock::now();
            reader->read(path, [&](Address address) { statistics.add(std::move(address)); });
            std::chrono::duration<double, std::milli> elapsed =
                std::chrono::steady_clock::now() - start;
            statistics.print(output);
            output << "Время обработки: " << std::fixed << std::setprecision(3)
                   << elapsed.count() << " мс\n";
        } catch (const std::exception& e) {
            output << "Ошибка: " << e.what() << '\n';
        }
    }
}
