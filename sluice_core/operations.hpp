//
// Created by Alex Chadwick on 22/12/2026.
//
#pragma once
#include "parser.hpp"

namespace sluice {
    enum class Comparison { Less, LessOrEqual, Greater, GreaterOrEqual };

    Table take(const Table& doc, std::size_t count);
    Table project(const Table& doc, const std::vector<std::string>& columns);
    Table where_equals(const Table& doc, const std::string& column_name, const std::string& value);
    Table count(const Table& doc);
    Table count_by(const Table& doc, const std::string& column);
    Table sum(const Table& doc, const std::string& column);
    Table where_number(const Table& doc, const std::string& column, Comparison comparison, double value);
}