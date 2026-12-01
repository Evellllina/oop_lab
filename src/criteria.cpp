#include "models.h"

#include <stdexcept>
#include <utility>

YearCriterion::YearCriterion(int year) : year_(year) {
    if (year <= 0 || year > 9999) {
        throw std::invalid_argument("year must be in [1, 9999]");
    }
}

AuthorCriterion::AuthorCriterion(std::string author) : author_(std::move(author)) {
    if (author_.empty()) {
        throw std::invalid_argument("author must not be empty");
    }
}
