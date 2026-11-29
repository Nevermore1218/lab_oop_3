#include "Reader.hpp"

#include <libxml/xmlreader.h>
#include <memory>
#include <stdexcept>

namespace {
std::string attribute(xmlTextReaderPtr reader, const char* name) {
    std::unique_ptr<xmlChar, xmlFreeFunc> value(
        xmlTextReaderGetAttribute(reader, BAD_CAST name), xmlFree);
    if (!value) throw std::runtime_error(std::string("Отсутствует XML-атрибут ") + name);
    return reinterpret_cast<const char*>(value.get());
}
}

void XmlReader::read(const std::string& path, const Consumer& consume) const {
    std::unique_ptr<xmlTextReader, decltype(&xmlFreeTextReader)> reader(
        xmlReaderForFile(path.c_str(), nullptr, XML_PARSE_NONET), xmlFreeTextReader);
    if (!reader) throw std::runtime_error("Не удалось открыть XML");
    auto cursor = reader.get();
    int status;
    while ((status = xmlTextReaderRead(cursor)) == 1) {
        if (xmlTextReaderNodeType(cursor) != XML_READER_TYPE_ELEMENT) continue;
        auto name = xmlTextReaderConstName(cursor);
        int depth = xmlTextReaderDepth(cursor);
        if (depth == 0 && xmlStrEqual(name, BAD_CAST "root")) continue;
        if (depth != 1 || !xmlStrEqual(name, BAD_CAST "item"))
            throw std::runtime_error("Ожидается структура XML <root><item .../></root>");
        consume(Address::parse(attribute(cursor, "city"), attribute(cursor, "street"),
                               attribute(cursor, "house"), attribute(cursor, "floor")));
    }
    if (status < 0) throw std::runtime_error("Ошибка разбора XML");
}
