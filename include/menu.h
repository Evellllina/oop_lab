#pragma once

#include "library.h"

#include <functional>
#include <iosfwd>

struct Factories {
    using LoanFactory = std::function<std::unique_ptr<Loan>(int, int, int)>;
    using CriterionFactory = std::function<std::unique_ptr<BookCriterion>(std::istream&)>;
    std::map<std::string, LoanFactory> loans;
    std::map<std::string, CriterionFactory> criteria;
};

Factories makeFactories();

void runMenu(std::istream& in, std::ostream& out, LibraryCommands& commands,
             const LibraryQueries& queries, const Factories& factories);
