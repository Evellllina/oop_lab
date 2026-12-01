#include "library.h"

#include <algorithm>
#include <iterator>
#include <numeric>

std::vector<const Loan*> LibraryQueries::select(const BookCriterion& criterion) const {
    std::vector<const Loan*> result;
    std::for_each(loans().begin(), loans().end(), [&](const auto& entry) {
        if (criterion.matches(book(entry.second->bookId))) {
            result.push_back(entry.second.get());
        }
    });
    return result;
}

Statistics LibraryQueries::statistics(const BookCriterion& criterion) const {
    const auto selected = select(criterion);
    const double total = std::accumulate(selected.begin(), selected.end(), 0.0,
        [](double sum, const Loan* loan) { return sum + loan->days(); });
    return {selected.size(), total, selected.empty() ? 0.0 : total / selected.size()};
}

std::vector<const Loan*> LibraryQueries::top(std::size_t count) const {
    std::vector<const Loan*> result;
    std::transform(loans().begin(), loans().end(), std::back_inserter(result),
                   [](const auto& entry) { return entry.second.get(); });
    std::sort(result.begin(), result.end(), [](const Loan* first, const Loan* second) {
        return first->days() != second->days() ? first->days() > second->days() : first->id < second->id;
    });
    result.resize(std::min(count, result.size()));
    return result;
}
