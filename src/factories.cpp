#include "menu.h"

#include <iomanip>
#include <istream>

Factories makeFactories() {
    Factories result;
    result.loans["home"] = [](int id, int book, int reader) { return std::make_unique<HomeLoan>(id, book, reader); };
    result.loans["room"] = [](int id, int book, int reader) { return std::make_unique<RoomLoan>(id, book, reader); };
    result.criteria["year"] = [](std::istream& in) { int year = 0; in >> year; return std::make_unique<YearCriterion>(year); };
    result.criteria["author"] = [](std::istream& in) { std::string author; in >> std::quoted(author); return std::make_unique<AuthorCriterion>(author); };
    return result;
}
