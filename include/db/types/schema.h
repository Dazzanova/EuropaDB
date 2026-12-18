#pragma once

#include "db/types/column.h"
#include "db/types/row.h"

#include <cstddef>
#include <vector>

namespace db {

class Schema {
public:
    explicit Schema(std::vector<Column> columns);

    std::size_t size() const;
    const Column& at(std::size_t index) const;

    void validateRow(const Row& row) const;

private:
    std::vector<Column> columns_;
};

}
