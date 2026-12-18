#include "db/types/column.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

using db::Column;
using db::DataType;

TEST(ColumnTest, StoresMetadata) {
    Column column("age", DataType::INTEGER);

    EXPECT_EQ(column.name(), "age");
    EXPECT_EQ(column.type(), DataType::INTEGER);
}

TEST(ColumnTest, IsNullableByDefault) {
    Column column("name", DataType::TEXT);

    EXPECT_TRUE(column.isNullable());
}

TEST(ColumnTest, CanBeNonNullable) {
    Column column("id", DataType::INTEGER, false);

    EXPECT_FALSE(column.isNullable());
}

TEST(ColumnTest, RejectsEmptyName) {
    EXPECT_THROW(
        Column("", DataType::INTEGER),
        std::invalid_argument
    );
}

TEST(ColumnTest, RejectsNullType) {
    EXPECT_THROW(
        Column("value", DataType::NULL_TYPE),
        std::invalid_argument
    );
}
