//
// Created by Alex Chadwick on 22/12/2026.
//
#include <gtest/gtest.h>

#include "sluice_core/parser.hpp"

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