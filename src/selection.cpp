#include "selection.h"

#include <limits>
#include <ostream>
#include <stdexcept>
#include <utility>

Selection::Selection(const Selection& other) {
    for (std::size_t i = 0; i < other.size_; ++i) {
        add(other.data_[i]);
    }
}

Selection::Selection(Selection&& other) noexcept
    : data_(std::move(other.data_)), size_(std::exchange(other.size_, 0)),
      capacity_(std::exchange(other.capacity_, 0)) {}

Selection& Selection::operator=(const Selection& other) {
    Selection copy(other);
    swap(copy);
    return *this;
}

Selection& Selection::operator=(Selection&& other) noexcept {
    Selection moved(std::move(other));
    swap(moved);
    return *this;
}

void Selection::add(std::weak_ptr<const Order> order) {
    if (size_ == capacity_) {
        const auto limit = std::numeric_limits<std::size_t>::max() / sizeof(std::weak_ptr<const Order>);
        if (capacity_ >= limit) {
            throw std::length_error("selection is too large");
        }
        const auto nextCapacity = capacity_ == 0 ? 1
                                : (capacity_ > limit / 2 ? limit : capacity_ * 2);
        auto next = std::make_unique<std::weak_ptr<const Order>[]>(nextCapacity);
        for (std::size_t i = 0; i < size_; ++i) {
            next[i] = data_[i];
        }
        data_ = std::move(next);
        capacity_ = nextCapacity;
    }
    data_[size_++] = std::move(order);
}

const std::weak_ptr<const Order>& Selection::at(std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("selection index is out of range");
    }
    return data_[index];
}

std::size_t Selection::size() const noexcept { return size_; }
std::size_t Selection::capacity() const noexcept { return capacity_; }
bool Selection::empty() const noexcept { return size_ == 0; }

void Selection::swap(Selection& other) noexcept {
    using std::swap;
    swap(data_, other.data_);
    swap(size_, other.size_);
    swap(capacity_, other.capacity_);
}

std::ostream& operator<<(std::ostream& out, const Selection& selection) {
    out << selection.size() << '\n';
    for (std::size_t i = 0; i < selection.size(); ++i) {
        if (const auto order = selection.at(i).lock()) {
            out << *order << '\n';
        } else {
            out << "[expired]\n";
        }
    }
    return out;
}
