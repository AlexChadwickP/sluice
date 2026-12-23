//
// Created by Alex Chadwick on 22/12/2026.
//
#pragma once
#include "parser.hpp"

namespace sluice {
    enum class Comparison { Less, LessOrEqual, Greater, GreaterOrEqual };

    CsvDocument take(const CsvDocument& doc, std::size_t count);
    CsvDocument project(const CsvDocument& doc, const std::vector<std::string>& columns);
    CsvDocument where_equals(const CsvDocument& doc, const std::string& column_name, const std::string& value);
    CsvDocument count(const CsvDocument& doc);
    CsvDocument count_by(const CsvDocument& doc, const std::string& column);
    CsvDocument sum(const CsvDocument& doc, const std::string& column);
    CsvDocument where_number(const CsvDocument& doc, const std::string& column, Comparison comparison, double value);
}