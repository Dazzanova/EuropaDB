#include "db/types/row.h"

#include <utility>

namespace db {

Row::Row(std::vector<Value> values)
    : values_(std::move(values)) {}

std::size_t Row::size() const {
    return values_.size();
}

bool Row::empty() const {
    return values_.empty();
}

Value& Row::at(std::size_t index) {
    return values_.at(index);
}

const Value& Row::at(std::size_t index) const {
    return values_.at(index);
}

const std::vector<Value>& Row::values() const {
    return values_;
}

}
