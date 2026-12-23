#pragma once

#include <string>
#include <vector>
#include <optional>

namespace sluice {
    struct Row {
        std::string contents;
    };

    struct SeparatedRow {
        std::vector<std::string> cells;
    };

    struct Header {
        std::string name;
    };

    struct CsvDocument {
        std::vector<Header> headers;
        std::vector<SeparatedRow> rows;
    };

    [[nodiscard]] std::vector<Row> get_rows(std::string_view raw_row);
    [[nodiscard]] SeparatedRow separate_row(std::string_view row);
    [[nodiscard]] CsvDocument parse(std::string_view input);

    [[nodiscard]] std::optional<double> parse_number(const std::string& text);
} // namespace sluice