#include "order.h"

#include <cmath>
#include <iomanip>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <utility>

std::size_t Order::live_count_ = 0;

Order::Order(double amount) : Order(0, "", amount, "") {}

Order::Order(int id, std::string client, double amount, std::string status)
    : id_(id), client_(std::move(client)), amount_(amount), status_(std::move(status)) {
    if (id_ < 0 || !std::isfinite(amount_) || amount_ < 0.0) {
        throw std::invalid_argument("id and amount must be nonnegative; amount must be finite");
    }
    if (client_.find_first_of(" \t\r\n\v\f") != std::string::npos ||
        status_.find_first_of(" \t\r\n\v\f") != std::string::npos) {
        throw std::invalid_argument("client and status must not contain whitespace");
    }
    ++live_count_;
}

Order::Order(const Order& other)
    : id_(other.id_), client_(other.client_), amount_(other.amount_), status_(other.status_) {
    ++live_count_;
}

Order::Order(Order&& other) noexcept
    : id_(other.id_), client_(std::move(other.client_)), amount_(other.amount_),
      status_(std::move(other.status_)) {
    ++live_count_;
}

Order::~Order() { --live_count_; }
int Order::id() const noexcept { return id_; }
const std::string& Order::client() const noexcept { return client_; }
double Order::amount() const noexcept { return amount_; }
const std::string& Order::status() const noexcept { return status_; }
bool Order::operator<(const Order& other) const noexcept { return amount_ < other.amount_; }
bool Order::operator==(const Order& other) const noexcept { return amount_ == other.amount_; }
std::size_t Order::liveCount() noexcept { return live_count_; }

std::ostream& operator<<(std::ostream& out, const Order& order) {
    std::ostringstream text;
    text << std::defaultfloat << std::setprecision(6)
         << order.id() << ' ' << order.client() << ' ' << order.amount() << ' ' << order.status();
    return out << text.str();
}
