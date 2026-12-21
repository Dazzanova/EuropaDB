#include "db/types/table.h"

#include <utility>

namespace db {

Table::Table(Schema schema)
    : schema_(std::move(schema)) {}

const Schema& Table::schema() const {
    return schema_;
}

std::size_t Table::size() const {
    return rows_.size();
}

bool Table::empty() const {
    return rows_.empty();
}

const Row& Table::at(std::size_t index) const {
    return rows_.at(index);
}

void Table::insert(Row row) {
    schema_.validateRow(row);
    rows_.push_back(std::move(row));
}

}
