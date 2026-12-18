#include "db/types/column.h"

#include <stdexcept>
#include <utility>

namespace db {

Column::Column(std::string name, DataType type, bool nullable)
    : name_(std::move(name)), type_(type), nullable_(nullable) {

    if (name_.empty()) {
        throw std::invalid_argument("Column name cannot be empty");
    }

    if (type_ == DataType::NULL_TYPE) {
        throw std::invalid_argument("Column cannot have NULL_TYPE");
    }
}

const std::string& Column::name() const {
    return name_;
}

DataType Column::type() const {
    return type_;
}

bool Column::isNullable() const {
    return nullable_;
}

}
