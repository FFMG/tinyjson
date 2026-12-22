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

TEST(TJValueIterators, AtArrayWithCommentsIsCorrectAfterEachChange)
{
  const TinyJSON::TJValueComment comment("/*a*/");
  TinyJSON::TJValueArray array;
  array.add(&comment);
  array.add_number(0);
  array.add(&comment);
  array.add(&comment);
  array.add_number(1);
  ASSERT_EQ(0, array.at(0)->get_number());
  ASSERT_EQ(1, array.at(1)->get_number());
  ASSERT_EQ(nullptr, array.at(2));

  array.add_number(2);
  array.add(&comment);
  array.add_number(3);
  ASSERT_EQ(4u, array.get_number_of_items());
  for (int i = 0; i < 4; ++i)
  {
    ASSERT_EQ(i, array.at(i)->get_number());
    ASSERT_EQ(i, array[i].get_number());
  }
  ASSERT_EQ(nullptr, array.at(4));

  array.remove_at(1);
  ASSERT_EQ(3u, array.get_number_of_items());
  ASSERT_EQ(0, array.at(0)->get_number());
  ASSERT_EQ(2, array.at(1)->get_number());
  ASSERT_EQ(3, array.at(2)->get_number());
  ASSERT_EQ(nullptr, array.at(3));
  array.add_number(4);
  ASSERT_EQ(4, array.at(3)->get_number());
  ASSERT_EQ(4u, array.get_number_of_items());
  ASSERT_EQ(8u, array.get_number_of_elements());
  ASSERT_STREQ("[0,2,3,4]", array.dump(TinyJSON::formatting::minify));
}

TEST(TJValueIterators, AtArrayWithCommentsIsCorrectAfterCopyAndMove)
{
  const TinyJSON::TJValueComment comment("/*a*/");
  TinyJSON::TJValueArray array;
  for (int i = 0; i < 20; ++i)
  {
    array.add(&comment);
    array.add_number(i);
  }
  ASSERT_EQ(19, array.at(19)->get_number());

  TinyJSON::TJValueArray copy(array);
  TinyJSON::TJValueArray copy_assigned;
  copy_assigned.add_number(100);
  ASSERT_EQ(100, copy_assigned.at(0)->get_number());
  copy_assigned = array;
  TinyJSON::TJValueArray moved(std::move(copy));
  TinyJSON::TJValueArray move_assigned;
  move_assigned.add(&comment);
  move_assigned.add_number(100);
  ASSERT_EQ(100, move_assigned.at(0)->get_number());
  move_assigned = std::move(copy_assigned);
  std::unique_ptr<TinyJSON::TJValue> cloned(array.clone());
  const auto* cloned_array = static_cast<const TinyJSON::TJValueArray*>(cloned.get());

  const TinyJSON::TJValueArray* const arrays[] = { &array, &moved, &move_assigned, cloned_array };
  for (const auto* current : arrays)
  {
    ASSERT_EQ(20u, current->get_number_of_items());
    for (int i = 19; i >= 0; --i)
    {
      ASSERT_EQ(i, current->at(i)->get_number());
    }
    ASSERT_EQ(nullptr, current->at(20));
  }

  moved.add_number(20);
  ASSERT_EQ(20, moved.at(20)->get_number());
  ASSERT_EQ(nullptr, array.at(20));
}

TEST(TJValueIterators, AtObjectWithCommentsIsCorrectAfterEachChange)
{
  std::unique_ptr<TinyJSON::TJValue> json(TinyJSON::TJ::parse5("{/*a*/k0:0,/*b*/ /*c*/ k1:1,k2:2/*d*/}"));
  ASSERT_NE(nullptr, json);
  auto& object = static_cast<TinyJSON::TJValueObject&>(*json);
  ASSERT_STREQ("k1", object.at(1)->name());

  object.set_number("k3", 3);
  ASSERT_EQ(4u, object.get_number_of_items());
  for (int i = 0; i < 4; ++i)
  {
    ASSERT_STREQ(("k" + std::to_string(i)).c_str(), object.at(i)->name());
    ASSERT_EQ(i, object.at(i)->value()->get_number());
  }

  object.set_number("k1", 10);
  ASSERT_EQ(10, object.at(1)->value()->get_number());
  ASSERT_EQ(3, object.at(3)->value()->get_number());

  object.pop("k1");
  ASSERT_EQ(3u, object.get_number_of_items());
  ASSERT_STREQ("k0", object.at(0)->name());
  ASSERT_STREQ("k2", object.at(1)->name());
  ASSERT_STREQ("k3", object.at(2)->name());
  ASSERT_EQ(nullptr, object.at(3));

  TinyJSON::TJValueObject copy(object);
  TinyJSON::TJValueObject moved(std::move(copy));
  TinyJSON::TJValueObject assigned;
  assigned.set_number("z", 1);
  ASSERT_STREQ("z", assigned.at(0)->name());
  assigned = moved;
  ASSERT_STREQ("k3", moved.at(2)->name());
  ASSERT_STREQ("k3", assigned.at(2)->name());
  ASSERT_EQ(nullptr, assigned.at(3));
}

TEST(TJValueIterators, LargeArrayWithCommentsAtDoesNotSearchFromTheStart)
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
  for (int i = 0; i < large_number_of_items; ++i)
  {
    ASSERT_EQ(i, array.at(i)->get_number());
  }
  for (int i = large_number_of_items - 1; i >= 0; --i)
  {
    ASSERT_EQ(i, array[i].get_number());
  }
  ASSERT_EQ(nullptr, array.at(large_number_of_items));
  ASSERT_LT(seconds_since(start), maximum_seconds);
}

TEST(TJValueIterators, LargeObjectWithCommentsAtDoesNotSearchFromTheStart)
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
  for (int i = 0; i < large_number_of_items; ++i)
  {
    ASSERT_EQ(i, object.at(i)->value()->get_number());
  }
  for (int i = large_number_of_items - 1; i >= 0; --i)
  {
    ASSERT_EQ(i, object[i].value()->get_number());
  }
  ASSERT_EQ(nullptr, object.at(large_number_of_items));
  ASSERT_LT(seconds_since(start), maximum_seconds);
}

TEST(TJValueIterators, AddingAndGettingWithCommentsDoesNotSearchFromTheStart)
{
  const TinyJSON::TJValueComment comment("/*a*/");
  const auto start = std::chrono::steady_clock::now();
  TinyJSON::TJValueArray array;
  TinyJSON::TJValueObject object;
  for (int i = 0; i < large_number_of_items; ++i)
  {
    if (i % 100 == 0)
    {
      array.add(&comment);
      object.set(("c" + std::to_string(i)).c_str(), &comment);
    }
    array.add_number(i);
    ASSERT_EQ(0, array.at(0)->get_number());
    ASSERT_EQ(i, array.at(i)->get_number());
    object.set_number(std::to_string(i).c_str(), i);
    ASSERT_EQ(i, object.at(i)->value()->get_number());
  }
  ASSERT_LT(seconds_since(start), maximum_seconds);
}

TEST(TJValueIterators, LargeArrayWithCommentsRemoveAtDoesNotSearchFromTheStart)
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
  for (int i = large_number_of_items - 1; i >= large_number_of_items / 2; --i)
  {
    array.remove_at(static_cast<unsigned int>(i));
    ASSERT_EQ(i - 1, array.at(i - 1)->get_number());
  }
  ASSERT_EQ(static_cast<unsigned int>(large_number_of_items / 2), array.get_number_of_items());
  ASSERT_LT(seconds_since(start), maximum_seconds);
}

TEST(TJValueIterators, ArrayItemPositionsGrowAndHandleEmptyAndFrontRemoves)
{
  const TinyJSON::TJValueComment comment("/*a*/");
  TinyJSON::TJValueArray array;
  array.add(&comment);
  array.add_number(0);
  ASSERT_EQ(0, array.at(0)->get_number());

  for (int i = 1; i < 25; ++i)
  {
    if (i % 3 == 0)
    {
      array.add(&comment);
    }
    array.add_number(i);
  }
  ASSERT_EQ(25u, array.get_number_of_items());
  for (int i = 0; i < 25; ++i)
  {
    ASSERT_EQ(i, array.at(i)->get_number());
  }

  array.remove_at(25);
  ASSERT_EQ(25u, array.get_number_of_items());

  for (int i = 0; i < 25; ++i)
  {
    ASSERT_EQ(i, array.at(0)->get_number());
    array.remove_at(0);
  }
  ASSERT_EQ(0u, array.get_number_of_items());
  ASSERT_EQ(nullptr, array.at(0));

  array.add_number(100);
  array.add(&comment);
  array.add_number(101);
  ASSERT_EQ(2u, array.get_number_of_items());
  ASSERT_EQ(100, array.at(0)->get_number());
  ASSERT_EQ(101, array.at(1)->get_number());
  ASSERT_EQ(nullptr, array.at(2));
}

TEST(TJValueIterators, ObjectItemPositionsGrowAndHandleSelfAssignment)
{
  const TinyJSON::TJValueComment comment("/*a*/");
  TinyJSON::TJValueObject object;
  object.set("c0", &comment);
  object.set_number("k0", 0);
  ASSERT_EQ(0, object.at(0)->value()->get_number());

  for (int i = 1; i < 25; ++i)
  {
    if (i % 3 == 0)
    {
      object.set(("c" + std::to_string(i)).c_str(), &comment);
    }
    object.set_number(("k" + std::to_string(i)).c_str(), i);
  }

  TinyJSON::TJValueObject& self_ref = object;
  object = self_ref;
  ASSERT_EQ(25u, object.get_number_of_items());
  for (int i = 0; i < 25; ++i)
  {
    ASSERT_EQ(i, object.at(i)->value()->get_number());
  }
}
