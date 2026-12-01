#pragma once

#include <cstddef>
#include <iosfwd>
#include <string>

class Order {
public:
    explicit Order(double amount = 0.0);
    Order(int id, std::string client, double amount, std::string status);
    Order(const Order& other);
    Order(Order&& other) noexcept;
    Order& operator=(const Order&) = default;
    Order& operator=(Order&&) noexcept = default;
    ~Order();

    int id() const noexcept;
    const std::string& client() const noexcept;
    double amount() const noexcept;
    const std::string& status() const noexcept;
    bool operator<(const Order& other) const noexcept;
    bool operator==(const Order& other) const noexcept;
    static std::size_t liveCount() noexcept;

private:
    int id_;
    std::string client_;
    double amount_;
    std::string status_;
    static std::size_t live_count_;
};

std::ostream& operator<<(std::ostream& out, const Order& order);
