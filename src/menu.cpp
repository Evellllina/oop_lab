#include "menu.h"

#include <algorithm>
#include <exception>
#include <iomanip>
#include <istream>
#include <ostream>
#include <sstream>
#include <stdexcept>

namespace {

void requireEnd(std::istream& in) {
    if (in.fail()) {
        throw std::invalid_argument("invalid arguments");
    }
    if (!in.eof()) {
        in >> std::ws;
        if (!in.eof()) {
            throw std::invalid_argument("unexpected extra arguments");
        }
    }
}

void print(std::ostream& out, const Book& book) {
    out << book.id << ' ' << std::quoted(book.title) << ' ' << std::quoted(book.author) << ' ' << book.year << '\n';
}

void print(std::ostream& out, const Reader& reader) {
    out << reader.id << ' ' << std::quoted(reader.name) << '\n';
}

void print(std::ostream& out, const Loan& loan) {
    out << loan.id << " book=" << loan.bookId << " reader=" << loan.readerId
        << " type=" << loan.type() << " days=" << loan.days() << '\n';
}

void print(std::ostream& out, const std::vector<const Loan*>& loans) {
    out << "Count: " << loans.size() << '\n';
    std::for_each(loans.begin(), loans.end(), [&](const Loan* loan) { print(out, *loan); });
}

void help(std::ostream& out, const Factories& factories) {
    out << "book add|edit id \"title\" \"author\" year\n"
           "reader add|edit id \"name\"\nloan add|edit id book_id reader_id type\n"
           "find book|reader|loan id\nremove book|reader|loan id\nlist\n"
           "search criterion value\nstats criterion value\nerase criterion value\n"
           "top N\nhelp\nquit\nLoan types:";
    for (const auto& entry : factories.loans) {
        out << ' ' << entry.first;
    }
    out << "\nCriteria:";
    for (const auto& entry : factories.criteria) {
        out << ' ' << entry.first;
    }
    out << '\n';
}

}

void runMenu(std::istream& input, std::ostream& out, LibraryCommands& commands,
             const LibraryQueries& queries, const Factories& factories) {
    help(out, factories);
    std::string line;
    while (out << "> " && std::getline(input, line)) {
        std::istringstream in(line);
        std::string command, action;
        if (!(in >> command)) {
            continue;
        }
        try {
            if (command == "book" || command == "reader" || command == "loan") {
                in >> action;
                if (action != "add" && action != "edit") {
                    throw std::invalid_argument("expected add or edit");
                }
                const bool update = action == "edit";
                if (command == "book") {
                    Book book{};
                    in >> book.id >> std::quoted(book.title) >> std::quoted(book.author) >> book.year;
                    requireEnd(in);
                    commands.save(std::move(book), update);
                } else if (command == "reader") {
                    Reader reader{};
                    in >> reader.id >> std::quoted(reader.name);
                    requireEnd(in);
                    commands.save(std::move(reader), update);
                } else {
                    int id = 0, book = 0, reader = 0;
                    std::string type;
                    in >> id >> book >> reader >> type;
                    requireEnd(in);
                    if (!factories.loans.contains(type)) {
                        throw std::invalid_argument("unknown loan type");
                    }
                    commands.save(factories.loans.at(type)(id, book, reader), update);
                }
                out << "Saved\n";
            } else if (command == "find" || command == "remove") {
                int id = 0;
                in >> action >> id;
                requireEnd(in);
                if (command == "find") {
                    if (action == "book") print(out, queries.book(id));
                    else if (action == "reader") print(out, queries.reader(id));
                    else if (action == "loan") print(out, queries.loan(id));
                    else throw std::invalid_argument("unknown table");
                } else {
                    bool removed = false;
                    if (action == "book") removed = commands.removeBook(id);
                    else if (action == "reader") removed = commands.removeReader(id);
                    else if (action == "loan") removed = commands.removeLoan(id);
                    else throw std::invalid_argument("unknown table");
                    out << (removed ? "Removed\n" : "Not found\n");
                }
            } else if (command == "search" || command == "stats" || command == "erase") {
                in >> action;
                if (!factories.criteria.contains(action)) {
                    throw std::invalid_argument("unknown criterion");
                }
                const auto criterion = factories.criteria.at(action)(in);
                requireEnd(in);
                if (command == "search") {
                    print(out, queries.select(*criterion));
                } else if (command == "erase") {
                    out << "Removed: " << commands.removeIf(*criterion) << '\n';
                } else {
                    const auto stats = queries.statistics(*criterion);
                    out << "Count: " << stats.count << " Total days: " << stats.totalDays
                        << " Average days: " << stats.averageDays << '\n';
                }
            } else if (command == "top") {
                long long count = -1;
                in >> count;
                requireEnd(in);
                if (count < 0) throw std::invalid_argument("N must be nonnegative");
                print(out, queries.top(static_cast<std::size_t>(count)));
            } else {
                requireEnd(in);
                if (command == "quit") return;
                if (command == "help") help(out, factories);
                else if (command == "list") {
                    out << "Books:\n";
                    std::for_each(queries.books().begin(), queries.books().end(), [&](const auto& entry) { print(out, entry.second); });
                    out << "Readers:\n";
                    std::for_each(queries.readers().begin(), queries.readers().end(), [&](const auto& entry) { print(out, entry.second); });
                    out << "Loans:\n";
                    std::for_each(queries.loans().begin(), queries.loans().end(), [&](const auto& entry) { print(out, *entry.second); });
                } else throw std::invalid_argument("unknown command; enter help");
            }
        } catch (const std::exception& error) {
            out << "Error: " << error.what() << '\n';
        }
    }
}
