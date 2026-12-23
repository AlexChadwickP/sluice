//
// Created by Alex Chadwick on 22/12/2026.
//

#include "operations.hpp"
namespace sluice {
    namespace {
        std::optional<std::size_t> find_column_idx(const CsvDocument& doc, std::string_view name) {
            for (std::size_t i = 0; i < doc.headers.size(); ++i) {
                if (doc.headers[i].name == name) {
                    return i;
                }
            }

            return std::nullopt;
        }
    }

    CsvDocument take(const CsvDocument &doc, std::size_t count) {
        CsvDocument res_doc;

        res_doc.headers = doc.headers;

        const auto limit = std::min(count, doc.rows.size());

        for (std::size_t i = 0; i < limit; ++i) {
            res_doc.rows.push_back(doc.rows[i]);
        }

        return res_doc;
    }

    CsvDocument project(const CsvDocument &doc, std::vector<std::string> columns) {
        std::vector<std::size_t> column_indexes;

        for (const auto& column : columns) {
            auto idx = find_column_idx(doc, column);
            if (idx.has_value()) {
                column_indexes.push_back(idx.value());
            }

            if (!idx) {
                throw std::invalid_argument("Unknown column: " + column);
            }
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
    CsvDocument where_equals(const CsvDocument &doc, std::string column_name, std::string value) {
        std::size_t column_index = -1;

        for (std::size_t idx = 0; idx < doc.headers.size(); ++idx) {
            if (doc.headers[idx].name == column_name) {
                column_index = idx;
                break;
            }
        }
        CsvDocument result;

        result.headers = doc.headers;

        if (column_index == static_cast<std::size_t>(-1)) {
            throw std::invalid_argument("Unknown column: " + column_name);
        }

        for (const auto& row : doc.rows) {
            if (row.cells[column_index] == value) {
                result.rows.push_back(row);
            }
        }

        return result;
    }
} // namespace sluice
