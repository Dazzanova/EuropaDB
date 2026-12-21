#include "db/types/schema.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <vector>

using db::Column;
using db::DataType;
using db::Row;
using db::Schema;
using db::Value;

TEST(SchemaTest, StoresColumnsInOrder) {
    Schema schema(std::vector<Column>{
        Column("id", DataType::INTEGER),
        Column("name", DataType::TEXT)
    });

    ASSERT_EQ(schema.size(), 2);
    EXPECT_EQ(schema.at(0).name(), "id");
    EXPECT_EQ(schema.at(1).name(), "name");
}

TEST(SchemaTest, ValidatesMatchingRow) {
    Schema schema(std::vector<Column>{
        Column("id", DataType::INTEGER, false),
        Column("name", DataType::TEXT)
    });
    Row row(std::vector<Value>{Value(7), Value(std::string("EuropaDB"))});

    EXPECT_NO_THROW(schema.validateRow(row));
}

TEST(SchemaTest, RejectsWrongNumberOfValues) {
    Schema schema(std::vector<Column>{
        Column("id", DataType::INTEGER),
        Column("name", DataType::TEXT)
    });
    Row row(std::vector<Value>{Value(7)});

    EXPECT_THROW(schema.validateRow(row), std::invalid_argument);
}

TEST(SchemaTest, RejectsMismatchedValueType) {
    Schema schema(std::vector<Column>{Column("id", DataType::INTEGER)});
    Row row(std::vector<Value>{Value(7.5)});

    EXPECT_THROW(schema.validateRow(row), std::invalid_argument);
}

TEST(SchemaTest, RejectsNullForNonNullableColumn) {
    Schema schema(std::vector<Column>{Column("id", DataType::INTEGER, false)});
    Row row(std::vector<Value>{Value()});

    EXPECT_THROW(schema.validateRow(row), std::invalid_argument);
}

TEST(SchemaTest, AllowsNullForNullableColumn) {
    Schema schema(std::vector<Column>{Column("name", DataType::TEXT)});
    Row row(std::vector<Value>{Value()});

    EXPECT_NO_THROW(schema.validateRow(row));
}

TEST(SchemaTest, ThrowsForInvalidColumnIndex) {
    Schema schema(std::vector<Column>{Column("id", DataType::INTEGER)});

    EXPECT_THROW(schema.at(1), std::out_of_range);
}

TEST(SchemaTest, RejectsEmptyColumnList) {
    EXPECT_THROW(Schema(std::vector<Column>{}), std::invalid_argument);
}

TEST(SchemaTest, RejectsDuplicateColumnNames) {
    EXPECT_THROW(
        Schema(std::vector<Column>{
            Column("id", DataType::INTEGER),
            Column("id", DataType::TEXT)
        }),
        std::invalid_argument
    );
}
