//
// Created by Alex Chadwick on 22/12/2026.
//
#include <gtest/gtest.h>

#include "sluice_core/operations.hpp"

namespace {
    using Cells = std::vector<std::string>;

    sluice::CsvDocument make_doc() {
        return sluice::CsvDocument{
            .headers = {{.name = "Date"}, {.name = "Name"}, {.name = "Amount"}},
            .rows = {
                    {.cells = {"2026-01-01", "Tesco", "-10.00"}},
                    {.cells = {"2026-01-02", "Lidl", "-20.00"}},
                },
            };
    }
}

//region Take tests
TEST(Take, ReturnsHeaderAndRows) {
    const auto doc = sluice::parse("Name,Age\nJohn,23\nJane,28\nPeter,50");
    const auto res = sluice::take(doc, 2);
    ASSERT_EQ(res.rows.size(), 2);
    ASSERT_EQ(res.rows[1].cells[0], "Jane");
}

TEST(Take, ReturnsAllRowsWhenTakeIsLargerThanData) {
    const auto doc = sluice::parse("Name,Age\nJohn,23\nJane,28\nPeter,50");
    const auto res = sluice::take(doc, 10);
    ASSERT_EQ(res.rows.size(), 3);
}

TEST(Take, ReturnsHeadersAndNoRowsWhenCountIs0) {
    const auto doc = sluice::parse("Name,Age\nJohn,23\nJane,28\nPeter,50");
    const auto res = sluice::take(doc, 0);
    ASSERT_EQ(res.rows.size(), 0);
    ASSERT_EQ(res.headers.size(), 2);
}
//endregion

//region Project tests
TEST(Project, KeepsOnlyRequestedColumns) {
    const auto result = sluice::project(make_doc(), {"Date", "Amount"});

    ASSERT_EQ(result.headers.size(), 2);
    EXPECT_EQ(result.headers[0].name, "Date");
    EXPECT_EQ(result.headers[1].name, "Amount");

    ASSERT_EQ(result.rows.size(), 2);
    EXPECT_EQ(result.rows[0].cells, (Cells{"2026-01-01", "-10.00"}));
    EXPECT_EQ(result.rows[1].cells, (Cells{"2026-01-02", "-20.00"}));
}

TEST(Project, UsesRequestedOrder) {
    const auto result = sluice::project(make_doc(), {"Amount", "Date"});

    ASSERT_EQ(result.headers.size(), 2);
    EXPECT_EQ(result.headers[0].name, "Amount");
    EXPECT_EQ(result.headers[1].name, "Date");

    ASSERT_EQ(result.rows.size(), 2);
    EXPECT_EQ(result.rows[0].cells, (Cells{"-10.00", "2026-01-01"}));
}

TEST(Project, ThrowsOnUnknownColumn) {
    EXPECT_THROW(sluice::project(make_doc(), {"Date", "Nope"}), std::invalid_argument);
}

TEST(Project, KeepsHeadersWhenThereAreNoRows) {
    auto doc = make_doc();
    doc.rows.clear();

    const auto result = sluice::project(doc, {"Name"});

    ASSERT_EQ(result.headers.size(), 1);
    EXPECT_EQ(result.headers[0].name, "Name");
    EXPECT_TRUE(result.rows.empty());
}
//endregion

//region WhereEquals tests
TEST(WhereEquals, FiltersOnTextEquality) {
    const auto result = sluice::where_equals(make_doc(), "Name", "Tesco");

    ASSERT_EQ(result.rows.size(), 1);
    ASSERT_EQ(result.rows[0].cells[1], "Tesco");
}

TEST(WhereEquals, ThrowsOnUnknownColumn) {
    EXPECT_THROW(sluice::where_equals(make_doc(), "ThisColumnDoesNotExist", "N/A"), std::invalid_argument);
}

TEST(WhereEquals, NoMatchesReturnsHeaders) {
    const auto result = sluice::where_equals(make_doc(), "Name", "Alcampo");

    ASSERT_TRUE(!result.headers.empty());
    ASSERT_TRUE(result.rows.empty());
}
//endregion

//region Count tests
TEST(Count, ReturnsDocumentWithHeader) {
    const auto result = sluice::count(make_doc());

    ASSERT_EQ(result.headers.size(), 1);
    ASSERT_EQ(result.headers[0].name, "Count");
}

TEST(Count, ReturnsDocumentWithCorrectCount) {
    const auto result = sluice::count(make_doc());

    ASSERT_EQ(result.rows.size(), 1);
    ASSERT_EQ(result.rows[0].cells[0], "2");
}

TEST(Count, NoRowsReturnsOneRow) {
    const auto result = sluice::count(sluice::where_equals(make_doc(), "Name", "Alcampo"));

    ASSERT_EQ(result.rows.size(), 1);
    ASSERT_EQ(result.rows[0].cells[0], "0");
}