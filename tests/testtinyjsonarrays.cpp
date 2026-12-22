// Licensed to Florent Guelfucci under one or more agreements.
// Florent Guelfucci licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.
#include <gtest/gtest.h>
#define TJ_USE_CHAR 1
#include "../src/TinyJSON.h"
#include "testshelper.h"
#include <vector>

TEST(TJValueArray, MakeSureThatEmptyStringIsKinkOfValueArray) {
  auto json = TinyJSON::TJ::parse("[]");
  ASSERT_NE(nullptr, json);
  ASSERT_NE(nullptr, dynamic_cast<TinyJSON::TJValue*>(json));
  auto jarray = dynamic_cast<TinyJSON::TJValueArray*>(json);
  ASSERT_NE(nullptr, jarray);

  delete json;
}

TEST(TJValueArray, ArrayOpensButNeverCloses) {
  auto json = TinyJSON::TJ::parse("[");
  ASSERT_EQ(nullptr, json);
}

TEST(TJValueArray, ArrayOpensAndHasValuesButNeverCloses) {
  auto json = TinyJSON::TJ::parse(R"([
    "a", "b"
    )");
  ASSERT_EQ(nullptr, json);
}

TEST(TJValueArray, ArrayHasTwoColons) {
  auto json = TinyJSON::TJ::parse("[ 1,2,3,,4,5]");
  ASSERT_EQ(nullptr, json);
}

TEST(TJValueArray, ArrayHasTwoColonsAtTheEnd) {
  auto json = TinyJSON::TJ::parse("[ 1,2,3,,]");
  ASSERT_EQ(nullptr, json);
}

TEST(TJValueArray, EmptyArrayInObject) {
  auto json = TinyJSON::TJ::parse(R"(
{
  "Hello" : []
}
)"
);
  ASSERT_NE(nullptr, json);
  auto jobject = dynamic_cast<TinyJSON::TJValueObject*>(json);
  ASSERT_NE(nullptr, jobject);

  const auto array_of_values = dynamic_cast<const TinyJSON::TJValueArray*>(jobject->try_get_value("Hello"));
  ASSERT_NE(nullptr, array_of_values);
  ASSERT_EQ(0, array_of_values->get_number_of_items());

  delete json;
}

TEST(TJValueArray, ArrayInObjectIsAfterMissingColon) {
  auto json = TinyJSON::TJ::parse(R"(
    {
      "a" [
        42, 12
      ]
    }
    )"
  );
  ASSERT_EQ(nullptr, json);
}

TEST(TJValueArray, EmptyArrayOfNumbersHasNoItems) {
  auto json = TinyJSON::TJ::parse(R"(
[
]
)"
);
  ASSERT_NE(nullptr, json);
  auto array_of_values = dynamic_cast<TinyJSON::TJValueArray*>(json);
  ASSERT_EQ(0, array_of_values->get_number_of_items());
  delete json;
}

TEST(TJValueArray, ArrayOfNumbersHasCorrectNumberOfItems) {
  auto json = TinyJSON::TJ::parse(R"(
[
  12, 13, 14
]
)"
);
  ASSERT_NE(nullptr, json);
  auto array_of_values = dynamic_cast<TinyJSON::TJValueArray*>(json);
  ASSERT_EQ(3, array_of_values->get_number_of_items());
  delete json;
}

TEST(TJValueArray, EmptyArrayInSideArrayHasNoItemsInIt) {
  auto json = TinyJSON::TJ::parse(R"(
    [
      [
      ]
    ]
    )"
  );

  ASSERT_NE(nullptr, json);
  ASSERT_NE(nullptr, dynamic_cast<TinyJSON::TJValue*>(json));

  const auto jarray = dynamic_cast<TinyJSON::TJValueArray*>(json);
  ASSERT_NE(nullptr, jarray);
  ASSERT_EQ(1, jarray->get_number_of_items());

  const auto jarraya = dynamic_cast<const TinyJSON::TJValueArray*>(jarray->at(0));
  ASSERT_NE(nullptr, jarraya);
  ASSERT_EQ(0, jarraya->get_number_of_items());

  delete json;
}

TEST(TJValueArray, CheckThatValueIsArray) {
  auto json = TinyJSON::TJ::parse("[]");
  ASSERT_NE(nullptr, json);

  ASSERT_FALSE(json->is_object());
  ASSERT_TRUE(json->is_array());
  ASSERT_FALSE(json->is_string());
  ASSERT_FALSE(json->is_number());
  ASSERT_FALSE(json->is_true());
  ASSERT_FALSE(json->is_false());
  ASSERT_FALSE(json->is_null());
  delete json;
}

TEST(TJValueArray, TryingToGetAnItemThatDoesNotExitReturnsNull) {
  auto json = TinyJSON::TJ::parse(R"(
[
  12, 13, 14
]
)"
);
  ASSERT_NE(nullptr, json);
  auto array_of_values = dynamic_cast<TinyJSON::TJValueArray*>(json);
  ASSERT_EQ(3, array_of_values->get_number_of_items());

  ASSERT_NE(nullptr, array_of_values->at(0));
  ASSERT_EQ(nullptr, array_of_values->at(3));
  delete json;
}

TEST(TJValueArray, TryingToGetANegativeItemReturnsNull) {
  auto json = TinyJSON::TJ::parse(R"(
[
  12, 13, 14
]
)"
);
  ASSERT_NE(nullptr, json);
  auto array_of_values = dynamic_cast<TinyJSON::TJValueArray*>(json);
  ASSERT_EQ(3, array_of_values->get_number_of_items());

  ASSERT_NE(nullptr, array_of_values->at(0));
  ASSERT_EQ(nullptr, array_of_values->at(-1));
  ASSERT_EQ(nullptr, array_of_values->at(-42));
  delete json;
}

TEST(TJValueArray, ItemsInArrayMustBeSeparatedByCommaNumbers) {
  auto json = TinyJSON::TJ::parse(R"(
[
  12
  13
]
)"
);
  ASSERT_EQ(nullptr, json);
}

TEST(TJValueArray, ItemsInArrayMustBeSeparatedByCommaWithStrings) {
  auto json = TinyJSON::TJ::parse(R"(
[
  "A"
  "B"
]
)"
);
  ASSERT_EQ(nullptr, json);
}

TEST(TJValueArray, ItemsInArrayMustBeSeparatedByCommaWithNumbersAndStrings) {
  auto json = TinyJSON::TJ::parse(R"(
[
  12
  "B"
]
)"
);
  ASSERT_EQ(nullptr, json);
}

TEST(TJValueArray, ArrayHasACommaButThenTheArrayEnds) {
  auto json = TinyJSON::TJ::parse(R"(
[
  12,
  "B",
]
)"
);
  ASSERT_EQ(nullptr, json);
}

TEST(TJValueArray, CreateWithNumbersAndStrings)
{
  auto json = new TinyJSON::TJValueArray();
  json->add_number(42);
  json->add_string("Hello");
  json->add_string("World");

  ASSERT_EQ(3, json->get_number_of_items());

  const auto& text = json->dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ(R"([42,"Hello","World"])", text);

  delete json;
}

TEST(TJValueArray, CreateWithNegativeNumbers) 
{
  auto json = new TinyJSON::TJValueArray();
  json->add_number(42);
  json->add_number(0);
  json->add_number(-42);

  ASSERT_EQ(3, json->get_number_of_items());

  const auto& text = json->dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ(R"([42,0,-42])", text);

  delete json;
}

TEST(TJValueArray, CreateWithBoolean)
{
  auto json = new TinyJSON::TJValueArray();
  json->add_boolean(true);
  json->add_boolean(0);
  json->add_boolean(false);

  ASSERT_EQ(3, json->get_number_of_items());

  const auto& text = json->dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ(R"([true,false,false])", text);

  delete json;
}

TEST(TJValueArray, CreateWithFloats)
{
  auto json = new TinyJSON::TJValueArray();
  // we use long doubles to prevent rounding issues that would make the string not exact...
  std::vector<long double> ldoubles = {
    42.5,
    0.05,
    1.00,//  this is actually a whole number
  };
  for (const auto& d : ldoubles)
  {
    json->add_float(d);
  }

  ASSERT_EQ(3, json->get_number_of_items());

  const auto& text = json->dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, text);

  ExpectJSONNear(text, R"(\[([^,]+),([^,]+),([^,]+)\])", {42.5, 0.05, 1.0});

  delete json;
}

TEST(TJValueArray, CreateWithFloatsAndNegativeNumbers)
{
  // we use long doubles to prevent rounding issues that would make the string not exact...
  std::vector<long double> ldoubles = {
    42.5, 
    0.05, 
    1.00, 
    -1.00, //  this is actually a whole number
    -42.5, 
    -0.05
  };
  auto json = new TinyJSON::TJValueArray();
  for (const auto& d : ldoubles)
  {
    json->add_float(d);
  }

  ASSERT_EQ(6, json->get_number_of_items());

  const auto& text = json->dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, text);

  ExpectJSONNear(text, R"(\[([^,]+),([^,]+),([^,]+),([^,]+),([^,]+),([^,]+)\])", {42.5, 0.05, 1.0, -1.0, -42.5, -0.05});

  delete json;
}

TEST(TJValueArray, AddVectorOfFloats)
{
  std::vector<float> values;
  values.push_back(42.5);
  values.push_back(1.00);
  values.push_back(-1.00); //  this is actually a whole number
  values.push_back(-42.5);

  auto json = new TinyJSON::TJValueArray();
  json->add_floats(values);

  ASSERT_EQ(4, json->get_number_of_items());

  const auto& text = json->dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, text);

  ExpectJSONNear(text, R"(\[([^,]+),([^,]+),([^,]+),([^,]+)\])", {42.5, 1.0, -1.0, -42.5});

  delete json;
}

TEST(TJValueArray, AddVectorOfDoubles)
{
std::vector<double> ldoubles = {
    42.5,
    0.05,
    1.00,
    -1.00, //  this is actually a whole number
    -42.5,
    -0.05
  };

  auto json = new TinyJSON::TJValueArray();
  for (const auto& d : ldoubles)
  {
    json->add_float(d);
  }
  ASSERT_EQ(6, json->get_number_of_items());

  const auto& text = json->dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, text);

  ExpectJSONNear(text, R"(\[([^,]+),([^,]+),([^,]+),([^,]+),([^,]+),([^,]+)\])", {42.5, 0.05, 1.0, -1.0, -42.5, -0.05});

  delete json;
}

TEST(TJValueArray, AddVectorOfLongDoubles)
{
  std::vector<long double> values;
  values.push_back(42.5);
  values.push_back(0.05);
  values.push_back(1.00);
  values.push_back(-1.00); //  this is actually a whole number
  values.push_back(-42.5);
  values.push_back(-0.05);

  auto json = new TinyJSON::TJValueArray();
  json->add_floats(values);

  ASSERT_EQ(6, json->get_number_of_items());

  const auto& text = json->dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, text);

  ExpectJSONNear(text, R"(\[([^,]+),([^,]+),([^,]+),([^,]+),([^,]+),([^,]+)\])", {42.5, 0.05, 1.0, -1.0, -42.5, -0.05});

  delete json;
}

TEST(TJValueArray, AddVectorOfInt)
{
  std::vector<int> values;
  values.push_back(42);
  values.push_back(0);
  values.push_back(-42);

  auto json = new TinyJSON::TJValueArray();
  json->add_numbers(values);

  ASSERT_EQ(3, json->get_number_of_items());

  const auto& text = json->dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ(R"([42,0,-42])", text);

  delete json;
}

TEST(TJValueArray, AddVectorOfLong)
{
  std::vector<long> values;
  values.push_back(42);
  values.push_back(0);
  values.push_back(-42);

  auto json = new TinyJSON::TJValueArray();
  json->add_numbers(values);

  ASSERT_EQ(3, json->get_number_of_items());

  const auto& text = json->dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ(R"([42,0,-42])", text);

  delete json;
}

TEST(TJValueArray, AddVectorOfLongLong)
{
  std::vector<long long> values;
  values.push_back(42);
  values.push_back(0);
  values.push_back(-42);

  auto json = new TinyJSON::TJValueArray();
  json->add_numbers(values);

  ASSERT_EQ(3, json->get_number_of_items());

  const auto& text = json->dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ(R"([42,0,-42])", text);

  delete json;
}

TEST(TJValueArray, AddVectorOfNumberAndGetItAsAVector)
{
  auto json = new TinyJSON::TJValueArray();
  json->add_number(42);
  json->add_number((long long)43);
  json->add_number((unsigned)44);
  json->add_number((long)45);
  json->add_number((signed)46);
  json->add_number((long)47);

  const auto& text = json->dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, text);

  // the order should remain the same as the order of insertion
  // but it could change, if this fails we need to change the way we verify the output
  ASSERT_STREQ(R"([42,43,44,45,46,47])", text);
  delete json;
  }

  TEST(TJValueArray, NumberOfItemsUpdatesOnMutation) {
  auto json = new TinyJSON::TJValueArray();
  ASSERT_EQ(0, json->get_number_of_items());

  json->add_number(1);
  ASSERT_EQ(1, json->get_number_of_items());

  json->add_string("test");
  ASSERT_EQ(2, json->get_number_of_items());

  delete json;
  }

  TEST(TJValueArray, RemoveAtMiddle) {
    auto json = new TinyJSON::TJValueArray();
    json->add_number(1);
    json->add_number(2);
    json->add_number(3);

    ASSERT_EQ(3, json->get_number_of_items());

    json->remove_at(1); // remove '2'

    ASSERT_EQ(2, json->get_number_of_items());
    ASSERT_STREQ(R"([1,3])", json->dump(TinyJSON::formatting::minify));

    delete json;
  }

  TEST(TJValueArray, RemoveAtStart) {
    auto json = new TinyJSON::TJValueArray();
    json->add_number(1);
    json->add_number(2);
    json->add_number(3);

    json->remove_at(0); // remove '1'

    ASSERT_EQ(2, json->get_number_of_items());
    ASSERT_STREQ(R"([2,3])", json->dump(TinyJSON::formatting::minify));

    delete json;
  }

  TEST(TJValueArray, RemoveAtEnd) {
    auto json = new TinyJSON::TJValueArray();
    json->add_number(1);
    json->add_number(2);
    json->add_number(3);

    json->remove_at(2); // remove '3'

    ASSERT_EQ(2, json->get_number_of_items());
    ASSERT_STREQ(R"([1,2])", json->dump(TinyJSON::formatting::minify));

    delete json;
  }

  TEST(TJValueArray, RemoveAtOutOfBounds) {
    auto json = new TinyJSON::TJValueArray();
    json->add_number(1);

    json->remove_at(1); // out of bounds
    ASSERT_EQ(1, json->get_number_of_items());

    json->remove_at(100); // out of bounds
    ASSERT_EQ(1, json->get_number_of_items());

    delete json;
  }

  TEST(TJValueArray, RemoveAtUpdateCachedCount) {
    auto json = new TinyJSON::TJValueArray();
    json->add_number(1);
    json->add_number(2);

    ASSERT_EQ(2, json->get_number_of_items()); // triggers caching

    json->remove_at(0);
    ASSERT_EQ(1, json->get_number_of_items()); // should be updated

    delete json;
  }

  TEST(TJValueArray, RemoveAtIteratorStillWorks) {
    auto json = new TinyJSON::TJValueArray();
    json->add_number(1);
    json->add_number(2);
    json->add_number(3);

    json->remove_at(1); // remove '2'

    int sum = 0;
    for (auto& item : *json) {
      sum += static_cast<int>(item.get_number<long long>());
    }

    ASSERT_EQ(4, sum); // 1 + 3

    delete json;
  }

TEST(TJValueArray, OperatorBracketAccess)
{
  auto json = TinyJSON::TJ::parse(R"([1, 2, 3])");
  ASSERT_NE(nullptr, json);

  // operator[] on array should return null (it is for object keys)
  ASSERT_TRUE((*json)["any_key"].is_null());

  delete json;
}

static std::string get_numbers_exception_message(const char* source, const bool as_floats)
{
  TinyJSON::parse_options options = {};
  options.specification = TinyJSON::parse_options::json5_1_0_0;
  options.throw_exception = true;
  auto* json = TinyJSON::TJ::parse(source, options);
  if (nullptr == json)
  {
    return "<parse failed>";
  }
  auto* array = dynamic_cast<TinyJSON::TJValueArray*>(json);
  std::string message = "<no exception>";
  try
  {
    if (as_floats)
    {
      array->get_floats();
    }
    else
    {
      array->get_numbers();
    }
  }
  catch (const TinyJSON::TJParseException& ex)
  {
    message = ex.what();
  }
  delete json;
  return message;
}

TEST(TJValueArray, GetNumbersErrorIncludesTheStringValueAndIndex)
{
  ASSERT_EQ(
    "One or more values in the array is not a number! The value \"xyz\" at index 2 could not be converted to a number.",
    get_numbers_exception_message(R"([1, 2, "xyz", 4])", false));
}

TEST(TJValueArray, GetFloatsErrorIncludesTheStringValueAndIndex)
{
  ASSERT_EQ(
    "One or more values in the array is not a number! The value \"xyz\" at index 1 could not be converted to a number.",
    get_numbers_exception_message(R"([1.5, "xyz", 4.5])", true));
}

TEST(TJValueArray, GetNumbersErrorIncludesTheBooleanValue)
{
  ASSERT_EQ(
    "One or more values in the array is not a number! The value true at index 0 could not be converted to a number.",
    get_numbers_exception_message(R"([true, 1])", false));
}

TEST(TJValueArray, GetFloatsErrorIncludesTheNullValue)
{
  ASSERT_EQ(
    "One or more values in the array is not a number! The value null at index 1 could not be converted to a number.",
    get_numbers_exception_message(R"([1.5, null])", true));
}

TEST(TJValueArray, GetNumbersErrorIncludesTheEmptyArrayValue)
{
  ASSERT_EQ(
    "One or more values in the array is not a number! The value [] at index 1 could not be converted to a number.",
    get_numbers_exception_message(R"([1, []])", false));
}

TEST(TJValueArray, GetNumbersErrorIndexDoesNotCountComments)
{
  ASSERT_EQ(
    "One or more values in the array is not a number! The value \"xyz\" at index 1 could not be converted to a number.",
    get_numbers_exception_message("[\n  1,\n  // a comment\n  /* another comment */\n  \"xyz\"\n]", false));
}

TEST(TJValueArray, GetNumbersErrorTruncatesLongValues)
{
  ASSERT_EQ(
    "One or more values in the array is not a number! The value {\"key\":\"a very long value that w... at index 1 could not be converted to a number.",
    get_numbers_exception_message(R"([1, {"key": "a very long value that will not fit in the message"}])", false));
}

TEST(TJValueArray, GetNumbersErrorDoesNotTruncateValuesThatFitExactly)
{
  // the string with its quotes is exactly 32 characters.
  ASSERT_EQ(
    "One or more values in the array is not a number! The value \"123456789012345678901234567890\" at index 0 could not be converted to a number.",
    get_numbers_exception_message(R"(["123456789012345678901234567890"])", false));
}

TEST(TJValueArray, GetNumbersErrorReplacesNonAsciiCharacters)
{
  ASSERT_EQ(
    "One or more values in the array is not a number! The value \"caf??\" at index 0 could not be converted to a number.",
    get_numbers_exception_message("[\"caf\xC3\xA9\"]", false));
}

TEST(TJValueArray, GetNumbersErrorDoesNotThrowWhenExceptionsAreDisabled)
{
  TinyJSON::parse_options options = {};
  options.throw_exception = false;
  auto* json = TinyJSON::TJ::parse(R"([1, "xyz", 3])", options);
  ASSERT_NE(nullptr, json);
  auto* array = dynamic_cast<TinyJSON::TJValueArray*>(json);
  ASSERT_NE(nullptr, array);
  const auto numbers = array->get_numbers();
  ASSERT_EQ(2u, numbers.size());
  EXPECT_EQ(1, numbers[0]);
  EXPECT_EQ(3, numbers[1]);
  delete json;
}

TEST(TJValueArray, AddMovedArrayIsNotCopied)
{
  TinyJSON::TJValueArray tags;
  tags.add_string("a");
  tags.add_string("b");
  const auto* first_tag = tags.at(0);

  TinyJSON::TJValueArray root;
  root.add(std::move(tags));
  ASSERT_EQ(1u, root.get_number_of_items());
  ASSERT_TRUE(root.at(0)->is_array());
  const auto* moved = static_cast<const TinyJSON::TJValueArray*>(root.at(0));
  ASSERT_EQ(2u, moved->get_number_of_items());
  ASSERT_EQ(first_tag, moved->at(0));
  ASSERT_STREQ("[[\"a\",\"b\"]]", root.dump(TinyJSON::formatting::minify));

  ASSERT_EQ(0u, tags.get_number_of_items());
  ASSERT_EQ(nullptr, tags.at(0));
  ASSERT_STREQ("[]", tags.dump(TinyJSON::formatting::minify));
  tags.add_string("c");
  ASSERT_STREQ("[\"c\"]", tags.dump(TinyJSON::formatting::minify));
  ASSERT_STREQ("[[\"a\",\"b\"]]", root.dump(TinyJSON::formatting::minify));
}

TEST(TJValueArray, AddMovedObjectIsNotCopied)
{
  TinyJSON::TJValueArray tags;
  tags.add_string("x");
  TinyJSON::TJValueObject record;
  record.set_number("id", 1);
  record.set("tags", std::move(tags));
  const auto* id = record.at(0);

  TinyJSON::TJValueArray root;
  root.add(std::move(record));
  root.add(std::move(record));
  ASSERT_EQ(2u, root.get_number_of_items());
  const auto* moved = static_cast<const TinyJSON::TJValueObject*>(root.at(0));
  ASSERT_EQ(id, moved->at(0));
  ASSERT_STREQ("[{\"id\":1,\"tags\":[\"x\"]},{}]", root.dump(TinyJSON::formatting::minify));
  ASSERT_EQ(0u, record.get_number_of_items());
}

TEST(TJValueArray, AddMovedValuesOfEveryType)
{
  TinyJSON::TJValueArray root;
  TinyJSON::TJValueString text("hello");
  root.add(std::move(text));
  root.add(TinyJSON::TJValueBoolean(true));
  root.add(TinyJSON::TJValueNull());
  root.add(TinyJSON::TJValueNumberInt(42));
  root.add(TinyJSON::TJValueNumberFloat(12.5L));
  std::unique_ptr<TinyJSON::TJValue> exponent(TinyJSON::TJ::parse("1.5e+20"));
  ASSERT_NE(nullptr, exponent);
  root.add(std::move(*exponent));
  ASSERT_STREQ("[\"hello\",true,null,42,12.5,1.5e+20]", root.dump(TinyJSON::formatting::minify));
  ASSERT_EQ(6u, root.get_number_of_items());

  ASSERT_STREQ("\"\"", text.dump(TinyJSON::formatting::minify));
}

TEST(TJValueArray, AddMovedCommentIsNotAnItem)
{
  TinyJSON::TJValueArray root;
  root.add_number(1);
  root.add(TinyJSON::TJValueComment("/*a*/"));
  root.add_number(2);
  ASSERT_EQ(2u, root.get_number_of_items());
  ASSERT_EQ(3u, root.get_number_of_elements());
  ASSERT_EQ(2, root.at(1)->get_number());
}

TEST(TJValueArray, AddMovedValueKeepsTheCopyVersion)
{
  TinyJSON::TJValueArray tags;
  tags.add_string("a");
  TinyJSON::TJValueArray root;
  root.add(&tags);
  ASSERT_EQ(1u, tags.get_number_of_items());
  ASSERT_NE(tags.at(0), static_cast<const TinyJSON::TJValueArray*>(root.at(0))->at(0));
  ASSERT_STREQ("[[\"a\"]]", root.dump(TinyJSON::formatting::minify));
}

TEST(TJValueArray, AddMovedSelfWrapsPreviousContents)
{
  TinyJSON::TJValueArray root;
  root.add_number(1);
  root.add_number(2);
  root.add(std::move(root));
  ASSERT_EQ(1u, root.get_number_of_items());
  ASSERT_STREQ("[[1,2]]", root.dump(TinyJSON::formatting::minify));
}

TEST(TJValueArray, AddMovedArrayWithCommentsPreservesIndexedAccess)
{
  TinyJSON::TJValueArray inner;
  inner.add(TinyJSON::TJValueComment("/*a*/"));
  inner.add_number(10);
  inner.add(TinyJSON::TJValueComment("/*b*/"));
  inner.add_number(20);
  ASSERT_EQ(20, inner.at(1)->get_number());

  TinyJSON::TJValueArray root;
  root.add(std::move(inner));
  ASSERT_EQ(0u, inner.get_number_of_items());
  const auto* moved = static_cast<const TinyJSON::TJValueArray*>(root.at(0));
  ASSERT_EQ(2u, moved->get_number_of_items());
  ASSERT_EQ(10, moved->at(0)->get_number());
  ASSERT_EQ(20, moved->at(1)->get_number());
}
