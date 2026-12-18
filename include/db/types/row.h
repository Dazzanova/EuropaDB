#pragma once

#include "db/types/value.h"
#include <cstddef>
#include <vector>

namespace db {

class Row {
public:
    Row() = default;
    explicit Row(std::vector<Value> values);

    std::size_t size() const;
    bool empty() const;

    Value& at(std::size_t index);
    const Value& at(std::size_t index) const;

    const std::vector<Value>& values() const;

private:
    std::vector<Value> values_;
};

}
