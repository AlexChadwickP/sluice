#pragma once

#include <string>
#include <vector>

namespace sluice {
    struct Row {
        std::string contents;
    };

    [[nodiscard]] std::vector<Row> get_rows(std::string_view input);
} // namespace sluice