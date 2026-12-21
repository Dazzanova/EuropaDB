#include "db/types/table.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <vector>

using db::Column;
using db::DataType;
using db::Row;
using db::Schema;
using db::Table;
using db::Value;

TEST(TableTest, StartsEmpty) {
    Table table(Schema(std::vector<Column>{Column("id", DataType::INTEGER)}));

    EXPECT_TRUE(table.empty());
    EXPECT_EQ(table.size(), 0);
    EXPECT_EQ(table.schema().size(), 1);
}

TEST(TableTest, InsertsAndRetrievesValidRow) {
    Table table(Schema(std::vector<Column>{
        Column("id", DataType::INTEGER, false),
        Column("name", DataType::TEXT)
    }));
    table.insert(Row(std::vector<Value>{Value(7), Value(std::string("EuropaDB"))}));

    ASSERT_EQ(table.size(), 1);
    EXPECT_EQ(table.at(0).at(0).asInteger(), 7);
    EXPECT_EQ(table.at(0).at(1).asText(), "EuropaDB");
}

TEST(TableTest, RejectsInvalidRowWithoutStoringIt) {
    Table table(Schema(std::vector<Column>{Column("id", DataType::INTEGER)}));

    EXPECT_THROW(
        table.insert(Row(std::vector<Value>{Value(7.5)})),
        std::invalid_argument
    );
    EXPECT_TRUE(table.empty());
}

TEST(TableTest, PreservesInsertionOrder) {
    Table table(Schema(std::vector<Column>{Column("id", DataType::INTEGER)}));
    table.insert(Row(std::vector<Value>{Value(1)}));
    table.insert(Row(std::vector<Value>{Value(2)}));

    ASSERT_EQ(table.size(), 2);
    EXPECT_EQ(table.at(0).at(0).asInteger(), 1);
    EXPECT_EQ(table.at(1).at(0).asInteger(), 2);
}

TEST(TableTest, ThrowsForInvalidRowIndex) {
    Table table(Schema(std::vector<Column>{Column("id", DataType::INTEGER)}));

    EXPECT_THROW(table.at(0), std::out_of_range);
}
