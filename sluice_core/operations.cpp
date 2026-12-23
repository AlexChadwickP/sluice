//
// Created by Alex Chadwick on 22/12/2026.
//

#include "operations.hpp"

#include <algorithm>
#include <cstddef>
#include <format>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace sluice {
    namespace {
        std::optional<std::size_t> find_column_idx(const CsvDocument& doc,
                                                   const std::string& name) {
            for (std::size_t i = 0; i < doc.headers.size(); ++i) {
                if (doc.headers[i].name == name) {
                    return i;
                }
            }

            return std::nullopt;
        }

        std::size_t require_column(const CsvDocument& doc, const std::string& name) {
            const auto index = find_column_idx(doc, name);

            if (!index) {
                throw std::invalid_argument("Unknown column: " + name);
            }

            return *index;
        }

        bool compare(double left, Comparison comparison, double right) {
            switch (comparison) {
                case Comparison::Greater: return left > right;
                case Comparison::GreaterOrEqual: return left >= right;
                case Comparison::Less: return left < right;
                case Comparison::LessOrEqual: return left <= right;
            }
            throw std::invalid_argument("Unknown comparison");
        }
    }  // namespace

    CsvDocument take(const CsvDocument& doc, std::size_t count) {
        CsvDocument res_doc;

        res_doc.headers = doc.headers;

        const auto limit = std::min(count, doc.rows.size());

        for (std::size_t i = 0; i < limit; ++i) {
            res_doc.rows.push_back(doc.rows[i]);
        }

        return res_doc;
    }
    CsvDocument project(const CsvDocument& doc, const std::vector<std::string>& columns) {
        std::vector<std::size_t> column_indexes;

        for (const auto& column : columns) {
            auto idx = require_column(doc, column);

            column_indexes.push_back(idx);
        }

        CsvDocument result;

        for (const auto idx : column_indexes) {
            result.headers.push_back(doc.headers[idx]);
        }

        for (const auto& row : doc.rows) {
            SeparatedRow new_row;
            for (const auto idx : column_indexes) {
                new_row.cells.push_back(row.cells[idx]);
            }
            result.rows.push_back(new_row);
        }

        return result;
    }
    CsvDocument where_equals(const CsvDocument& doc, const std::string& column_name,
                             const std::string& value) {
        const auto column_index = require_column(doc, column_name);

        CsvDocument result;
        result.headers = doc.headers;

        for (const auto& row : doc.rows) {
            if (row.cells[column_index] == value) {
                result.rows.push_back(row);
            }
        }

        return result;
    }
    CsvDocument count(const CsvDocument& doc) {
        CsvDocument result;

        result.headers.push_back(Header{.name = "Count"});

        result.rows.push_back(SeparatedRow{.cells = {std::to_string(doc.rows.size())}});

        return result;
    }
    CsvDocument count_by(const CsvDocument& doc, const std::string& column) {
        std::map<std::string, std::size_t> counts;
        const auto column_index = require_column(doc, column);

        for (const auto& [cells] : doc.rows) {
            counts[cells[column_index]]++;
        }

        CsvDocument result;
        result.headers.push_back(Header{.name = column});
        result.headers.push_back(Header{.name = "Count"});

        for (const auto& [value, count] : counts) {
            SeparatedRow new_row;
            new_row.cells.push_back(value);
            new_row.cells.push_back(std::to_string(count));

            result.rows.push_back(new_row);
        }

        return result;
    }
    CsvDocument sum(const CsvDocument& doc, const std::string& column) {
        auto column_index = require_column(doc, column);
        CsvDocument result;
        result.headers.push_back(Header{.name = "Sum"});
        double sum = 0;

        for (const auto& row : doc.rows) {
            const auto& row_val = row.cells[column_index];
            if (row_val.empty()) {
                continue;
            }

            auto val = sluice::parse_number(row_val);
            if (!val) {
                throw std::runtime_error("Not a number: " + row_val);
            }

            sum += *val;
        }

        auto row = SeparatedRow{};
        row.cells.push_back(std::format("{:.2f}", sum));
        result.rows.push_back(row);

        return result;
    }
    CsvDocument where_number(const CsvDocument& doc, const std::string& column,
                             Comparison comparison, double value) {
        CsvDocument result;
        result.headers = doc.headers;

        const auto column_index = require_column(doc, column);

        for (const auto& row : doc.rows) {
            if (row.cells[column_index].empty()) {
                continue;
            }

            auto val = sluice::parse_number(row.cells[column_index]);
            if (!val) {
                throw std::runtime_error("Not a number: " + row.cells[column_index]);
            }

            if (compare(*val, comparison, value)) {
                result.rows.push_back(row);
            }
        }

        return result;
    }
}  // namespace sluice
