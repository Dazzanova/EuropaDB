#pragma once

#include "db/types/data_type.h"

#include <string>

namespace db {

class Column {
public:
    Column(std::string name, DataType type, bool nullable = true);

    const std::string& name() const;
    DataType type() const;
    bool isNullable() const;

private:
    std::string name_;
    DataType type_;
    bool nullable_;
};

}
