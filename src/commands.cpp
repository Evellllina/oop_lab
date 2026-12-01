#include "library.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace {

void require(bool condition, const char* message) {
    if (!condition) {
        throw std::invalid_argument(message);
    }
}

}

void LibraryCommands::save(Book book, bool update) {
    require(book.id > 0 && !book.title.empty() && !book.author.empty() &&
            book.year > 0 && book.year <= 9999, "invalid book");
    require(data_.books().contains(book.id) == update, update ? "book not found" : "duplicate book id");
    data_.books().insert_or_assign(book.id, std::move(book));
}

void LibraryCommands::save(Reader reader, bool update) {
    require(reader.id > 0 && !reader.name.empty(), "invalid reader");
    require(data_.readers().contains(reader.id) == update, update ? "reader not found" : "duplicate reader id");
    data_.readers().insert_or_assign(reader.id, std::move(reader));
}

void LibraryCommands::save(std::unique_ptr<Loan> loan, bool update) {
    require(loan && loan->id > 0, "invalid loan");
    require(data_.books().contains(loan->bookId), "book not found");
    require(data_.readers().contains(loan->readerId), "reader not found");
    require(loan->days() > 0, "loan duration must be positive");
    require(data_.loans().contains(loan->id) == update, update ? "loan not found" : "duplicate loan id");
    const int id = loan->id;
    data_.loans().insert_or_assign(id, std::move(loan));
}

bool LibraryCommands::removeBook(int id) {
    require(std::none_of(data_.loans().begin(), data_.loans().end(),
            [id](const auto& entry) { return entry.second->bookId == id; }), "book has loans");
    return data_.books().erase(id) != 0;
}

bool LibraryCommands::removeReader(int id) {
    require(std::none_of(data_.loans().begin(), data_.loans().end(),
            [id](const auto& entry) { return entry.second->readerId == id; }), "reader has loans");
    return data_.readers().erase(id) != 0;
}

bool LibraryCommands::removeLoan(int id) {
    return data_.loans().erase(id) != 0;
}

std::size_t LibraryCommands::removeIf(const BookCriterion& criterion) {
    return std::erase_if(data_.loans(), [&](const auto& entry) {
        return criterion.matches(data_.books().at(entry.second->bookId));
    });
}
