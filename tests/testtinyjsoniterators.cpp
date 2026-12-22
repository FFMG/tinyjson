// Licensed to Florent Guelfucci under one or more agreements.
// Florent Guelfucci licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.
#include <gtest/gtest.h>
#define TJ_USE_CHAR 1
#include "../src/TinyJSON.h"
#include <chrono>
#include <memory>
#include <string>
#include <vector>

TEST(TJValueIterators, EmptyArray) 
{
  auto json = TinyJSON::TJ::parse("[]");
  ASSERT_NE(nullptr, json);

  for (auto& a : *json)
  {
    FAIL() << "This path should not be called as there is no data in the array!";
  }
  delete json;
}

TEST(TJValueIterators, EmptyObject)
{
  auto json = TinyJSON::TJ::parse("{}");
  ASSERT_NE(nullptr, json);

  for (auto& a : *json)
  {
    FAIL() << "This path should not be called as there is no data in the object!";
  }
  delete json;
}

TEST(TJValueIterators, ConstEmptyArray)
{
  auto json = TinyJSON::TJ::parse("[]");
  ASSERT_NE(nullptr, json);

  for (auto& a : *json)
  {
    FAIL() << "This path should not be called as there is no data in the array!";
  }
  delete json;
}

TEST(TJValueIterators, ConstEmptyObject)
{
  auto json = TinyJSON::TJ::parse("{}");
  ASSERT_NE(nullptr, json);

  for (auto& a : *json)
  {
    FAIL() << "This path should not be called as there is no data in the object!";
  }
  delete json;
}

TEST(TJValueIterators, IterateArray)
{
  auto json = TinyJSON::TJ::parse("[1,2,3]");
  ASSERT_NE(nullptr, json);

  std::vector<int> check = { 1,2,3 };
  int index = 0;

  for (auto& a : *json)
  {
    ASSERT_EQ(check[index++], a.get_number<int>());
  }
  delete json;
}

TEST(TJValueIterators, ConstIterateArray)
{
  auto json = TinyJSON::TJ::parse("[1,2,3]");
  ASSERT_NE(nullptr, json);

  std::vector<int> check = { 1,2,3 };
  int index = 0;

  for (auto& a : *json)
  {
    ASSERT_EQ(check[index++], a.get_number<int>());
  }
  ASSERT_EQ(check.size(), index);
  delete json;
}

TEST(TJValueIterators, IterateObject)
{
  auto json = TinyJSON::TJ::parse("{\"a\": 1,\"b\":2,\"c\":3}");
  ASSERT_NE(nullptr, json);

  std::vector<int> check = { 1,2,3 };
  int index = 0;

  for (auto& a : *json)
  {
    ASSERT_EQ(check[index++], a.get_number<int>());
  }
  ASSERT_EQ(check.size(), index);
  delete json;
}

TEST(TJValueIterators, IterateObjectWithRepeatValues)
{
  // 'a' is repeated.
  auto json = TinyJSON::TJ::parse("{\"a\": 1,\"a\":2,\"a\":3}");
  ASSERT_NE(nullptr, json);

  std::vector<int> check = { 3 };
  int index = 0;

  for (auto& a : *json)
  {
    ASSERT_EQ(check[index++], a.get_number<int>());
  }
  ASSERT_EQ(check.size(), index);
  delete json;
}

TEST(TJValueIterators, ConstIterateObject)
{
  auto json = TinyJSON::TJ::parse("{\"a\": 1,\"b\":2,\"c\":3}");
  ASSERT_NE(nullptr, json);

  std::vector<int> check = { 1,2,3 };
  int index = 0;

  for (const auto& a : *json)
  {
    ASSERT_EQ(check[index++], a.get_number<int>());
  }
  ASSERT_EQ(check.size(), index);
  delete json;
}

TEST(TJValueIterators, IterateANumber)
{
  auto json = TinyJSON::TJ::parse("1");
  ASSERT_NE(nullptr, json);
  int index = 0;

  for (auto& a : *json)
  {
    ASSERT_EQ(1, a.get_number<int>());
    ++index;
  }
  ASSERT_EQ(1, index);
  delete json;
}

TEST(TJValueIterators, IterateAFloat)
{
  auto json = TinyJSON::TJ::parse("2.5");
  ASSERT_NE(nullptr, json);
  int index = 0;

  for (auto& a : *json)
  {
    ASSERT_EQ(2.5, a.get_float<double>());
    ++index;
  }
  ASSERT_EQ(1, index);
  delete json;
}

TEST(TJValueIterators, IterateAString)
{
  auto json = TinyJSON::TJ::parse("\"Hello\"");
  ASSERT_NE(nullptr, json);
  int index = 0;

  for (auto& a : *json)
  {
    ASSERT_STREQ("Hello", a.get_string());
    ++index;
  }
  ASSERT_EQ(1, index);
  delete json;
}

namespace
{
  std::vector<long long> iterate_numbers(const TinyJSON::TJValue& json)
  {
    std::vector<long long> numbers;
    for (const auto& value : json)
    {
      numbers.push_back(value.get_number());
    }
    return numbers;
  }

  double seconds_since(const std::chrono::steady_clock::time_point& start)
  {
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
  }

  const int large_number_of_items = 200000;
  const double maximum_seconds = 5.0;
}

TEST(TJValueIterators, IterateArraySkipsComments)
{
  std::unique_ptr<TinyJSON::TJValue> json(TinyJSON::TJ::parse5("[/*a*/ /*b*/ 1, /*c*/ 2, /*d*/ /*e*/ 3 /*f*/ /*g*/]"));
  ASSERT_NE(nullptr, json);
  ASSERT_EQ(std::vector<long long>({ 1, 2, 3 }), iterate_numbers(*json));
}

TEST(TJValueIterators, IterateObjectSkipsComments)
{
  std::unique_ptr<TinyJSON::TJValue> json(TinyJSON::TJ::parse5("{/*a*/ a : 1, /*b*/ /*c*/ b : 2, c : 3 /*d*/}"));
  ASSERT_NE(nullptr, json);
  ASSERT_EQ(std::vector<long long>({ 1, 2, 3 }), iterate_numbers(*json));
}

TEST(TJValueIterators, IterateOnlyComments)
{
  std::unique_ptr<TinyJSON::TJValue> array(TinyJSON::TJ::parse5("[/*a*/ /*b*/]"));
  std::unique_ptr<TinyJSON::TJValue> object(TinyJSON::TJ::parse5("{/*a*/ /*b*/}"));
  ASSERT_NE(nullptr, array);
  ASSERT_NE(nullptr, object);
  ASSERT_TRUE(array->begin() == array->end());
  ASSERT_TRUE(object->begin() == object->end());
}

TEST(TJValueIterators, IterateACommentIsOneValue)
{
  const TinyJSON::TJValueComment comment("/*a*/");
  int count = 0;
  for (const auto& value : comment)
  {
    ASSERT_TRUE(value.is_comment());
    ++count;
  }
  ASSERT_EQ(1, count);
}

TEST(TJValueIterators, IterateForwardAndBackSkipsComments)
{
  std::unique_ptr<TinyJSON::TJValue> json(TinyJSON::TJ::parse5("[/*a*/ 1, /*b*/ /*c*/ 2, 3 /*d*/]"));
  ASSERT_NE(nullptr, json);

  auto it = json->end();
  --it;
  ASSERT_EQ(3, (*it).get_number());
  --it;
  ASSERT_EQ(2, (*it).get_number());
  --it;
  ASSERT_EQ(1, (*it).get_number());
  ASSERT_TRUE(it == json->begin());

  --it;
  ASSERT_TRUE(it == json->begin());
  ASSERT_EQ(1, (*it).get_number());

  ++it;
  ++it;
  ASSERT_EQ(3, (*it).get_number());
  ++it;
  ASSERT_TRUE(it == json->end());

  ++it;
  ASSERT_TRUE(it == json->end());
}

TEST(TJValueIterators, IterateObjectForwardAndBackSkipsComments)
{
  std::unique_ptr<TinyJSON::TJValue> json(TinyJSON::TJ::parse5("{/*a*/ a : 1, /*b*/ /*c*/ b : 2, c : 3 /*d*/}"));
  ASSERT_NE(nullptr, json);

  auto it = json->end();
  --it;
  ASSERT_EQ(3, (*it).get_number());
  --it;
  ASSERT_EQ(2, (*it).get_number());
  --it;
  ASSERT_EQ(1, (*it).get_number());
  ASSERT_TRUE(it == json->begin());

  --it;
  ASSERT_TRUE(it == json->begin());
  ASSERT_EQ(1, (*it).get_number());

  ++it;
  ++it;
  ASSERT_EQ(3, (*it).get_number());
  ++it;
  ASSERT_TRUE(it == json->end());

  ++it;
  ASSERT_TRUE(it == json->end());
}

TEST(TJValueIterators, IterateDecrementOnEmptyAndOnlyComments)
{
  const char* const sources[] = { "[]", "{}", "[/*a*/ /*b*/]", "{/*a*/ /*b*/}" };
  for (const char* source : sources)
  {
    std::unique_ptr<TinyJSON::TJValue> json(TinyJSON::TJ::parse5(source));
    ASSERT_NE(nullptr, json);

    auto it = json->end();
    --it;
    ASSERT_TRUE(it == json->begin());
    ASSERT_TRUE(it == json->end());
  }
}

TEST(TJValueIterators, IterateCanChangeValues)
{
  TinyJSON::TJValueArray array;
  for (int i = 0; i < 3; ++i)
  {
    TinyJSON::TJValueObject object;
    object.set_number("a", i);
    array.add(&object);
  }
  for (auto& value : array)
  {
    static_cast<TinyJSON::TJValueObject&>(value).set_number("a", 42);
  }
  ASSERT_STREQ("[{\"a\":42},{\"a\":42},{\"a\":42}]", array.dump(TinyJSON::formatting::minify));
}

TEST(TJValueIterators, AtArrayWithAndWithoutComments)
{
  const char* const sources[] = { "[10,11,12]", "[/*a*/10,/*b*/ /*c*/ 11,12/*d*/]" };
  for (const char* source : sources)
  {
    std::unique_ptr<TinyJSON::TJValue> json(TinyJSON::TJ::parse5(source));
    ASSERT_NE(nullptr, json);
    const auto& array = static_cast<const TinyJSON::TJValueArray&>(*json);
    for (int i = 0; i < 3; ++i)
    {
      ASSERT_NE(nullptr, array.at(i));
      ASSERT_EQ(10 + i, array.at(i)->get_number());
      ASSERT_EQ(10 + i, array[i].get_number());
    }
    ASSERT_EQ(nullptr, array.at(-1));
    ASSERT_EQ(nullptr, array.at(3));
    ASSERT_TRUE(array[3].is_null());
  }
}

TEST(TJValueIterators, AtObjectWithAndWithoutComments)
{
  const char* const sources[] = { "{\"k0\":10,\"k1\":11,\"k2\":12}", "{/*a*/k0:10,/*b*/ /*c*/ k1:11,k2:12/*d*/}" };
  for (const char* source : sources)
  {
    std::unique_ptr<TinyJSON::TJValue> json(TinyJSON::TJ::parse5(source));
    ASSERT_NE(nullptr, json);
    const auto& object = static_cast<const TinyJSON::TJValueObject&>(*json);
    for (int i = 0; i < 3; ++i)
    {
      ASSERT_NE(nullptr, object.at(i));
      ASSERT_STREQ(("k" + std::to_string(i)).c_str(), object.at(i)->name());
      ASSERT_EQ(10 + i, object.at(i)->value()->get_number());
      ASSERT_STREQ(("k" + std::to_string(i)).c_str(), object[i].name());
      ASSERT_EQ(10 + i, object[i].value()->get_number());
    }
    ASSERT_EQ(nullptr, object.at(-1));
    ASSERT_EQ(nullptr, object.at(3));
    ASSERT_TRUE(object[3].value()->is_null());
  }
}

TEST(TJValueIterators, AtOnEmptyContainers)
{
  const TinyJSON::TJValueArray array;
  const TinyJSON::TJValueObject object;
  ASSERT_EQ(nullptr, array.at(0));
  ASSERT_EQ(nullptr, object.at(0));
  ASSERT_TRUE(array.begin() == array.end());
  ASSERT_TRUE(object.begin() == object.end());
}

TEST(TJValueIterators, ArrayNumberOfItemsIsCorrectAfterEachChange)
{
  const TinyJSON::TJValueComment comment("/*a*/");
  TinyJSON::TJValueArray array;
  ASSERT_EQ(0u, array.get_number_of_items());

  array.add_number(1);
  ASSERT_EQ(1u, array.get_number_of_items());
  array.add(&comment);
  ASSERT_EQ(1u, array.get_number_of_items());
  ASSERT_EQ(2u, array.get_number_of_elements());
  array.add_number(2);
  array.add(nullptr);
  ASSERT_EQ(3u, array.get_number_of_items());
  ASSERT_EQ(2, array.at(1)->get_number());
  ASSERT_TRUE(array.at(2)->is_null());

  array.remove_at(1);
  ASSERT_EQ(2u, array.get_number_of_items());
  ASSERT_EQ(1, array.at(0)->get_number());
  ASSERT_TRUE(array.at(1)->is_null());

  TinyJSON::TJValueArray comment_first;
  comment_first.add(&comment);
  comment_first.add_number(3);
  ASSERT_EQ(1u, comment_first.get_number_of_items());
  ASSERT_EQ(3, comment_first.at(0)->get_number());
  comment_first.remove_at(0);
  ASSERT_EQ(0u, comment_first.get_number_of_items());
  ASSERT_EQ(nullptr, comment_first.at(0));

  TinyJSON::TJValueArray emptied;
  emptied.add_number(10);
  emptied.remove_at(0);
  ASSERT_EQ(0u, emptied.get_number_of_items());
  emptied.add_number(20);
  ASSERT_EQ(1u, emptied.get_number_of_items());
  ASSERT_EQ(20, emptied.at(0)->get_number());
}

TEST(TJValueIterators, ObjectNumberOfItemsIsCorrectAfterEachChange)
{
  const TinyJSON::TJValueComment comment("/*a*/");
  const TinyJSON::TJValueComment comment2("/*b*/");
  TinyJSON::TJValueObject object;
  ASSERT_EQ(0u, object.get_number_of_items());

  object.set_number("a", 1);
  object.set_number("b", 2);
  ASSERT_EQ(2u, object.get_number_of_items());

  object.set_number("a", 3);
  ASSERT_EQ(2u, object.get_number_of_items());
  ASSERT_EQ(3, object.at(0)->value()->get_number());

  object.set("a", &comment);
  ASSERT_EQ(1u, object.get_number_of_items());
  ASSERT_STREQ("b", object.at(0)->name());
  object.set("a", &comment2);
  ASSERT_EQ(1u, object.get_number_of_items());
  object.set_number("b", 20);
  ASSERT_EQ(1u, object.get_number_of_items());
  ASSERT_EQ(20, object.at(0)->value()->get_number());
  object.set_number("a", 4);
  ASSERT_EQ(2u, object.get_number_of_items());
  ASSERT_STREQ("a", object.at(0)->name());

  object.pop("a");
  ASSERT_EQ(1u, object.get_number_of_items());
  ASSERT_STREQ("b", object.at(0)->name());
  ASSERT_EQ(nullptr, object.at(1));

  object.pop("b");
  ASSERT_EQ(0u, object.get_number_of_items());
  object.set_number("c", 5);
  ASSERT_EQ(1u, object.get_number_of_items());
  ASSERT_EQ(5, object.at(0)->value()->get_number());
}

TEST(TJValueIterators, NumberOfItemsIsCorrectAfterParseCopyMoveAndClone)
{
  std::unique_ptr<TinyJSON::TJValue> json(TinyJSON::TJ::parse5("[1,/*a*/2]"));
  ASSERT_NE(nullptr, json);
  auto& array = static_cast<TinyJSON::TJValueArray&>(*json);

  array.add_number(3);
  ASSERT_EQ(3, array.at(2)->get_number());

  TinyJSON::TJValueArray copy(array);
  copy.add_number(4);
  ASSERT_EQ(std::vector<long long>({ 1, 2, 3, 4 }), iterate_numbers(copy));
  ASSERT_EQ(4u, copy.get_number_of_items());
  ASSERT_EQ(3u, array.get_number_of_items());

  TinyJSON::TJValueArray assigned;
  assigned = copy;
  assigned.add_number(7);
  ASSERT_EQ(5u, assigned.get_number_of_items());
  ASSERT_EQ(7, assigned.at(4)->get_number());

  std::unique_ptr<TinyJSON::TJValue> clone(copy.clone());
  auto& clone_array = static_cast<TinyJSON::TJValueArray&>(*clone);
  clone_array.add_number(5);
  ASSERT_EQ(5, clone_array.at(4)->get_number());

  TinyJSON::TJValueArray moved(std::move(copy));
  ASSERT_EQ(4, moved.at(3)->get_number());

  copy.add_number(6);
  ASSERT_EQ(1u, copy.get_number_of_items());
  ASSERT_EQ(6, copy.at(0)->get_number());

  TinyJSON::TJValueArray move_assigned;
  move_assigned = std::move(moved);
  ASSERT_EQ(4u, move_assigned.get_number_of_items());
  ASSERT_EQ(4, move_assigned.at(3)->get_number());
  moved.add_number(8);
  ASSERT_EQ(1u, moved.get_number_of_items());
  ASSERT_EQ(8, moved.at(0)->get_number());
}

TEST(TJValueIterators, ObjectNumberOfItemsIsCorrectAfterParseCopyMoveAndClone)
{
  std::unique_ptr<TinyJSON::TJValue> json(TinyJSON::TJ::parse5("{a:1,/*c*/b:2}"));
  ASSERT_NE(nullptr, json);
  auto& object = static_cast<TinyJSON::TJValueObject&>(*json);

  object.set_number("c", 3);
  ASSERT_EQ(3, object.at(2)->value()->get_number());

  TinyJSON::TJValueObject copy(object);
  copy.set_number("d", 4);
  ASSERT_EQ(std::vector<long long>({ 1, 2, 3, 4 }), iterate_numbers(copy));
  ASSERT_EQ(4u, copy.get_number_of_items());
  ASSERT_EQ(3u, object.get_number_of_items());

  TinyJSON::TJValueObject assigned;
  assigned = copy;
  assigned.set_number("e", 5);
  ASSERT_EQ(5u, assigned.get_number_of_items());
  ASSERT_EQ(5, assigned.at(4)->value()->get_number());

  std::unique_ptr<TinyJSON::TJValue> clone(copy.clone());
  auto& clone_object = static_cast<TinyJSON::TJValueObject&>(*clone);
  clone_object.set_number("f", 6);
  ASSERT_EQ(6, clone_object.at(4)->value()->get_number());

  TinyJSON::TJValueObject moved(std::move(copy));
  ASSERT_EQ(4, moved.at(3)->value()->get_number());

  copy.set_number("g", 7);
  ASSERT_EQ(1u, copy.get_number_of_items());
  ASSERT_EQ(7, copy.at(0)->value()->get_number());

  TinyJSON::TJValueObject move_assigned;
  move_assigned = std::move(moved);
  ASSERT_EQ(4u, move_assigned.get_number_of_items());
  ASSERT_EQ(4, move_assigned.at(3)->value()->get_number());
  moved.set_number("h", 8);
  ASSERT_EQ(1u, moved.get_number_of_items());
  ASSERT_EQ(8, moved.at(0)->value()->get_number());
}

TEST(TJValueIterators, LargeArrayDoesNotSearchFromTheStart)
{
  TinyJSON::TJValueArray array;
  for (int i = 0; i < large_number_of_items; ++i)
  {
    array.add_number(i);
  }

  const auto start = std::chrono::steady_clock::now();
  long long expected = 0;
  for (const auto& value : array)
  {
    ASSERT_EQ(expected++, value.get_number());
  }
  ASSERT_EQ(large_number_of_items, expected);
  for (int i = 0; i < large_number_of_items; ++i)
  {
    ASSERT_EQ(i, array.at(i)->get_number());
  }
  ASSERT_LT(seconds_since(start), maximum_seconds);
}

TEST(TJValueIterators, LargeArrayWithCommentsDoesNotSearchFromTheStart)
{
  const TinyJSON::TJValueComment comment("/*a*/");
  TinyJSON::TJValueArray array;
  for (int i = 0; i < large_number_of_items; ++i)
  {
    if (i % 100 == 0)
    {
      array.add(&comment);
    }
    array.add_number(i);
  }

  const auto start = std::chrono::steady_clock::now();
  long long expected = 0;
  for (const auto& value : array)
  {
    ASSERT_EQ(expected++, value.get_number());
  }
  ASSERT_EQ(large_number_of_items, expected);
  ASSERT_LT(seconds_since(start), maximum_seconds);
}

TEST(TJValueIterators, LargeObjectDoesNotSearchFromTheStart)
{
  TinyJSON::TJValueObject object;
  for (int i = 0; i < large_number_of_items; ++i)
  {
    object.set_number(std::to_string(i).c_str(), i);
  }

  const auto start = std::chrono::steady_clock::now();
  long long expected = 0;
  for (const auto& value : object)
  {
    ASSERT_EQ(expected++, value.get_number());
  }
  ASSERT_EQ(large_number_of_items, expected);
  for (int i = 0; i < large_number_of_items; ++i)
  {
    ASSERT_EQ(i, object.at(i)->value()->get_number());
  }
  ASSERT_LT(seconds_since(start), maximum_seconds);
}

TEST(TJValueIterators, LargeObjectWithCommentsDoesNotSearchFromTheStart)
{
  const TinyJSON::TJValueComment comment("/*a*/");
  TinyJSON::TJValueObject object;
  for (int i = 0; i < large_number_of_items; ++i)
  {
    if (i % 100 == 0)
    {
      object.set(("c" + std::to_string(i)).c_str(), &comment);
    }
    object.set_number(std::to_string(i).c_str(), i);
  }

  const auto start = std::chrono::steady_clock::now();
  long long expected = 0;
  for (const auto& value : object)
  {
    ASSERT_EQ(expected++, value.get_number());
  }
  ASSERT_EQ(large_number_of_items, expected);
  ASSERT_LT(seconds_since(start), maximum_seconds);
}

TEST(TJValueIterators, AddingAndGettingDoesNotCountEverythingAgain)
{
  const auto start = std::chrono::steady_clock::now();
  TinyJSON::TJValueArray array;
  TinyJSON::TJValueObject object;
  for (int i = 0; i < large_number_of_items; ++i)
  {
    array.add_number(i);
    ASSERT_EQ(0, array.at(0)->get_number());
    ASSERT_EQ(i, array.at(i)->get_number());
    object.set_number(std::to_string(i).c_str(), i);
    object.set_number("0", 0);
    ASSERT_EQ(i, object.at(i)->value()->get_number());
  }
  ASSERT_LT(seconds_since(start), maximum_seconds);
}
