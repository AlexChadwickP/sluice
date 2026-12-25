#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#include "sluice_core/tokenizer.hpp"

namespace {
    using sluice::TokenKind;
    using Kinds = std::vector<TokenKind>;
    using Texts = std::vector<std::string>;

    void expect_tokens(std::string_view query, const Kinds& kinds, const Texts& texts) {
        Kinds actual_kinds;
        Texts actual_texts;
        for (const auto& token : sluice::tokenize(query)) {
            actual_kinds.push_back(token.kind);
            actual_texts.push_back(token.text);
        }
        EXPECT_EQ(actual_texts, texts) << "Query: " << query;
        EXPECT_EQ(actual_kinds, kinds) << "Query: " << query;
    }
}  // namespace

// Stage 1: words, numbers and spaces
TEST(Tokenize, EmptyQueryHasNoTokens) {
    expect_tokens("", {}, {});
    expect_tokens("   ", {}, {});
}

TEST(Tokenize, WordAndNumber) {
    expect_tokens("take 5", {TokenKind::Word, TokenKind::Number}, {"take", "5"});
}

TEST(Tokenize, IgnoresExtraSpaces) {
    expect_tokens("  take   5  ", {TokenKind::Word, TokenKind::Number}, {"take", "5"});
}

TEST(Tokenize, WordsCanContainDigitsAndUnderscores) {
    expect_tokens("tx_id2", {TokenKind::Word}, {"tx_id2"});
}

TEST(Tokenize, NumbersCanBeNegativeOrDecimal) {
    expect_tokens("-50 12.75", {TokenKind::Number, TokenKind::Number}, {"-50", "12.75"});
}

// Stage 2: symbols
TEST(Tokenize, CommasAndPipes) {
    expect_tokens("Name, Amount | count",
                  {TokenKind::Word, TokenKind::Comma, TokenKind::Word, TokenKind::Pipe,
                   TokenKind::Word},
                  {"Name", ",", "Amount", "|", "count"});
}

TEST(Tokenize, Operators) {
    expect_tokens("< <= > >= ==", Kinds(5, TokenKind::Operator), {"<", "<=", ">", ">=", "=="});
}

TEST(Tokenize, SpacesAreOptionalAroundSymbols) {
    expect_tokens("Amount<=-50|take 5",
                  {TokenKind::Word, TokenKind::Operator, TokenKind::Number, TokenKind::Pipe,
                   TokenKind::Word, TokenKind::Number},
                  {"Amount", "<=", "-50", "|", "take", "5"});
}

TEST(Tokenize, ThrowsOnUnknownCharacter) {
    EXPECT_THROW((void)sluice::tokenize("take $5"), std::invalid_argument);
}

// Stage 3: strings
TEST(Tokenize, StringsLoseTheirQuotesAndKeepEverythingInside) {
    expect_tokens("Category == \"Eating out | 5\"",
                  {TokenKind::Word, TokenKind::Operator, TokenKind::String},
                  {"Category", "==", "Eating out | 5"});
}

TEST(Tokenize, StringsCanBeEmpty) {
    expect_tokens("\"\"", {TokenKind::String}, {""});
}

TEST(Tokenize, ThrowsWhenAStringNeverCloses) {
    EXPECT_THROW((void)sluice::tokenize("Category == \"Bills"), std::invalid_argument);
}