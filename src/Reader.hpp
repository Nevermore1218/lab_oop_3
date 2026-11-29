#pragma once

#include "Address.hpp"
#include <functional>
#include <string>

class Reader {
public:
    using Consumer = std::function<void(Address)>;
    virtual ~Reader() = default;
    virtual void read(const std::string& path, const Consumer& consume) const = 0;
};

class CsvReader final : public Reader {
public:
    void read(const std::string& path, const Consumer& consume) const override;
};

class XmlReader final : public Reader {
public:
    void read(const std::string& path, const Consumer& consume) const override;
};
