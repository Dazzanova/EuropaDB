#include "db/types/row.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <vector>

using db::Row;
using db::Value;

TEST(RowTest, DefaultRowIsEmpty) {
    Row row;

    EXPECT_TRUE(row.empty());
    EXPECT_EQ(row.size(), 0);
}

TEST(RowTest, StoresValues) {
    Row row(std::vector<Value>{
        Value(101),
        Value(std::string("Daz")),
        Value(true)
    });

    EXPECT_EQ(row.size(), 3);
    EXPECT_FALSE(row.empty());
}

TEST(RowTest, AccessesValuesByIndex) {
    Row row(std::vector<Value>{
        Value(101),
        Value(std::string("Daz"))
    });

    EXPECT_EQ(row.at(0).asInteger(), 101);
    EXPECT_EQ(row.at(1).asText(), "Daz");
}

TEST(RowTest, AllowsModifyingValues) {
    Row row(std::vector<Value>{Value(10)});

    row.at(0) = Value(20);

    EXPECT_EQ(row.at(0).asInteger(), 20);
}

TEST(RowTest, ThrowsForInvalidIndex) {
    Row row(std::vector<Value>{Value(10)});

    EXPECT_THROW(row.at(1), std::out_of_range);
}

TEST(RowTest, CanStoreNullValues) {
    Row row(std::vector<Value>{
        Value(),
        Value(42)
    });

    EXPECT_TRUE(row.at(0).isNull());
    EXPECT_EQ(row.at(1).asInteger(), 42);
}
