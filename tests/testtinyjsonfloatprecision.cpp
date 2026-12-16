// Licensed to Florent Guelfucci under one or more agreements.
// Florent Guelfucci licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.
#include <gtest/gtest.h>
#include <string>
#define TJ_USE_CHAR 1
#include "../src/TinyJSON.h"

namespace
{
  std::string dump_float(long double value)
  {
    TinyJSON::TJValueObject object;
    object.set_float("a", value);
    return std::string(object.dump(TinyJSON::formatting::minify));
  }

  long double write_and_parse(long double value)
  {
    const auto text = dump_float(value);
    auto json = TinyJSON::TJ::parse(text.c_str());
    EXPECT_NE(nullptr, json);
    if (json == nullptr)
    {
      return 0.0L;
    }
    const auto result = static_cast<TinyJSON::TJValueObject*>(json)->get_float("a");
    delete json;
    return result;
  }
}

TEST(TestFloatPrecision, TheLastDigitIsNotTruncated)
{
  ASSERT_EQ(std::string(R"({"a":6.231})"), dump_float(6.231));
  ASSERT_EQ(std::string(R"({"a":6.398})"), dump_float(6.398));
}

TEST(TestFloatPrecision, NegativeNumbersAreNotTruncated)
{
  ASSERT_EQ(std::string(R"({"a":-6.231})"), dump_float(-6.231));
}

TEST(TestFloatPrecision, NoTrailingZerosAreAdded)
{
  ASSERT_EQ(std::string(R"({"a":0.054157})"), dump_float(0.054157));
  ASSERT_EQ(std::string(R"({"a":123456.789})"), dump_float(123456.789));
  ASSERT_EQ(std::string(R"({"a":213.3530168569124})"), dump_float(213.3530168569124));
}

TEST(TestFloatPrecision, LeadingZerosOfTheFractionAreKept)
{
  ASSERT_EQ(std::string(R"({"a":0.0001})"), dump_float(0.0001));
  ASSERT_EQ(std::string(R"({"a":0.0000001})"), dump_float(0.0000001));
}

TEST(TestFloatPrecision, WholeNumbersAreWrittenAsIntegers)
{
  ASSERT_EQ(std::string(R"({"a":14117})"), dump_float(14117.0));
  ASSERT_EQ(std::string(R"({"a":-42})"), dump_float(-42.0));
  ASSERT_EQ(std::string(R"({"a":0})"), dump_float(0.0));
}

TEST(TestFloatPrecision, ValuesSurviveAWriteAndParse)
{
  const long double values[] = { 6.231, 6.398, 0.8606, 170.804, 0.054157, 0.6419850055874997, -55.72599644158768, 0.1, 0.3, 9.123456789012345, 1.0000000000000002 };
  for (const auto value : values)
  {
    ASSERT_DOUBLE_EQ(static_cast<double>(value), static_cast<double>(write_and_parse(value)));
  }
}

TEST(TestFloatPrecision, FloatConstructorIsNotTruncated)
{
  auto json = new TinyJSON::TJValueNumberFloat(6.231L);
  ASSERT_NE(nullptr, json);
  ASSERT_EQ(std::string("6.231"), std::string(json->dump(TinyJSON::formatting::minify)));
  ASSERT_DOUBLE_EQ(6.231, static_cast<double>(json->get_float()));
  delete json;

  auto negative_json = new TinyJSON::TJValueNumberFloat(-6.231L);
  ASSERT_NE(nullptr, negative_json);
  ASSERT_EQ(std::string("-6.231"), std::string(negative_json->dump(TinyJSON::formatting::minify)));
  ASSERT_DOUBLE_EQ(-6.231, static_cast<double>(negative_json->get_float()));
  delete negative_json;
}

TEST(TestFloatPrecision, ArrayFloatIsNotTruncated)
{
  TinyJSON::TJValueArray array;
  array.add_float(6.231);
  array.add_float(-6.231);
  ASSERT_EQ(std::string("[6.231,-6.231]"), std::string(array.dump(TinyJSON::formatting::minify)));
}

TEST(TestFloatPrecision, NearWholeNumberPreservesPrecision)
{
  ASSERT_EQ(std::string(R"({"a":5.999999999999999})"), dump_float(5.999999999999999));
  ASSERT_EQ(std::string(R"({"a":-5.999999999999999})"), dump_float(-5.999999999999999));
  ASSERT_EQ(std::string(R"({"a":1.0000000000000002})"), dump_float(1.0000000000000002));
}
