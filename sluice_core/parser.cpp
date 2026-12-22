//
// Created by Alex Chadwick on 22/12/2026.
//

#include "parser.hpp"

namespace sluice {

    std::vector<Row> get_rows(std::string_view input) {
        std::vector<Row> rows;

        while (!input.empty()) {
            auto end = input.find('\n');

            if (end == std::string_view::npos) {
                rows.push_back(Row{
                    .contents = std::string(input)
                });
                break;
            }

            auto row = input.substr(0, end);
            input.remove_prefix(end + 1);
            if (row.empty()) {
                continue;
            }
            rows.push_back(Row {
                .contents = std::string(row)
            });
        }

        return rows;
    }
} // namespace sluice
