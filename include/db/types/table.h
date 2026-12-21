#pragma once

#include "db/types/row.h"
#include "db/types/schema.h"

#include <cstddef>
#include <vector>

namespace db {

class Table {
public:
    explicit Table(Schema schema);

    const Schema& schema() const;
    std::size_t size() const;
    bool empty() const;
    const Row& at(std::size_t index) const;

    void insert(Row row);

private:
    Schema schema_;
    std::vector<Row> rows_;
};

}
