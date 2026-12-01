#pragma once

#include "models.h"

#include <map>
#include <memory>
#include <vector>

using BookTable = std::map<int, Book>;
using ReaderTable = std::map<int, Reader>;
using LoanTable = std::map<int, std::unique_ptr<const Loan>>;

class Repository {
public:
    virtual ~Repository() = default;
    virtual BookTable& books() = 0;
    virtual ReaderTable& readers() = 0;
    virtual LoanTable& loans() = 0;
    virtual const BookTable& books() const = 0;
    virtual const ReaderTable& readers() const = 0;
    virtual const LoanTable& loans() const = 0;
};

class MemoryRepository final : public Repository {
    BookTable books_;
    ReaderTable readers_;
    LoanTable loans_;
public:
    BookTable& books() override { return books_; }
    ReaderTable& readers() override { return readers_; }
    LoanTable& loans() override { return loans_; }
    const BookTable& books() const override { return books_; }
    const ReaderTable& readers() const override { return readers_; }
    const LoanTable& loans() const override { return loans_; }
};

class LibraryCommands {
    Repository& data_;
public:
    explicit LibraryCommands(Repository& data) : data_(data) {}
    void save(Book book, bool update = false);
    void save(Reader reader, bool update = false);
    void save(std::unique_ptr<Loan> loan, bool update = false);
    bool removeBook(int id);
    bool removeReader(int id);
    bool removeLoan(int id);
    std::size_t removeIf(const BookCriterion& criterion);
};

struct Statistics {
    std::size_t count;
    double totalDays, averageDays;
};

class LibraryQueries {
    const Repository& data_;
public:
    explicit LibraryQueries(const Repository& data) : data_(data) {}
    const BookTable& books() const { return data_.books(); }
    const ReaderTable& readers() const { return data_.readers(); }
    const LoanTable& loans() const { return data_.loans(); }
    const Book& book(int id) const { return books().at(id); }
    const Reader& reader(int id) const { return readers().at(id); }
    const Loan& loan(int id) const { return *loans().at(id); }
    std::vector<const Loan*> select(const BookCriterion& criterion) const;
    Statistics statistics(const BookCriterion& criterion) const;
    std::vector<const Loan*> top(std::size_t count) const;
};
