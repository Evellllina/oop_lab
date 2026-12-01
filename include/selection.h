#pragma once

#include "order.h"

#include <cstddef>
#include <iosfwd>
#include <memory>

class Selection {
public:
    Selection() = default;
    Selection(const Selection& other);
    Selection(Selection&& other) noexcept;
    Selection& operator=(const Selection& other);
    Selection& operator=(Selection&& other) noexcept;
    ~Selection() = default;

    void add(std::weak_ptr<const Order> order);
    const std::weak_ptr<const Order>& at(std::size_t index) const;
    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    bool empty() const noexcept;
    void swap(Selection& other) noexcept;

private:
    std::unique_ptr<std::weak_ptr<const Order>[]> data_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
};

std::ostream& operator<<(std::ostream& out, const Selection& selection);
