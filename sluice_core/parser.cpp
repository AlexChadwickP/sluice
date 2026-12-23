//
// Created by Alex Chadwick on 22/12/2026.
//

#include "parser.hpp"

#include <ranges>

namespace sluice {
    namespace {
        void save_row(std::vector<Row>& rows, std::string& row) {
            if (!row.empty() && row.back() == '\r') {
                row.pop_back();
            }
            if (!row.empty()) {
                rows.push_back(Row{ .contents = row });
            }
            row.clear();
        }
    } // namespace

    std::vector<Row> get_rows(std::string_view input) {
        std::vector<Row> rows;
        std::string row;
        bool is_quoted = false;

        for (const char c : input) {
            if (c == '"') {
                is_quoted = !is_quoted;
            }

            if (c == '\n' && !is_quoted) {
                save_row(rows, row);
            } else {
                row.push_back(c);
            }
        }

        save_row(rows, row);

        return rows;
    }

    SeparatedRow separate_row(std::string_view raw_row) {
        std::vector<std::string> cells;
        auto row = SeparatedRow{
            .cells = cells
        };

        std::string cell;
        auto is_quoted = false;

        for (std::size_t i = 0; i < raw_row.size(); ++i) {
            const char c = raw_row[i];
            const bool next_is_quote = i + 1 < raw_row.size() && raw_row[i + 1] == '"';

            if (c == ',' && !is_quoted) {
                row.cells.push_back(cell);
                cell.clear();
            }
            else if (c == '"' && !is_quoted) {
                is_quoted = true;
            }
            else if (c == '"' && is_quoted && next_is_quote) {
                cell.push_back(c);
                ++i;
            }
            else if (c == '"' && is_quoted) {
                is_quoted = false;
            }
            else
                cell.push_back(c);
        }

        if (!raw_row.empty()) row.cells.emplace_back(cell);

        return row;
    }
    CsvDocument parse(std::string_view input) {
        CsvDocument doc;

        const auto rows = get_rows(input);
        if (rows.empty()) {
            return doc;
        }

        const auto header_row = separate_row(rows.front().contents);
        for (const auto& cell : header_row.cells) {
            doc.headers.push_back(Header{ .name = cell });
        }

        for (const auto& [contents] : rows | std::ranges::views::drop(1)) {
            const auto new_row = separate_row(contents);

            if (new_row.cells.size() != header_row.cells.size()) {
                throw std::runtime_error("Encountered row with unexpected number of cells (expected " + std::to_string(header_row.cells.size()) + " cells)");
            }
            doc.rows.push_back(new_row);
        }

        return doc;
    }
    std::optional<double> parse_number(const std::string& text) {
        try {
            std::size_t used = 0;
            const double number = std::stod(text, &used);

            if (used < text.size()) {
                return std::nullopt;
            }

            return number;
        } catch (const std::invalid_argument&) {
            return std::nullopt;
        } catch (const std::out_of_range&) {
            return std::nullopt;
        }
    }
} // namespace sluice
