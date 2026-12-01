#include "selectors.h"

#include <cmath>
#include <stdexcept>
#include <utility>

AmountStatusCriterion::AmountStatusCriterion(double minimum, std::string status)
    : minimum_(minimum), status_(std::move(status)) {
    if (!std::isfinite(minimum_)) {
        throw std::invalid_argument("minimum must be finite");
    }
}

bool AmountStatusCriterion::matches(const Order& order) const {
    return order.amount() > minimum_ && order.status() == status_;
}

bool AllOrdersCriterion::matches(const Order&) const {
    return true;
}
