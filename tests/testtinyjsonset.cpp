// Licensed to Florent Guelfucci under one or more agreements.
// Florent Guelfucci licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.
#include <gtest/gtest.h>
#include "../src/TinyJSON.h"

TEST(TestSet, GenericSetInt) {
  TinyJSON::TJValueObject obj;
  obj.set(TJCHARPREFIX("key"), 42);
  ASSERT_EQ(42, obj.get<int>(TJCHARPREFIX("key")));
}

TEST(TestSet, GenericSetLongLong) {
  TinyJSON::TJValueObject obj;
  long long val = 1234567890123LL;
  obj.set(TJCHARPREFIX("key"), val);
  ASSERT_EQ(val, obj.get<long long>(TJCHARPREFIX("key")));
}

TEST(TestSet, GenericSetFloat) {
  TinyJSON::TJValueObject obj;
  obj.set(TJCHARPREFIX("key"), 3.14f);
  ASSERT_NEAR(3.14, obj.get<float>(TJCHARPREFIX("key")), 0.001);
}

TEST(TestSet, GenericSetDouble) {
  TinyJSON::TJValueObject obj;
  obj.set(TJCHARPREFIX("key"), 2.71828);
  ASSERT_NEAR(2.71828, obj.get<double>(TJCHARPREFIX("key")), 0.00001);
}

TEST(TestSet, GenericSetBool) {
  TinyJSON::TJValueObject obj;
  obj.set(TJCHARPREFIX("key"), true);
  ASSERT_TRUE(obj.get<bool>(TJCHARPREFIX("key")));
  obj.set(TJCHARPREFIX("key"), false);
  ASSERT_FALSE(obj.get<bool>(TJCHARPREFIX("key")));
}

TEST(TestSet, GenericSetString) {
  TinyJSON::TJValueObject obj;
  obj.set(TJCHARPREFIX("key"), TJCHARPREFIX("value"));
  ASSERT_STREQ(TJCHARPREFIX("value"), obj.get<const TJCHAR*>(TJCHARPREFIX("key")));
}

#if TJ_INCLUDE_STD_STRING == 1
TEST(TestSet, GenericSetStdString) {
  TinyJSON::TJValueObject obj;
  std::string value = "std_value";
  obj.set(TJCHARPREFIX("key"), value);
  ASSERT_STREQ(TJCHARPREFIX("std_value"), obj.get<const TJCHAR*>(TJCHARPREFIX("key")));
}

TEST(TestSet, SetWithStdStringKey) {
  TinyJSON::TJValueObject obj;
  std::string key = "std_key";
  obj.set(key, 123);
  ASSERT_EQ(123, obj.get<int>(TJCHARPREFIX("std_key")));
}
#endif

TEST(TestSet, GenericSetVector) {
  TinyJSON::TJValueObject obj;
  std::vector<int> vec = {1, 2, 3};
  obj.set(TJCHARPREFIX("key"), vec);
  auto result = obj.get<std::vector<int>>(TJCHARPREFIX("key"));
  ASSERT_EQ(3, result.size());
  ASSERT_EQ(1, result[0]);
  ASSERT_EQ(2, result[1]);
  ASSERT_EQ(3, result[2]);
}

TEST(TestSet, GenericSetVectorFloat) {
  TinyJSON::TJValueObject obj;
  std::vector<float> vec = {1.1f, 2.2f};
  obj.set(TJCHARPREFIX("key"), vec);
  auto result = obj.get<std::vector<float>>(TJCHARPREFIX("key"));
  ASSERT_EQ(2, result.size());
  ASSERT_NEAR(1.1, result[0], 0.001);
  ASSERT_NEAR(2.2, result[1], 0.001);
}

TEST(TestSet, OperatorBracketAccess)
{
  TinyJSON::TJValueObject obj;
  obj.set("a", 42);
  
  ASSERT_EQ(42, obj["a"].as<int>());
  ASSERT_TRUE(obj["b"].is_null());
}

TEST(TestSet, SetMovedArrayIsNotCopied)
{
  TinyJSON::TJValueArray tags;
  tags.add_string(TJCHARPREFIX("a"));
  tags.add_string(TJCHARPREFIX("b"));
  const auto* first_tag = tags.at(0);

  TinyJSON::TJValueObject record;
  record.set(TJCHARPREFIX("tags"), std::move(tags));
  ASSERT_EQ(1u, record.get_number_of_items());
  const auto* moved = static_cast<const TinyJSON::TJValueArray*>(record.at(0)->value());
  ASSERT_EQ(first_tag, moved->at(0));
  ASSERT_STREQ(TJCHARPREFIX("{\"tags\":[\"a\",\"b\"]}"), record.dump(TinyJSON::formatting::minify));

  ASSERT_EQ(0u, tags.get_number_of_items());
  tags.add_string(TJCHARPREFIX("c"));
  ASSERT_STREQ(TJCHARPREFIX("[\"c\"]"), tags.dump(TinyJSON::formatting::minify));
  ASSERT_STREQ(TJCHARPREFIX("{\"tags\":[\"a\",\"b\"]}"), record.dump(TinyJSON::formatting::minify));
}

TEST(TestSet, SetMovedObjectIsNotCopied)
{
  TinyJSON::TJValueObject inner;
  inner.set_number(TJCHARPREFIX("id"), 1);
  const auto* id = inner.at(0);

  TinyJSON::TJValueObject outer;
  outer.set(TJCHARPREFIX("inner"), std::move(inner));
  const auto* moved = static_cast<const TinyJSON::TJValueObject*>(outer.at(0)->value());
  ASSERT_EQ(id, moved->at(0));
  ASSERT_EQ(0u, inner.get_number_of_items());
  ASSERT_STREQ(TJCHARPREFIX("{\"inner\":{\"id\":1}}"), outer.dump(TinyJSON::formatting::minify));
}

TEST(TestSet, SetMovedValueReplacesAnExistingKey)
{
  TinyJSON::TJValueObject object;
  object.set_number(TJCHARPREFIX("a"), 1);
  object.set_number(TJCHARPREFIX("b"), 2);
  object.set(TJCHARPREFIX("a"), TinyJSON::TJValueString(TJCHARPREFIX("one")));
  ASSERT_EQ(2u, object.get_number_of_items());
  ASSERT_STREQ(TJCHARPREFIX("{\"a\":\"one\",\"b\":2}"), object.dump(TinyJSON::formatting::minify));

  object.set(TJCHARPREFIX("c"), TinyJSON::TJValueComment(TJCHARPREFIX("/*c*/")));
  ASSERT_EQ(2u, object.get_number_of_items());
  ASSERT_EQ(3u, object.get_number_of_elements());
  ASSERT_STREQ(TJCHARPREFIX("b"), object.at(1)->name());
}

TEST(TestSet, SetLvalueStillCopies)
{
  TinyJSON::TJValueArray tags;
  tags.add_string(TJCHARPREFIX("a"));
  TinyJSON::TJValueObject record;
  record.set(TJCHARPREFIX("tags"), tags);
  record.set(TJCHARPREFIX("tags2"), &tags);
  ASSERT_EQ(1u, tags.get_number_of_items());
  ASSERT_STREQ(TJCHARPREFIX("{\"tags\":[\"a\"],\"tags2\":[\"a\"]}"), record.dump(TinyJSON::formatting::minify));
}

TEST(TestSet, BuildNestedDocumentByMoving)
{
  TinyJSON::TJValueArray root;
  for (int i = 0; i < 3; ++i)
  {
    TinyJSON::TJValueArray tags;
    tags.add_string(TJCHARPREFIX("x"));
    TinyJSON::TJValueObject record;
    record.set_number(TJCHARPREFIX("id"), i);
    record.set(TJCHARPREFIX("tags"), std::move(tags));
    root.add(std::move(record));
  }
  ASSERT_STREQ(TJCHARPREFIX("[{\"id\":0,\"tags\":[\"x\"]},{\"id\":1,\"tags\":[\"x\"]},{\"id\":2,\"tags\":[\"x\"]}]"), root.dump(TinyJSON::formatting::minify));
}

TEST(TestSet, SetMovedValuesOfEveryType)
{
  TinyJSON::TJValueObject object;
  TinyJSON::TJValueString text(TJCHARPREFIX("hello"));
  object.set(TJCHARPREFIX("s"), std::move(text));
  object.set(TJCHARPREFIX("b"), TinyJSON::TJValueBoolean(true));
  object.set(TJCHARPREFIX("n"), TinyJSON::TJValueNull());
  object.set(TJCHARPREFIX("i"), TinyJSON::TJValueNumberInt(42));
  object.set(TJCHARPREFIX("f"), TinyJSON::TJValueNumberFloat(12.5L));
  std::unique_ptr<TinyJSON::TJValue> exponent(TinyJSON::TJ::parse(TJCHARPREFIX("1.5e+20")));
  ASSERT_NE(nullptr, exponent);
  object.set(TJCHARPREFIX("e"), std::move(*exponent));
  ASSERT_STREQ(TJCHARPREFIX("{\"s\":\"hello\",\"b\":true,\"n\":null,\"i\":42,\"f\":12.5,\"e\":1.5e+20}"), object.dump(TinyJSON::formatting::minify));
  ASSERT_STREQ(TJCHARPREFIX("\"\""), text.dump(TinyJSON::formatting::minify));
}

TEST(TestSet, SetConstLvalueStillCopies)
{
  TinyJSON::TJValueArray kept;
  kept.add_string(TJCHARPREFIX("b"));
  const TinyJSON::TJValueArray const_array(kept);

  TinyJSON::TJValueObject object;
  object.set(TJCHARPREFIX("const_moved"), std::move(const_array));
  ASSERT_EQ(1u, const_array.get_number_of_items());
  ASSERT_STREQ(TJCHARPREFIX("{\"const_moved\":[\"b\"]}"), object.dump(TinyJSON::formatting::minify));
}

#if TJ_INCLUDE_STD_STRING == 1
TEST(TestSet, SetMovedWithStdStringKey)
{
  TinyJSON::TJValueArray tags;
  tags.add_string(TJCHARPREFIX("a"));
  const auto* first_tag = tags.at(0);

  TinyJSON::TJValueObject object;
  const std::string key_moved = "moved";
  object.set(key_moved, std::move(tags));
  ASSERT_EQ(0u, tags.get_number_of_items());
  ASSERT_EQ(first_tag, static_cast<const TinyJSON::TJValueArray*>(object.at(0)->value())->at(0));

  TinyJSON::TJValueArray kept;
  kept.add_string(TJCHARPREFIX("b"));
  const std::string key_copy = "copy";
  const std::string key_ptr = "ptr";
  object.set(key_copy, kept);
  object.set(key_ptr, &kept);
  ASSERT_EQ(1u, kept.get_number_of_items());
  ASSERT_STREQ(TJCHARPREFIX("{\"moved\":[\"a\"],\"copy\":[\"b\"],\"ptr\":[\"b\"]}"), object.dump(TinyJSON::formatting::minify));
}
#endif

TEST(TestSet, SetMovedSelfWrapsPreviousContents)
{
  TinyJSON::TJValueObject object;
  object.set_number(TJCHARPREFIX("id"), 1);
  object.set(TJCHARPREFIX("self"), std::move(object));
  ASSERT_EQ(1u, object.get_number_of_items());
  ASSERT_STREQ(TJCHARPREFIX("{\"self\":{\"id\":1}}"), object.dump(TinyJSON::formatting::minify));
}
