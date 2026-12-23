//
// Created by Alex Chadwick on 22/12/2026.
//
#include <gtest/gtest.h>

#include "sluice_core/parser.hpp"

//region Row tests
TEST(GetRows, KeepsLastWithoutNewLine) {
    const auto rows = sluice::get_rows("a\nb");

    ASSERT_EQ(rows.size(), 2);
    ASSERT_EQ(rows[0].contents, "a");
    ASSERT_EQ(rows[1].contents, "b");
}

TEST(GetRows, KeepsLastWithNewLine) {
    const auto rows = sluice::get_rows("a\nb\n");

    ASSERT_EQ(rows.size(), 2);
    ASSERT_EQ(rows[0].contents, "a");
    ASSERT_EQ(rows[1].contents, "b");
}

TEST(GetRows, NoEntriesReturnsNoRows) {
    const auto rows = sluice::get_rows("");

    ASSERT_EQ(rows.size(), 0);
}

TEST(GetRows, BlankLinesDontCreateRows) {
    const auto rows = sluice::get_rows("a\n\nb\n");
    ASSERT_EQ(rows.size(), 2);
    ASSERT_EQ(rows[0].contents, "a");
    ASSERT_EQ(rows[1].contents, "b");
}
//endregion

//region SeparatedRow tests
TEST(SeparatedRow, FromEmptyReturnsEmptyCells) {
    const auto rows = sluice::separate_row("");
    ASSERT_TRUE(rows.cells.empty());
}

TEST(SeparatedRow, FromSimpleStringView) {
    const auto sep_rows = sluice::separate_row("1,2,3");
    ASSERT_EQ(sep_rows.cells.size(), 3);
    ASSERT_EQ(sep_rows.cells[0], "1");
    ASSERT_EQ(sep_rows.cells[1], "2");
    ASSERT_EQ(sep_rows.cells[2], "3");
}

TEST(SeparatedRow, FromComplexStringView) {
    const auto sep_rows = sluice::separate_row("1,\"2,3\",4");
    ASSERT_EQ(sep_rows.cells.size(), 3);
    ASSERT_EQ(sep_rows.cells[0], "1");
    ASSERT_EQ(sep_rows.cells[1], "2,3");
    ASSERT_EQ(sep_rows.cells[2], "4");
}

TEST(SeparatedRow, ComplexWithLineBreaksKeepsLineBreaks) {
    const auto sep_rows = sluice::separate_row("1,\"2,\n3\",\n4");
    ASSERT_EQ(sep_rows.cells.size(), 3);
    ASSERT_EQ(sep_rows.cells[0], "1");
    ASSERT_EQ(sep_rows.cells[1], "2,\n3");
    ASSERT_EQ(sep_rows.cells[2], "\n4");
}

TEST(SeparatedRow, KeepsEmptyCells) {
    const auto sep_rows = sluice::separate_row("1,,3");
    ASSERT_EQ(sep_rows.cells.size(), 3);
    ASSERT_EQ(sep_rows.cells[1], "");
}

TEST(SeparatedRow, KeepsEmptyEndCells) {
    const auto sep_rows = sluice::separate_row("1,3,");
    ASSERT_EQ(sep_rows.cells.size(), 3);
    ASSERT_EQ(sep_rows.cells[2], "");
}

TEST(SeparatedRow, KeepsEscapedQuotes) {
    const auto sep_rows = sluice::separate_row("1,\"say \"\"hi\"\"\"");
    ASSERT_EQ(sep_rows.cells.size(), 2);
    ASSERT_EQ(sep_rows.cells[1], "say \"hi\"");
}
//endregion

//region CsvDocument tests
TEST(CsvDocument, EmptyParses) {
    const auto document = sluice::parse("");
    ASSERT_EQ(document.headers.size(), 0);
    ASSERT_EQ(document.rows.size(), 0);
}

TEST(CsvDocument, SimpleDocumentParses) {
    const auto document = sluice::parse("Name,Age\nJohn,23\nJane,38");
    ASSERT_EQ(document.headers.size(), 2);
    ASSERT_EQ(document.rows.size(), 2);
}

TEST(CsvDocument, KeepsLineBreakInsideQuotes) {
    const auto doc = sluice::parse("note,amount\n\"line 1\nline 2\",5\n");

    ASSERT_EQ(doc.rows.size(), 1);
    ASSERT_EQ(doc.rows[0].cells.size(), 2);
    EXPECT_EQ(doc.rows[0].cells[0], "line 1\nline 2");
    EXPECT_EQ(doc.rows[0].cells[1], "5");
}
//endregion

//region Parse number tests
TEST(ParseNumber, OnlyAcceptsWholeNumbersAsText) {
    EXPECT_EQ(sluice::parse_number("-22.25"), -22.25);
    EXPECT_EQ(sluice::parse_number("050"), 50.0);
    EXPECT_EQ(sluice::parse_number(""), std::nullopt);
    EXPECT_EQ(sluice::parse_number("abc"), std::nullopt);
    EXPECT_EQ(sluice::parse_number("12abc"), std::nullopt);
}
//endregion