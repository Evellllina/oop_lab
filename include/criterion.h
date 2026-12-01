#pragma once

#include "order.h"

class Criterion {
public:
    virtual ~Criterion() = default;
    virtual bool matches(const Order& order) const = 0;
};
