#pragma once

#include <string>

struct Book {
    int id;
    std::string title, author;
    int year;
};

struct Reader {
    int id;
    std::string name;
};

class Loan {
public:
    const int id, bookId, readerId;
    Loan(int id, int bookId, int readerId) : id(id), bookId(bookId), readerId(readerId) {}
    virtual ~Loan() = default;
    virtual std::string type() const = 0;
    virtual int days() const = 0;
};

class HomeLoan final : public Loan {
public:
    using Loan::Loan;
    std::string type() const override { return "home"; }
    int days() const override { return 14; }
};

class RoomLoan final : public Loan {
public:
    using Loan::Loan;
    std::string type() const override { return "room"; }
    int days() const override { return 1; }
};

class BookCriterion {
public:
    virtual ~BookCriterion() = default;
    virtual bool matches(const Book& book) const = 0;
};

class YearCriterion final : public BookCriterion {
    int year_;
public:
    explicit YearCriterion(int year);
    bool matches(const Book& book) const override { return book.year == year_; }
};

class AuthorCriterion final : public BookCriterion {
    std::string author_;
public:
    explicit AuthorCriterion(std::string author);
    bool matches(const Book& book) const override { return book.author == author_; }
};
