//
// Created by Alex Chadwick on 23/12/2026.
//

#include "tokenizer.hpp"

#include <string_view>
#include <stdexcept>

namespace sluice {
    namespace {
        bool is_word_char(char c) {
            return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
        }

        bool is_number_char(const char& c) {
            return std::isdigit(c) || c == '.';
        }

        bool is_operator_char(const char& c) {
            return c == '<' || c == '>' || c == '=';
        }
    }

    std::vector<Token> tokenize(const std::string_view& query) {
        std::vector<Token> result;
        std::size_t i = 0;

        while (i < query.size()) {
            const auto c = static_cast<unsigned char>(query[i]);
            const bool next_is_digit = i + 1 < query.size() && std::isdigit(query[i+1]);

            if (std::isspace(c)) {
                ++i;
            }
            else if (std::isalpha(c) || c == '_') {
                const std::size_t start = i;
                while (i < query.size() && is_word_char(query[i])) {
                    ++i;
                }
                result.push_back({
                    .kind = TokenKind::Word,
                    .text = std::string(query.substr(start, i - start))
                });
            }
            else if (std::isdigit(c) || ((c == '-' || c == '+') && next_is_digit)) {
                const std::size_t start = i;
                ++i;
                while (i < query.size() && is_number_char(query[i])) {
                    ++i;
                }
                result.push_back({
                .kind = TokenKind::Number,
                .text = std::string(query.substr(start, i - start))
                });
            }
            else if (c == '|') {
                ++i;
                result.push_back({
                .kind = TokenKind::Pipe,
                .text = "|"
                });
            } else if (c == ',') {
                ++i;
                result.push_back({
                .kind = TokenKind::Comma,
                .text = ","
                });
            } else if (is_operator_char(c)) {
                const std::size_t start = i;
                ++i;
                if (i < query.size() && query[i] == '=') {
                    ++i;
                }
                const auto text = std::string(query.substr(start, i - start));
                result.push_back({
                .kind = TokenKind::Operator,
                .text = text
                });
            } else if (c == '"') {
                const std::size_t start = i + 1;
                const auto end = query.find('"', start);

                if (end == std::string_view::npos) {
                    throw std::invalid_argument("Could not close string");
                }

                auto str = query.substr(start, end - start);

                result.push_back({
                .kind = TokenKind::String,
                .text = std::string(str)
                });

                i = end + 1;
            }
            else {
                throw std::invalid_argument("Unexpected character in query");
            }
        }

        return result;
    }
}