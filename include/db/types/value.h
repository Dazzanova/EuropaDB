#pragma once

#include "db/types/data_type.h"

#include <string>
#include <variant>

namespace db {

class Value {
public:

    // Storage -> actual container for value
    // variant -> guarantees one datatype
    // monostate -> NULL
    //  
    using Storage = std::variant<
        std::monostate,
        int,
        double,
        bool,
        std::string
    >;

    Value();
    explicit Value(int value);
    explicit Value(double value);
    explicit Value(bool value);
    explicit Value(std::string value);

    DataType type() const;
    bool isNull() const;

    int asInteger() const;
    double asDouble() const;
    bool asBoolean() const;
    const std::string& asText() const;

    bool operator==(const Value& other) const;
    bool operator!=(const Value& other) const;

private:
    Storage data_;
};

}
