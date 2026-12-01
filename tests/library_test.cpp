#include "menu.h"

#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>

class LibraryTest : public testing::Test {
protected:
    MemoryRepository data;
    LibraryCommands commands{data};
    LibraryQueries queries{data};
    Factories factories = makeFactories();

    void SetUp() override {
        commands.save(Book{1, "One", "Author A", 2000});
        commands.save(Book{2, "Two", "Author B", 2000});
        commands.save(Reader{1, "Anna"});
        commands.save(factories.loans.at("home")(1, 1, 1));
        commands.save(factories.loans.at("room")(2, 2, 1));
    }
};

TEST_F(LibraryTest, BookCrud) {
    commands.save(Book{10, "New", "Writer", 2020});
    EXPECT_EQ(queries.book(10).title, "New");
    commands.save(Book{10, "Changed", "Writer", 2021}, true);
    EXPECT_EQ(queries.book(10).year, 2021);
    EXPECT_TRUE(commands.removeBook(10));
    EXPECT_THROW(queries.book(10), std::out_of_range);
}

TEST_F(LibraryTest, ReaderCrud) {
    commands.save(Reader{10, "Vera"});
    EXPECT_EQ(queries.reader(10).name, "Vera");
    commands.save(Reader{10, "Ivan"}, true);
    EXPECT_EQ(queries.reader(10).name, "Ivan");
    EXPECT_TRUE(commands.removeReader(10));
}

TEST_F(LibraryTest, LoanCrud) {
    commands.save(factories.loans.at("home")(10, 1, 1));
    EXPECT_EQ(queries.loan(10).days(), 14);
    commands.save(factories.loans.at("room")(10, 2, 1), true);
    EXPECT_EQ(queries.loan(10).days(), 1);
    EXPECT_TRUE(commands.removeLoan(10));
}

TEST_F(LibraryTest, DuplicateIds) {
    EXPECT_THROW(commands.save(Book{1, "Other", "Writer", 2020}), std::invalid_argument);
    EXPECT_THROW(commands.save(Reader{1, "Other"}), std::invalid_argument);
    EXPECT_THROW(commands.save(factories.loans.at("room")(1, 1, 1)), std::invalid_argument);
}

TEST_F(LibraryTest, InvalidData) {
    EXPECT_THROW(commands.save(Book{10, "Book", "Writer", -1}), std::invalid_argument);
    EXPECT_THROW(commands.save(Reader{10, ""}), std::invalid_argument);
    EXPECT_THROW(commands.save(factories.loans.at("home")(10, 99, 1)), std::invalid_argument);
    EXPECT_THROW(commands.save(factories.loans.at("home")(10, 1, 99)), std::invalid_argument);
}

TEST_F(LibraryTest, ReferencedRecords) {
    EXPECT_THROW(commands.removeBook(1), std::invalid_argument);
    EXPECT_THROW(commands.removeReader(1), std::invalid_argument);
}

TEST_F(LibraryTest, Search) {
    EXPECT_EQ(queries.select(YearCriterion(2000)).size(), 2u);
    const auto found = queries.select(AuthorCriterion("Author A"));
    ASSERT_EQ(found.size(), 1u);
    EXPECT_EQ(found[0]->id, 1);
    EXPECT_TRUE(queries.select(YearCriterion(1999)).empty());
}

TEST_F(LibraryTest, Statistics) {
    const auto stats = queries.statistics(YearCriterion(2000));
    EXPECT_EQ(stats.count, 2u);
    EXPECT_DOUBLE_EQ(stats.totalDays, 15);
    EXPECT_DOUBLE_EQ(stats.averageDays, 7.5);
    EXPECT_DOUBLE_EQ(queries.statistics(YearCriterion(1999)).averageDays, 0);
}

TEST_F(LibraryTest, TopN) {
    const auto top = queries.top(1);
    ASSERT_EQ(top.size(), 1u);
    EXPECT_EQ(top[0]->id, 1);
    EXPECT_TRUE(queries.top(0).empty());
    EXPECT_EQ(queries.top(100).size(), 2u);
}

TEST_F(LibraryTest, DeleteByCriterion) {
    EXPECT_EQ(commands.removeIf(YearCriterion(1999)), 0u);
    EXPECT_EQ(commands.removeIf(YearCriterion(2000)), 2u);
    EXPECT_TRUE(queries.loans().empty());
    EXPECT_EQ(queries.books().size(), 2u);
}

namespace {

class ShortLoan final : public Loan {
public:
    using Loan::Loan;
    std::string type() const override { return "short"; }
    int days() const override { return 3; }
};

class AllBooks final : public BookCriterion {
public:
    bool matches(const Book&) const override { return true; }
};

}

TEST_F(LibraryTest, ExtendWithoutChangingMenu) {
    factories.loans["short"] = [](int id, int book, int reader) { return std::make_unique<ShortLoan>(id, book, reader); };
    factories.criteria["all"] = [](std::istream&) { return std::make_unique<AllBooks>(); };
    std::istringstream input("loan add 10 1 1 short\nsearch all\nquit\n");
    std::ostringstream output;
    runMenu(input, output, commands, queries, factories);
    EXPECT_NE(output.str().find("type=short days=3"), std::string::npos);
    EXPECT_NE(output.str().find("Count: 3"), std::string::npos);
    EXPECT_EQ(output.str().find("Error:"), std::string::npos);
}

TEST_F(LibraryTest, MenuAndInvalidInput) {
    std::istringstream input("reader add 10 Vera\nreader edit 10 Ivan\nfind reader 10\nremove reader 10\nunknown\nquit\n");
    std::ostringstream output;
    runMenu(input, output, commands, queries, factories);
    EXPECT_FALSE(queries.readers().contains(10));
    EXPECT_NE(output.str().find("10 \"Ivan\""), std::string::npos);
    EXPECT_NE(output.str().find("Error:"), std::string::npos);
}
