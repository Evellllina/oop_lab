#pragma once

#include "criterion.h"

#include <string>

class AmountStatusCriterion final : public Criterion {
public:
    AmountStatusCriterion(double minimum, std::string status);
    bool matches(const Order& order) const override;

private:
    double minimum_;
    std::string status_;
};

class AllOrdersCriterion final : public Criterion {
public:
    bool matches(const Order& order) const override;
};
