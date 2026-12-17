#include "db/types/value.h"

#include <utility>

namespace db {

Value::Value() : data_(std::monostate{}) {}

Value::Value(int value) : data_(static_cast<std::int64_t>(value)) {}

Value::Value(std::int64_t value) : data_(value) {}

Value::Value(double value) : data_(value) {}

Value::Value(bool value) : data_(value) {}

Value::Value(std::string value) : data_(std::move(value)) {}

DataType Value::type() const {
    switch (data_.index()) {
        case 0: return DataType::NULL_TYPE;
        case 1: return DataType::INTEGER;
        case 2: return DataType::DOUBLE;
        case 3: return DataType::BOOLEAN;
        case 4: return DataType::TEXT;
        default: return DataType::NULL_TYPE;
    }
}

bool Value::isNull() const {
    return std::holds_alternative<std::monostate>(data_);
}

std::int64_t Value::asInteger() const {
    return std::get<std::int64_t>(data_);
}

double Value::asDouble() const {
    return std::get<double>(data_);
}

bool Value::asBoolean() const {
    return std::get<bool>(data_);
}

const std::string& Value::asText() const {
    return std::get<std::string>(data_);
}

bool Value::operator==(const Value& other) const {
    return data_ == other.data_;
}

bool Value::operator!=(const Value& other) const {
    return !(*this == other);
}

}
