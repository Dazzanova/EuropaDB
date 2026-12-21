#include "db/types/schema.h"

#include <stdexcept>
#include <utility>

namespace db {

Schema::Schema(std::vector<Column> columns)
    : columns_(std::move(columns)) {
    if (columns_.empty()) {
        throw std::invalid_argument("Schema must contain at least one column");
    }

    for (std::size_t index = 0; index < columns_.size(); ++index) {
        for (std::size_t previous = 0; previous < index; ++previous) {
            if (columns_[index].name() == columns_[previous].name()) {
                throw std::invalid_argument(
                    "Duplicate column name: " + columns_[index].name()
                );
            }
        }
    }
}

std::size_t Schema::size() const {
    return columns_.size();
}

const Column& Schema::at(std::size_t index) const {
    return columns_.at(index);
}

void Schema::validateRow(const Row& row) const {
    if (row.size() != columns_.size()) {
        throw std::invalid_argument("Row field count does not match schema");
    }

    for (std::size_t index = 0; index < columns_.size(); ++index) {
        const Column& column = columns_[index];
        const Value& value = row.at(index);

        if (value.isNull()) {
            if (!column.isNullable()) {
                throw std::invalid_argument(
                    "NULL value is not allowed for column: " + column.name()
                );
            }
            continue;
        }

        if (value.type() != column.type()) {
            throw std::invalid_argument(
                "Value type does not match column: " + column.name()
            );
        }
    }
}

}
