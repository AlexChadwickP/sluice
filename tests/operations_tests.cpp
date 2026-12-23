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

    sluice::CsvDocument make_category_doc() {
        return sluice::CsvDocument{
            .headers = {{.name = "Name"}, {.name = "Category"}},
            .rows = {
                    {.cells = {"Tesco", "Groceries"}},
                    {.cells = {"Octopus", "Bills"}},
                    {.cells = {"Lidl", "Groceries"}},
                    {.cells = {"Mystery", ""}},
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
//endregion

//region Count By tests
TEST(CountBy, CountsRowsPerValueInAlphabeticalOrder) {
    const auto result = sluice::count_by(make_category_doc(), "Category");

    ASSERT_EQ(result.headers.size(), 2);
    EXPECT_EQ(result.headers[0].name, "Category");
    EXPECT_EQ(result.headers[1].name, "Count");

    ASSERT_EQ(result.rows.size(), 3);
    EXPECT_EQ(result.rows[0].cells, (Cells{"", "1"}));
    EXPECT_EQ(result.rows[1].cells, (Cells{"Bills", "1"}));
    EXPECT_EQ(result.rows[2].cells, (Cells{"Groceries", "2"}));
}

TEST(CountBy, KeepsHeadersWhenThereAreNoRows) {
    auto doc = make_category_doc();
    doc.rows.clear();

    const auto result = sluice::count_by(doc, "Category");

    ASSERT_EQ(result.headers.size(), 2);
    EXPECT_EQ(result.headers[0].name, "Category");
    EXPECT_EQ(result.headers[1].name, "Count");
    EXPECT_TRUE(result.rows.empty());
}

TEST(CountBy, ThrowsOnUnknownColumn) {
    EXPECT_THROW(sluice::count_by(make_category_doc(), "Nope"), std::invalid_argument);
}
//endregion

//region Sum tests
namespace {
    sluice::CsvDocument make_amount_doc(const std::vector<std::string>& amounts) {
        sluice::CsvDocument doc;
        doc.headers = {{.name = "Name"}, {.name = "Amount"}};
        for (const auto& amount : amounts) {
            doc.rows.push_back({.cells = {"Shop", amount}});
        }
        return doc;
    }
} // namespace

TEST(Sum, AddsUpPositiveAndNegativeNumbers) {
    const auto result = sluice::sum(make_amount_doc({"100", "-22.25", "-0.50"}), "Amount");

    ASSERT_EQ(result.headers.size(), 1);
    EXPECT_EQ(result.headers[0].name, "Sum");
    ASSERT_EQ(result.rows.size(), 1);
    EXPECT_EQ(result.rows[0].cells, (Cells{"77.25"}));
}

TEST(Sum, RoundsToTwoDecimalPlaces) {
    const auto result = sluice::sum(make_amount_doc({"0.1", "0.2"}), "Amount");

    ASSERT_EQ(result.rows.size(), 1);
    EXPECT_EQ(result.rows[0].cells, (Cells{"0.30"}));
}

TEST(Sum, SkipsEmptyCells) {
    const auto result = sluice::sum(make_amount_doc({"10", "", "5"}), "Amount");

    ASSERT_EQ(result.rows.size(), 1);
    EXPECT_EQ(result.rows[0].cells, (Cells{"15.00"}));
}

TEST(Sum, IsZeroWhenThereAreNoRows) {
    const auto result = sluice::sum(make_amount_doc({}), "Amount");

    ASSERT_EQ(result.rows.size(), 1);
    EXPECT_EQ(result.rows[0].cells, (Cells{"0.00"}));
}

TEST(Sum, ThrowsWhenACellIsNotANumber) {
    EXPECT_THROW(sluice::sum(make_amount_doc({"10", "abc"}), "Amount"), std::runtime_error);
}

TEST(Sum, ThrowsOnUnknownColumn) {
    EXPECT_THROW(sluice::sum(make_amount_doc({"10"}), "Nope"), std::invalid_argument);
}
//endregion

//region WhereNumber tests
namespace {
    Cells amounts_where(sluice::Comparison comparison, double value) {
        const auto doc = make_amount_doc({"-100", "-50", "", "9", "20"});
        const auto result = sluice::where_number(doc, "Amount", comparison, value);

        Cells amounts;
        for (const auto& row : result.rows) {
            amounts.push_back(row.cells[1]);
        }
        return amounts;
    }
} // namespace

TEST(WhereNumber, LessLeavesOutTheExactValue) {
    EXPECT_EQ(amounts_where(sluice::Comparison::Less, -50), (Cells{"-100"}));
}

TEST(WhereNumber, LessOrEqualKeepsTheExactValue) {
    EXPECT_EQ(amounts_where(sluice::Comparison::LessOrEqual, -50), (Cells{"-100", "-50"}));
}

TEST(WhereNumber, GreaterComparesAsNumbersNotText) {
    EXPECT_EQ(amounts_where(sluice::Comparison::Greater, 9), (Cells{"20"}));
}

TEST(WhereNumber, GreaterOrEqualKeepsTheExactValue) {
    EXPECT_EQ(amounts_where(sluice::Comparison::GreaterOrEqual, 9), (Cells{"9", "20"}));
}

TEST(WhereNumber, SkipsEmptyCells) {
    EXPECT_EQ(amounts_where(sluice::Comparison::Greater, -1000),
              (Cells{"-100", "-50", "9", "20"}));
}

TEST(WhereNumber, KeepsHeadersAndWholeRows) {
    const auto result = sluice::where_number(make_amount_doc({"5", "50"}), "Amount",
                                             sluice::Comparison::Greater, 10);

    ASSERT_EQ(result.headers.size(), 2);
    EXPECT_EQ(result.headers[0].name, "Name");
    EXPECT_EQ(result.headers[1].name, "Amount");
    ASSERT_EQ(result.rows.size(), 1);
    EXPECT_EQ(result.rows[0].cells, (Cells{"Shop", "50"}));
}

TEST(WhereNumber, ThrowsWhenACellIsNotANumber) {
    EXPECT_THROW(sluice::where_number(make_amount_doc({"10", "abc"}), "Amount",
                                      sluice::Comparison::Less, 0),
                 std::runtime_error);
}

TEST(WhereNumber, ThrowsOnUnknownColumn) {
    EXPECT_THROW(sluice::where_number(make_amount_doc({"10"}), "Nope",
                                      sluice::Comparison::Less, 0),
                 std::invalid_argument);
}
//endregion