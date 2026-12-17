#include "db/types/value.h"

#include <gtest/gtest.h>

#include <cstdint>
#include <string>
#include <variant>

using db::DataType;
using db::Value;

TEST(ValueTest, DefaultValueIsNull) {
    Value value;

    EXPECT_TRUE(value.isNull());
    EXPECT_EQ(value.type(), DataType::NULL_TYPE);
}

TEST(ValueTest, StoresInteger) {
    Value value(42);

    EXPECT_EQ(value.type(), DataType::INTEGER);
    EXPECT_EQ(value.asInteger(), 42);
}

TEST(ValueTest, StoresDouble) {
    Value value(45.75);

    EXPECT_EQ(value.type(), DataType::DOUBLE);
    EXPECT_DOUBLE_EQ(value.asDouble(), 45.75);
}

TEST(ValueTest, StoresBoolean) {
    Value value(true);

    EXPECT_EQ(value.type(), DataType::BOOLEAN);
    EXPECT_TRUE(value.asBoolean());
}

TEST(ValueTest, StoresText) {
    Value value(std::string("EuropaDB"));

    EXPECT_EQ(value.type(), DataType::TEXT);
    EXPECT_EQ(value.asText(), "EuropaDB");
}

TEST(ValueTest, StoresEmptyText) {
    Value value(std::string(""));

    EXPECT_EQ(value.type(), DataType::TEXT);
    EXPECT_TRUE(value.asText().empty());
}

TEST(ValueTest, AllowsNullAndEmptyTextToBeDifferent) {
    Value nullValue;
    Value emptyText(std::string(""));

    EXPECT_TRUE(nullValue.isNull());
    EXPECT_FALSE(emptyText.isNull());
    EXPECT_NE(nullValue, emptyText);
}

TEST(ValueTest, ThrowsOnIncorrectTypeAccess) {
    Value value(42);

    EXPECT_THROW(value.asDouble(), std::bad_variant_access);
    EXPECT_THROW(value.asText(), std::bad_variant_access);
    EXPECT_THROW(value.asBoolean(), std::bad_variant_access);
}

TEST(ValueTest, ComparesEqualValues) {
    Value first(42);
    Value second(42);

    EXPECT_EQ(first, second);
}

TEST(ValueTest, ComparesDifferentValues) {
    Value first(42);
    Value second(50);

    EXPECT_NE(first, second);
}

TEST(ValueTest, DifferentTypesAreNotEqual) {
    Value integerValue(42);
    Value doubleValue(42.0);

    EXPECT_NE(integerValue, doubleValue);
}

TEST(ValueTest, NullValuesAreEqual) {
    Value first;
    Value second;

    EXPECT_EQ(first, second);
}
