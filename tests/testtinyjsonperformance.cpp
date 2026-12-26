// Licensed to Florent Guelfucci under one or more agreements.
// Florent Guelfucci licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.
#include <gtest/gtest.h>
#include <cstdio>
#include <limits>
#include <string>
#include <vector>

#define TJ_INCLUDE_STD_STRING 1
#include "../src/TinyJSON.h"

TEST(TestPerformanceP1, SmallObjectLinearPathAndPop)
{
  TinyJSON::TJValueObject obj;
  for (int i = 0; i < 8; ++i)
  {
    const std::string key = "Key_" + std::to_string(i);
    obj.set_number(key.c_str(), i * 10);
  }

  ASSERT_EQ(8u, obj.get_number_of_items());

  // Verify insertion order and case-sensitive / case-insensitive lookups.
  for (int i = 0; i < 8; ++i)
  {
    const std::string key = "Key_" + std::to_string(i);
    const std::string lower_key = "key_" + std::to_string(i);
    ASSERT_STREQ(key.c_str(), obj.at(i)->name());
    ASSERT_EQ(i * 10, obj.get_number(key.c_str(), true));
    ASSERT_EQ(i * 10, obj.get_number(lower_key.c_str(), false));
    ASSERT_EQ(nullptr, obj.try_get_value(lower_key.c_str(), true));
  }

  // Overwrite an existing key in place (insertion order must be preserved).
  obj.set_number("Key_3", 999);
  ASSERT_EQ(8u, obj.get_number_of_items());
  ASSERT_STREQ("Key_3", obj.at(3)->name());
  ASSERT_EQ(999, obj.get_number("Key_3", true));
  ASSERT_EQ(999, obj.get_number("key_3", false));

  // Pop head, middle, tail, and non-existent / null keys.
  obj.pop("Key_0");
  obj.pop("Key_3");
  obj.pop("Key_7");
  obj.pop("does_not_exist");
  obj.pop(static_cast<const char*>(nullptr));

  ASSERT_EQ(5u, obj.get_number_of_items());
  ASSERT_STREQ("Key_1", obj.at(0)->name());
  ASSERT_STREQ("Key_2", obj.at(1)->name());
  ASSERT_STREQ("Key_4", obj.at(2)->name());
  ASSERT_STREQ("Key_5", obj.at(3)->name());
  ASSERT_STREQ("Key_6", obj.at(4)->name());
  ASSERT_FALSE(obj.has_key("Key_0"));
  ASSERT_FALSE(obj.has_key("Key_3"));
  ASSERT_FALSE(obj.has_key("Key_7"));
}

TEST(TestPerformanceP1, HashTableThresholdCrossingAndRehash)
{
  TinyJSON::TJValueObject obj;
  const int count = 500;

  for (int i = 0; i < count; ++i)
  {
    const std::string key = "Item_" + std::to_string(i);
    obj.set_number(key.c_str(), i);
  }

  ASSERT_EQ(static_cast<unsigned int>(count), obj.get_number_of_items());

  // Verify exact insertion order and CS lookups.
  for (int i = 0; i < count; ++i)
  {
    const std::string key = "Item_" + std::to_string(i);
    ASSERT_STREQ(key.c_str(), obj.at(i)->name());
    ASSERT_EQ(i, obj.get_number(key.c_str(), true));
  }

  // Trigger lazy case-insensitive hash table build and verify lookups.
  for (int i = 0; i < count; ++i)
  {
    const std::string upper_key = "ITEM_" + std::to_string(i);
    ASSERT_EQ(i, obj.get_number(upper_key.c_str(), false));
  }

  // Insert more keys after CI table is built so incremental CI inserts + rehashes are exercised.
  for (int i = count; i < count + 200; ++i)
  {
    const std::string key = "Item_" + std::to_string(i);
    obj.set_number(key.c_str(), i);
  }

  ASSERT_EQ(static_cast<unsigned int>(count + 200), obj.get_number_of_items());
  for (int i = 0; i < count + 200; ++i)
  {
    const std::string key = "Item_" + std::to_string(i);
    const std::string upper_key = "ITEM_" + std::to_string(i);
    ASSERT_EQ(i, obj.get_number(key.c_str(), true));
    ASSERT_EQ(i, obj.get_number(upper_key.c_str(), false));
  }
}

TEST(TestPerformanceP1, CaseConflictingKeysAndPop)
{
  TinyJSON::TJValueObject obj;
  // Exceed the small-object hash threshold so both hash tables are exercised.
  for (int i = 0; i < 12; ++i)
  {
    const std::string key = "pad_" + std::to_string(i);
    obj.set_number(key.c_str(), i);
  }

  obj.set_number("alpha", 1);
  obj.set_number("ALPHA", 2);
  obj.set_number("Alpha", 3);

  ASSERT_EQ(15u, obj.get_number_of_items());
  ASSERT_EQ(1, obj.get_number("alpha", true));
  ASSERT_EQ(2, obj.get_number("ALPHA", true));
  ASSERT_EQ(3, obj.get_number("Alpha", true));

  // Case-insensitive lookup should find one of the case-matching entries.
  ASSERT_TRUE(obj.has_key("aLpHa", false));

  // Overwrite "ALPHA" and ensure the other two remain untouched.
  obj.set_number("ALPHA", 22);
  ASSERT_EQ(1, obj.get_number("alpha", true));
  ASSERT_EQ(22, obj.get_number("ALPHA", true));
  ASSERT_EQ(3, obj.get_number("Alpha", true));

  // Pop "alpha" and verify "ALPHA" and "Alpha" remain intact and CI lookup still works.
  obj.pop("alpha");
  ASSERT_FALSE(obj.has_key("alpha", true));
  ASSERT_EQ(22, obj.get_number("ALPHA", true));
  ASSERT_EQ(3, obj.get_number("Alpha", true));
  ASSERT_TRUE(obj.has_key("alpha", false));

  // Pop remaining two and verify CI lookup now returns false.
  obj.pop("ALPHA");
  obj.pop("Alpha");
  ASSERT_FALSE(obj.has_key("alpha", false));
  ASSERT_EQ(12u, obj.get_number_of_items());

  // Verify shifted padding keys are still reachable.
  for (int i = 0; i < 12; ++i)
  {
    const std::string key = "pad_" + std::to_string(i);
    ASSERT_EQ(i, obj.get_number(key.c_str(), true));
  }
}

TEST(TestPerformanceP1, LargeObjectScalingAndDuplicateOverwrite)
{
  TinyJSON::TJValueObject obj;
  const int count = 10000;

  for (int i = 0; i < count; ++i)
  {
    const std::string key = "key_" + std::to_string(i);
    obj.set_number(key.c_str(), i);
  }
  ASSERT_EQ(static_cast<unsigned int>(count), obj.get_number_of_items());

  // Overwrite every 10th key and verify no duplicates were created.
  for (int i = 0; i < count; i += 10)
  {
    const std::string key = "key_" + std::to_string(i);
    obj.set_number(key.c_str(), i + 100000);
  }
  ASSERT_EQ(static_cast<unsigned int>(count), obj.get_number_of_items());

  for (int i = 0; i < count; ++i)
  {
    const std::string key = "key_" + std::to_string(i);
    const long long expected = (i % 10 == 0) ? (i + 100000) : i;
    ASSERT_EQ(expected, obj.get_number(key.c_str(), true));
  }

  // Clone and verify the copy has identical contents and working lookups.
  TinyJSON::TJValue* cloned = obj.clone();
  ASSERT_NE(nullptr, cloned);
  auto* cloned_obj = dynamic_cast<TinyJSON::TJValueObject*>(cloned);
  ASSERT_NE(nullptr, cloned_obj);
  ASSERT_EQ(static_cast<unsigned int>(count), cloned_obj->get_number_of_items());
  ASSERT_EQ(100000, cloned_obj->get_number("key_0", true));
  ASSERT_EQ(9999, cloned_obj->get_number("key_9999", true));
  ASSERT_EQ(9999, cloned_obj->get_number("KEY_9999", false));
  delete cloned;
}

TEST(TestPerformanceP1, LargeObjectWithJson5Comments)
{
  std::string json = "{\n";
  for (int i = 0; i < 20; ++i)
  {
    json += "  // comment " + std::to_string(i) + "\n";
    json += "  \"k" + std::to_string(i) + "\": " + std::to_string(i);
    if (i + 1 < 20)
    {
      json += ",";
    }
    json += "\n";
  }
  json += "}";

  TinyJSON::TJValue* root = TinyJSON::TJ::parse5(json.c_str());
  ASSERT_NE(nullptr, root);
  auto* obj = dynamic_cast<TinyJSON::TJValueObject*>(root);
  ASSERT_NE(nullptr, obj);
  ASSERT_EQ(20u, obj->get_number_of_items());
  ASSERT_EQ(40u, obj->get_number_of_elements());

  for (int i = 0; i < 20; ++i)
  {
    const std::string key = "k" + std::to_string(i);
    const std::string upper_key = "K" + std::to_string(i);
    ASSERT_EQ(i, obj->get_number(key.c_str(), true));
    ASSERT_EQ(i, obj->get_number(upper_key.c_str(), false));
  }

  obj->pop("k10");
  ASSERT_FALSE(obj->has_key("k10", true));
  ASSERT_EQ(19u, obj->get_number_of_items());
  ASSERT_EQ(19, obj->get_number("k19", true));
  ASSERT_EQ(19, obj->get_number("K19", false));

  delete root;
}

TEST(TestPerformanceP2, NodeSizesDoNotEmbedParseOptions)
{
  // Neither TJValue nor TJMember should embed a full parse_options (which contains std::function).
  ASSERT_LT(sizeof(TinyJSON::TJValue), sizeof(TinyJSON::parse_options));
  ASSERT_LT(sizeof(TinyJSON::TJMember), sizeof(TinyJSON::parse_options));
}

TEST(TestPerformanceP2, SharedParseOptionsOutliveCallerOptions)
{
  int callback_count = 0;
  TinyJSON::TJValue* root = nullptr;
  {
    TinyJSON::parse_options opts = {};
    opts.strict = true;
    opts.throw_exception = true;
    opts.callback_function = [&callback_count](TinyJSON::parse_options::message_type, const char*, int, int)
    {
      ++callback_count;
    };
    root = TinyJSON::TJ::parse(R"({"child": {"flag": true, "arr": [1, "bad"]}})", opts);
  }
  // opts is now out of scope; all nodes must still share the options safely.
  ASSERT_NE(nullptr, root);

  const auto* root_obj = dynamic_cast<const TinyJSON::TJValueObject*>(root);
  ASSERT_NE(nullptr, root_obj);

  const auto* child_obj = dynamic_cast<const TinyJSON::TJValueObject*>(root_obj->try_get_value("child"));
  ASSERT_NE(nullptr, child_obj);

  // Strict missing key on child should fire callback and throw.
  ASSERT_THROW((void)child_obj->get_number("missing"), TinyJSON::TJParseException);
  ASSERT_GT(callback_count, 0);

  // Strict type mismatch on leaf boolean should throw.
  const auto* flag = child_obj->try_get_value("flag");
  ASSERT_NE(nullptr, flag);
  ASSERT_THROW((void)flag->get_number(), TinyJSON::TJParseException);

  // operator[] missing key should throw.
  ASSERT_THROW((void)(*child_obj)["nope"], TinyJSON::TJParseException);

  // Array non-number element should throw.
  const auto* arr = dynamic_cast<const TinyJSON::TJValueArray*>(child_obj->try_get_value("arr"));
  ASSERT_NE(nullptr, arr);
  ASSERT_THROW((void)arr->get_numbers(), TinyJSON::TJParseException);

  delete root;
}

TEST(TestPerformanceP2, SetParseOptionsPropagationAndCloneIsolation)
{
  TinyJSON::TJValueObject root;
  TinyJSON::TJValueObject nested;
  nested.set_boolean("b", true);
  root.set("nested", static_cast<const TinyJSON::TJValue*>(&nested));

  // Default options: non-strict, does not throw.
  const auto* nested_ptr = dynamic_cast<const TinyJSON::TJValueObject*>(root.try_get_value("nested"));
  ASSERT_NE(nullptr, nested_ptr);
  ASSERT_NO_THROW(ASSERT_EQ(1, nested_ptr->get_number("b")));

  // Propagate strict + throw_exception down the tree.
  TinyJSON::parse_options strict_opts = {};
  strict_opts.strict = true;
  strict_opts.throw_exception = true;
  root.set_parse_options(strict_opts);

  ASSERT_THROW((void)nested_ptr->get_number("b"), TinyJSON::TJParseException);

  // Clone and change options on the clone; original must remain strict.
  TinyJSON::TJValue* cloned = root.clone();
  ASSERT_NE(nullptr, cloned);
  TinyJSON::parse_options relaxed_opts = {};
  relaxed_opts.strict = false;
  relaxed_opts.throw_exception = false;
  cloned->set_parse_options(relaxed_opts);

  const auto* cloned_obj = dynamic_cast<const TinyJSON::TJValueObject*>(cloned);
  const auto* cloned_nested = dynamic_cast<const TinyJSON::TJValueObject*>(cloned_obj->try_get_value("nested"));
  ASSERT_NE(nullptr, cloned_nested);
  ASSERT_NO_THROW(ASSERT_EQ(1, cloned_nested->get_number("b")));
  ASSERT_THROW((void)nested_ptr->get_number("b"), TinyJSON::TJParseException);

  delete cloned;
}

TEST(TestPerformanceP6, DumpIntegerEdgeCases)
{
  TinyJSON::TJValueNumberInt zero(0LL);
  ASSERT_STREQ("0", zero.dump(TinyJSON::formatting::minify));
  ASSERT_STREQ("0", zero.dump_string());

  TinyJSON::TJValueNumberInt neg_one(-1LL);
  ASSERT_STREQ("-1", neg_one.dump(TinyJSON::formatting::minify));

  TinyJSON::TJValueNumberInt max_ll(std::numeric_limits<long long>::max());
  ASSERT_STREQ("9223372036854775807", max_ll.dump(TinyJSON::formatting::minify));

  TinyJSON::TJValueNumberInt min_ll(std::numeric_limits<long long>::min());
  ASSERT_STREQ("-9223372036854775808", min_ll.dump(TinyJSON::formatting::minify));

  TinyJSON::TJValueNumberInt max_ull(std::numeric_limits<unsigned long long>::max(), false);
  ASSERT_STREQ("18446744073709551615", max_ull.dump(TinyJSON::formatting::minify));
}

TEST(TestPerformanceP6, DumpFloatAndExponentFormatting)
{
  TinyJSON::TJValueNumberFloat f1(12ULL, 45ULL, 4u, true);
  ASSERT_STREQ("-12.0045", f1.dump(TinyJSON::formatting::minify));

  TinyJSON::TJValueNumberFloat f2(0ULL, 1ULL, 5u, false);
  ASSERT_STREQ("0.00001", f2.dump(TinyJSON::formatting::minify));

  TinyJSON::TJValueNumberExponent e1(1ULL, 23ULL, 2u, 45, false);
  ASSERT_STREQ("1.23e+45", e1.dump(TinyJSON::formatting::minify));

  TinyJSON::TJValueNumberExponent e2(1ULL, 5ULL, 3u, -20, true);
  ASSERT_STREQ("-1.005e-20", e2.dump(TinyJSON::formatting::minify));

  TinyJSON::TJValueNumberExponent e3(2ULL, 0ULL, 0u, 30, false);
  ASSERT_STREQ("2e+30", e3.dump(TinyJSON::formatting::minify));
}

TEST(TestPerformanceP6, DumpChunkedStringEscaping)
{
  // Unescaped fast path
  TinyJSON::TJValueString plain("hello world 1234567890");
  ASSERT_STREQ("\"hello world 1234567890\"", plain.dump(TinyJSON::formatting::minify));
  ASSERT_STREQ("hello world 1234567890", plain.dump_string());

  // Escapes at start, middle, end, and consecutive escapes
  TinyJSON::TJValueString escaped("\"start\\mid/end\b\f\n\r\t\"");
  ASSERT_STREQ("\"\\\"start\\\\mid\\/end\\b\\f\\n\\r\\t\\\"\"", escaped.dump(TinyJSON::formatting::minify));

  // Empty and null strings
  TinyJSON::TJValueString empty("");
  ASSERT_STREQ("\"\"", empty.dump(TinyJSON::formatting::minify));
  ASSERT_STREQ("", empty.dump_string());

  TinyJSON::TJValueString null_str(nullptr);
  ASSERT_STREQ("\"\"", null_str.dump(TinyJSON::formatting::minify));
  ASSERT_STREQ("", null_str.dump_string());
}

TEST(TestPerformanceP6, DumpDeepIndentationAndCustomIndent)
{
  TinyJSON::TJValue* root = TinyJSON::TJ::parse(R"({"a":{"b":[1,true,false,null,"x"]}})");
  ASSERT_NE(nullptr, root);

  ASSERT_STREQ("{\"a\":{\"b\":[1,true,false,null,\"x\"]}}", root->dump(TinyJSON::formatting::minify));

  // Single-character indent ('\t') exercises the 1-char fast path in add_indent.
  ASSERT_STREQ(
    "{\n"
    "\t\"a\": {\n"
    "\t\t\"b\": [\n"
    "\t\t\t1,\n"
    "\t\t\ttrue,\n"
    "\t\t\tfalse,\n"
    "\t\t\tnull,\n"
    "\t\t\t\"x\"\n"
    "\t\t]\n"
    "\t}\n"
    "}",
    root->dump(TinyJSON::formatting::indented, "\t"));

  // Multi-character indent ("    ")
  ASSERT_STREQ(
    "{\n"
    "    \"a\": {\n"
    "        \"b\": [\n"
    "            1,\n"
    "            true,\n"
    "            false,\n"
    "            null,\n"
    "            \"x\"\n"
    "        ]\n"
    "    }\n"
    "}",
    root->dump(TinyJSON::formatting::indented, "    "));

  delete root;
}

TEST(TestPerformanceP6, DumpLargeObjectAndArrayRoundTrip)
{
  TinyJSON::TJValueObject obj;
  TinyJSON::TJValueArray arr;
  for (int i = 0; i < 2000; ++i)
  {
    const std::string key = "k" + std::to_string(i);
    obj.set_number(key.c_str(), i);
    arr.add_number(i);
  }
  obj.set("arr", static_cast<const TinyJSON::TJValue*>(&arr));

  const char* minified = obj.dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, minified);
  TinyJSON::TJValue* reparsed = TinyJSON::TJ::parse(minified);
  ASSERT_NE(nullptr, reparsed);
  auto* reparsed_obj = dynamic_cast<TinyJSON::TJValueObject*>(reparsed);
  ASSERT_NE(nullptr, reparsed_obj);
  ASSERT_EQ(2001u, reparsed_obj->get_number_of_items());
  ASSERT_EQ(1999, reparsed_obj->get_number("k1999"));
  delete reparsed;

  const char* indented = obj.dump(TinyJSON::formatting::indented);
  ASSERT_NE(nullptr, indented);
  TinyJSON::TJValue* reparsed_indented = TinyJSON::TJ::parse(indented);
  ASSERT_NE(nullptr, reparsed_indented);
  delete reparsed_indented;
}

TEST(TestPerformanceP7, TypeTagGettersNonStrictAndConversions)
{
  TinyJSON::TJValueNumberInt v_int(42LL);
  TinyJSON::TJValueNumberInt v_zero(0LL);
  TinyJSON::TJValueNumberFloat v_float(3.5L);
  TinyJSON::TJValueNumberExponent v_exp(1ULL, 5ULL, 1u, 2, false); // 1.5e+2 = 150
  TinyJSON::TJValueBoolean v_true(true);
  TinyJSON::TJValueBoolean v_false(false);
  TinyJSON::TJValueNull v_null;
  TinyJSON::TJValueString v_str("hello");

  const TinyJSON::TJValue& b_int = v_int;
  const TinyJSON::TJValue& b_zero = v_zero;
  const TinyJSON::TJValue& b_float = v_float;
  const TinyJSON::TJValue& b_exp = v_exp;
  const TinyJSON::TJValue& b_true = v_true;
  const TinyJSON::TJValue& b_false = v_false;
  const TinyJSON::TJValue& b_null = v_null;
  const TinyJSON::TJValue& b_str = v_str;

  // get_number()
  ASSERT_EQ(42, b_int.get_number());
  ASSERT_EQ(3, b_float.get_number());
  ASSERT_EQ(150, b_exp.get_number());
  ASSERT_EQ(1, b_true.get_number());
  ASSERT_EQ(0, b_false.get_number());
  ASSERT_EQ(0, b_null.get_number());

  // get_float()
  ASSERT_DOUBLE_EQ(42.0, static_cast<double>(b_int.get_float()));
  ASSERT_DOUBLE_EQ(3.5, static_cast<double>(b_float.get_float()));
  ASSERT_DOUBLE_EQ(150.0, static_cast<double>(b_exp.get_float()));
  ASSERT_DOUBLE_EQ(1.0, static_cast<double>(b_true.get_float()));
  ASSERT_DOUBLE_EQ(0.0, static_cast<double>(b_false.get_float()));
  ASSERT_DOUBLE_EQ(0.0, static_cast<double>(b_null.get_float()));

  // get_boolean()
  ASSERT_TRUE(b_int.get_boolean());
  ASSERT_FALSE(b_zero.get_boolean());
  ASSERT_TRUE(b_float.get_boolean());
  ASSERT_TRUE(b_exp.get_boolean());
  ASSERT_TRUE(b_true.get_boolean());
  ASSERT_FALSE(b_false.get_boolean());
  ASSERT_FALSE(b_null.get_boolean());

  // get_string()
  ASSERT_STREQ("hello", b_str.get_string());
  ASSERT_STREQ("true", b_true.get_string());
  ASSERT_STREQ("false", b_false.get_string());
  ASSERT_STREQ("null", b_null.get_string());
  ASSERT_STREQ("42", b_int.get_string());
  ASSERT_STREQ("3.5", b_float.get_string());

  // get_numbers() / get_floats() on array vs scalar
  TinyJSON::TJValueArray arr;
  arr.add_number(10);
  arr.add_number(20);
  const TinyJSON::TJValue& b_arr = arr;
  const auto nums = b_arr.get_numbers();
  ASSERT_EQ(2u, nums.size());
  ASSERT_EQ(10, nums[0]);
  ASSERT_EQ(20, nums[1]);

  const auto scalar_nums = b_int.get_numbers();
  ASSERT_EQ(1u, scalar_nums.size());
  ASSERT_EQ(42, scalar_nums[0]);
}

TEST(TestPerformanceP7, TypeTagStrictAndCopyMovePreservation)
{
  TinyJSON::parse_options strict_opts = {};
  strict_opts.strict = true;
  strict_opts.throw_exception = true;

  TinyJSON::TJValueNumberInt orig_int(77LL, strict_opts);
  TinyJSON::TJValueNumberInt copied_int(orig_int);
  TinyJSON::TJValueNumberInt moved_int(std::move(copied_int));
  TinyJSON::TJValue* cloned_int = moved_int.clone();

  ASSERT_EQ(77, moved_int.get_number());
  ASSERT_EQ(77, cloned_int->get_number());
  ASSERT_THROW((void)cloned_int->get_boolean(), TinyJSON::TJParseException);
  ASSERT_THROW((void)cloned_int->get_string(), TinyJSON::TJParseException);
  delete cloned_int;

  TinyJSON::TJValueString str("abc", strict_opts);
  ASSERT_STREQ("abc", str.get_string());
  ASSERT_THROW((void)str.get_number(), TinyJSON::TJParseException);
  ASSERT_THROW((void)str.get_float(), TinyJSON::TJParseException);
  ASSERT_THROW((void)str.get_boolean(), TinyJSON::TJParseException);
}

TEST(TestPerformanceP8, PowerOf10AndDigitCountBoundaries)
{
  // Exercise get_number_of_digits and fast_power_of_10 across every power-of-10 boundary (1..20 digits).
  unsigned long long pow10 = 1ULL;
  for (unsigned int digits = 1; digits <= 19; ++digits)
  {
    const unsigned long long low = pow10;
    const unsigned long long high = (digits < 19) ? (pow10 * 10ULL - 1ULL) : std::numeric_limits<unsigned long long>::max();

    const std::string low_str = std::to_string(low);
    const std::string high_str = std::to_string(high);

    TinyJSON::TJValueNumberFloat f_low(low, 1ULL, digits, false);
    const std::string expected_low = low_str + "." + std::string(digits - 1, '0') + "1";
    ASSERT_STREQ(expected_low.c_str(), f_low.dump(TinyJSON::formatting::minify));

    TinyJSON::TJValueNumberInt i_high(high, false);
    ASSERT_STREQ(high_str.c_str(), i_high.dump(TinyJSON::formatting::minify));

    if (digits < 19)
    {
      pow10 *= 10ULL;
    }
  }

  // Test 10^19 specifically (20-digit boundary) and exponent scaling via parse.
  TinyJSON::TJValue* parsed = TinyJSON::TJ::parse("[1e0, 1e1, 1e9, 1e18, 1e19, 1.5e-5]");
  ASSERT_NE(nullptr, parsed);
  const auto* arr = dynamic_cast<const TinyJSON::TJValueArray*>(parsed);
  ASSERT_NE(nullptr, arr);
  ASSERT_EQ(6u, arr->get_number_of_items());
  ASSERT_STREQ("1", arr->at(0)->dump(TinyJSON::formatting::minify));
  ASSERT_STREQ("10", arr->at(1)->dump(TinyJSON::formatting::minify));
  ASSERT_STREQ("1000000000", arr->at(2)->dump(TinyJSON::formatting::minify));
  ASSERT_STREQ("1000000000000000000", arr->at(3)->dump(TinyJSON::formatting::minify));
  ASSERT_STREQ("1e+19", arr->at(4)->dump(TinyJSON::formatting::minify));
  ASSERT_STREQ("0.000015", arr->at(5)->dump(TinyJSON::formatting::minify));
  delete parsed;
}

TEST(TestPerformanceP8, ListInitialCapacityGrowthAndStringCopy)
{
  TinyJSON::TJValueArray arr;
  for (int i = 0; i < 64; ++i)
  {
    arr.add_number(i);
  }
  ASSERT_EQ(64u, arr.get_number_of_items());
  for (int i = 0; i < 64; ++i)
  {
    ASSERT_EQ(i, arr.at(i)->get_number());
  }

  arr.remove_at(0);
  arr.remove_at(31);
  ASSERT_EQ(62u, arr.get_number_of_items());
  ASSERT_EQ(1, arr.at(0)->get_number());

  // Exercise copy_string / string_length across empty, short, and long strings.
  const std::string long_text(1024, 'x');
  TinyJSON::TJValueString s1(long_text.c_str());
  TinyJSON::TJValueString s2(s1);
  TinyJSON::TJValueString s3("");
  s3 = s2;
  ASSERT_STREQ(long_text.c_str(), s3.raw_value());
}

TEST(TestPerformanceP1, CaseInsensitiveLookupReturnsFirstInsertedOnLinearPath)
{
  TinyJSON::TJValueObject obj;
  obj.set_number("alpha", 1);
  obj.set_number("ALPHA", 2);
  obj.set_number("Alpha", 3);
  ASSERT_EQ(3u, obj.get_number_of_items());

  // Small object (<= 8 keys) uses the linear scan, the first inserted key must win.
  ASSERT_EQ(1, obj.get_number("aLpHa", false));

  // Once the first one is removed, the next inserted key must win.
  obj.pop("alpha");
  ASSERT_EQ(2, obj.get_number("aLpHa", false));
}

TEST(TestPerformanceP1, CaseInsensitiveLookupReturnsFirstInsertedOnHashPath)
{
  TinyJSON::TJValueObject obj;
  obj.set_number("alpha", 1);
  obj.set_number("ALPHA", 2);
  obj.set_number("Alpha", 3);
  for (int i = 0; i < 12; ++i)
  {
    const std::string key = "pad_" + std::to_string(i);
    obj.set_number(key.c_str(), i);
  }
  ASSERT_EQ(15u, obj.get_number_of_items());

  // This builds the lazy case-insensitive hash table, the first inserted key must win.
  ASSERT_EQ(1, obj.get_number("aLpHa", false));

  // Insert another colliding key after the case-insensitive table was built.
  obj.set_number("alphA", 4);
  ASSERT_EQ(1, obj.get_number("aLpHa", false));
  ASSERT_EQ(4, obj.get_number("alphA", true));

  // Pop invalidates the case-insensitive table, the rebuild must still honour insertion order.
  obj.pop("alpha");
  ASSERT_EQ(2, obj.get_number("aLpHa", false));
  obj.pop("ALPHA");
  ASSERT_EQ(3, obj.get_number("aLpHa", false));
  obj.pop("Alpha");
  ASSERT_EQ(4, obj.get_number("aLpHa", false));
}

TEST(TestPerformanceP1, HashThresholdBoundaryEightToNineAndBack)
{
  TinyJSON::TJValueObject obj;
  for (int i = 0; i < 8; ++i)
  {
    const std::string key = "Key_" + std::to_string(i);
    obj.set_number(key.c_str(), i);
  }

  // Exactly at the threshold: linear path for both case-sensitive and case-insensitive lookups.
  for (int i = 0; i < 8; ++i)
  {
    const std::string key = "Key_" + std::to_string(i);
    const std::string upper_key = "KEY_" + std::to_string(i);
    ASSERT_EQ(i, obj.get_number(key.c_str(), true));
    ASSERT_EQ(i, obj.get_number(upper_key.c_str(), false));
  }

  // The 9th key crosses the threshold and builds the case-sensitive hash table.
  obj.set_number("Key_8", 8);
  ASSERT_EQ(9u, obj.get_number_of_items());
  for (int i = 0; i < 9; ++i)
  {
    const std::string key = "Key_" + std::to_string(i);
    const std::string upper_key = "KEY_" + std::to_string(i);
    ASSERT_EQ(i, obj.get_number(key.c_str(), true));
    ASSERT_EQ(i, obj.get_number(upper_key.c_str(), false));
  }

  // Drop back to the threshold, the hash table is kept and must still be exact.
  obj.pop("Key_4");
  ASSERT_EQ(8u, obj.get_number_of_items());
  ASSERT_FALSE(obj.has_key("Key_4", true));
  ASSERT_FALSE(obj.has_key("KEY_4", false));
  for (int i = 0; i < 9; ++i)
  {
    if (i == 4)
    {
      continue;
    }
    const std::string key = "Key_" + std::to_string(i);
    const std::string upper_key = "KEY_" + std::to_string(i);
    ASSERT_EQ(i, obj.get_number(key.c_str(), true));
    ASSERT_EQ(i, obj.get_number(upper_key.c_str(), false));
  }
  ASSERT_STREQ("Key_5", obj.at(4)->name());
}

TEST(TestPerformanceP1, ParseDuplicateKeysOnHashPath)
{
  const char* json = R"({"k0":0,"k1":1,"k2":2,"k3":3,"k4":4,"k5":5,"k6":6,"k7":7,"k8":8,"k9":9,"k5":55})";
  TinyJSON::TJValue* root = TinyJSON::TJ::parse(json);
  ASSERT_NE(nullptr, root);
  const auto* obj = dynamic_cast<const TinyJSON::TJValueObject*>(root);
  ASSERT_NE(nullptr, obj);

  // The last value wins, the count is unchanged and the original position is kept.
  ASSERT_EQ(10u, obj->get_number_of_items());
  ASSERT_EQ(55, obj->get_number("k5", true));
  ASSERT_STREQ("k5", obj->at(5)->name());
  ASSERT_STREQ("k9", obj->at(9)->name());
  delete root;
}

TEST(TestPerformanceP2, ChildrenCreatedByParentShareParentOptions)
{
  TinyJSON::parse_options strict_opts = {};
  strict_opts.strict = true;
  strict_opts.throw_exception = true;

  TinyJSON::TJValueObject strict_root(strict_opts);
  strict_root.set_boolean("b", true);
  strict_root.set_number("n", 1);
  strict_root.set_string("s", "abc");

  const auto* strict_boolean = strict_root.try_get_value("b");
  ASSERT_NE(nullptr, strict_boolean);
  ASSERT_THROW((void)strict_boolean->get_number(), TinyJSON::TJParseException);

  const auto* strict_number = strict_root.try_get_value("n");
  ASSERT_NE(nullptr, strict_number);
  ASSERT_THROW((void)strict_number->get_string(), TinyJSON::TJParseException);

  const auto* strict_string = strict_root.try_get_value("s");
  ASSERT_NE(nullptr, strict_string);
  ASSERT_THROW((void)strict_string->get_boolean(), TinyJSON::TJParseException);

  // A parent created with default options gives non-strict children.
  TinyJSON::TJValueObject relaxed_root;
  relaxed_root.set_boolean("b", true);
  const auto* relaxed_boolean = relaxed_root.try_get_value("b");
  ASSERT_NE(nullptr, relaxed_boolean);
  ASSERT_NO_THROW(ASSERT_EQ(1, relaxed_boolean->get_number()));
}

TEST(TestPerformanceP6, MinifySkipsTrailingCommentsWithoutTrailingComma)
{
  TinyJSON::TJValue* object_root = TinyJSON::TJ::parse5(R"({"a":1, "b":2 /*x*/})");
  ASSERT_NE(nullptr, object_root);
  ASSERT_STREQ("{\"a\":1,\"b\":2}", object_root->dump(TinyJSON::formatting::minify));
  delete object_root;

  TinyJSON::TJValue* array_root = TinyJSON::TJ::parse5("[1, 2 /*x*/]");
  ASSERT_NE(nullptr, array_root);
  ASSERT_STREQ("[1,2]", array_root->dump(TinyJSON::formatting::minify));
  delete array_root;

  // Only comments left after the first item, (several of them).
  TinyJSON::TJValue* multiple_root = TinyJSON::TJ::parse5("[1 /*x*/ /*y*/]");
  ASSERT_NE(nullptr, multiple_root);
  ASSERT_STREQ("[1]", multiple_root->dump(TinyJSON::formatting::minify));
  delete multiple_root;
}

TEST(TestPerformanceP6, IndentedKeepsTrailingCommentsWithSeparator)
{
  TinyJSON::TJValue* object_root = TinyJSON::TJ::parse5(R"({"a":1, "b":2 /*x*/})");
  ASSERT_NE(nullptr, object_root);
  ASSERT_STREQ(
    "{\n"
    "  \"a\": 1,\n"
    "  \"b\": 2,\n"
    "  /*x*/\n"
    "}",
    object_root->dump(TinyJSON::formatting::indented));
  delete object_root;

  TinyJSON::TJValue* array_root = TinyJSON::TJ::parse5("[1, 2 /*x*/]");
  ASSERT_NE(nullptr, array_root);
  ASSERT_STREQ(
    "[\n"
    "  1,\n"
    "  2,\n"
    "  /*x*/\n"
    "]",
    array_root->dump(TinyJSON::formatting::indented));
  delete array_root;
}

TEST(TestPerformanceP6, DumpLoneCommentInMinifyIsEmpty)
{
  TinyJSON::TJValueComment comment("// x");
  const char* minified = comment.dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, minified);
  ASSERT_STREQ("", minified);
}

TEST(TestPerformanceP6, DumpExponentWithMinimumIntExponent)
{
  TinyJSON::TJValueNumberExponent value(1ULL, 0ULL, 0u, std::numeric_limits<int>::min(), false);
  ASSERT_STREQ("1e-2147483648", value.dump(TinyJSON::formatting::minify));

  TinyJSON::TJValueNumberExponent max_value(1ULL, 0ULL, 0u, std::numeric_limits<int>::max(), true);
  ASSERT_STREQ("-1e+2147483647", max_value.dump(TinyJSON::formatting::minify));
}

TEST(TestPerformanceP6, DumpEscapedStringAcrossBufferResize)
{
  // The initial dump buffer is 256 characters, put the escapes either side of that boundary.
  const std::string padding(300, 'a');
  const std::string raw = padding + "\"\\\n" + padding + "\t";
  TinyJSON::TJValueString value(raw.c_str());

  const std::string expected = "\"" + padding + "\\\"\\\\\\n" + padding + "\\t\"";
  ASSERT_STREQ(expected.c_str(), value.dump(TinyJSON::formatting::minify));
}

static std::string make_nested_arrays_json(int depth)
{
  std::string json;
  for (int i = 0; i < depth; ++i)
  {
    json += "[";
  }
  json += "1";
  for (int i = 0; i < depth; ++i)
  {
    json += "]";
  }
  return json;
}

static std::string make_indent(const std::string& indent, int depth)
{
  std::string result;
  for (int i = 0; i < depth; ++i)
  {
    result += indent;
  }
  return result;
}

static std::string make_expected_nested_arrays_dump(int current_depth, int total_depth, const std::string& indent)
{
  if (current_depth == total_depth)
  {
    return "1";
  }
  return "[\n"
    + make_indent(indent, current_depth + 1)
    + make_expected_nested_arrays_dump(current_depth + 1, total_depth, indent)
    + "\n"
    + make_indent(indent, current_depth)
    + "]";
}

TEST(TestPerformanceP6, DumpDeepNestingWithMultiCharacterIndent)
{
  const int depth = 50;
  const std::string indent = "    ";
  const std::string json = make_nested_arrays_json(depth);

  TinyJSON::TJValue* root = TinyJSON::TJ::parse(json.c_str());
  ASSERT_NE(nullptr, root);

  const std::string expected = make_expected_nested_arrays_dump(0, depth, indent);
  ASSERT_STREQ(expected.c_str(), root->dump(TinyJSON::formatting::indented, indent.c_str()));
  ASSERT_STREQ(json.c_str(), root->dump(TinyJSON::formatting::minify));
  delete root;
}

TEST(TestPerformanceP8, HexPowerOf16Boundaries)
{
  // 16 hex digits, the top digit is at power 15, (the largest supported by fast_power_of_16).
  TinyJSON::TJValue* max_value = TinyJSON::TJ::parse5("0x7FFFFFFFFFFFFFFF");
  ASSERT_NE(nullptr, max_value);
  ASSERT_EQ(std::numeric_limits<long long>::max(), max_value->get_number());
  delete max_value;

  TinyJSON::TJValue* top_digit = TinyJSON::TJ::parse5("0x1000000000000000");
  ASSERT_NE(nullptr, top_digit);
  ASSERT_EQ(1152921504606846976LL, top_digit->get_number());
  delete top_digit;

  TinyJSON::TJValue* small_value = TinyJSON::TJ::parse5("0x10");
  ASSERT_NE(nullptr, small_value);
  ASSERT_EQ(16, small_value->get_number());
  delete small_value;
}

TEST(TestPerformanceP11, InlineSmallArrayMoveCopyAndReuse)
{
  // Move-construct an inline array (<= 4 elements), then reuse the moved-from source.
  TinyJSON::TJValueArray small_src;
  small_src.add_number(10);
  small_src.add_number(20);
  small_src.add_number(30);
  small_src.add_number(40);
  ASSERT_EQ(4u, small_src.get_number_of_items());

  TinyJSON::TJValueArray moved_target(std::move(small_src));
  ASSERT_EQ(0u, small_src.get_number_of_items());
  ASSERT_EQ(4u, moved_target.get_number_of_items());

  // Reusing the moved-from source must not corrupt moved_target.
  small_src.add_number(999);
  ASSERT_EQ(1u, small_src.get_number_of_items());
  ASSERT_EQ(999, small_src.at(0)->get_number());
  ASSERT_EQ(10, moved_target.at(0)->get_number());
  ASSERT_EQ(20, moved_target.at(1)->get_number());
  ASSERT_EQ(30, moved_target.at(2)->get_number());
  ASSERT_EQ(40, moved_target.at(3)->get_number());

  // Move-assign inline -> heap and heap -> inline.
  TinyJSON::TJValueArray heap_arr;
  for (int i = 0; i < 12; ++i)
  {
    heap_arr.add_number(i);
  }
  ASSERT_EQ(12u, heap_arr.get_number_of_items());

  // Inline -> heap target
  heap_arr = std::move(moved_target);
  ASSERT_EQ(4u, heap_arr.get_number_of_items());
  ASSERT_EQ(0u, moved_target.get_number_of_items());
  ASSERT_EQ(40, heap_arr.at(3)->get_number());

  // Grow moved_target to heap, then move-assign heap -> inline target
  for (int i = 0; i < 10; ++i)
  {
    moved_target.add_number(i * 2);
  }
  heap_arr = std::move(moved_target);
  ASSERT_EQ(10u, heap_arr.get_number_of_items());
  ASSERT_EQ(0u, moved_target.get_number_of_items());
  ASSERT_EQ(18, heap_arr.at(9)->get_number());
}

TEST(TestPerformanceP11, InlineToHeapTransitionReserveAndRemove)
{
  TinyJSON::TJValueArray arr;
  std::vector<long long> batch = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
  arr.add_numbers(batch);
  ASSERT_EQ(10u, arr.get_number_of_items());
  for (int i = 0; i < 10; ++i)
  {
    ASSERT_EQ(i + 1, arr.at(i)->get_number());
  }

  // Copy construct, copy assign, and clone across heap-backed array.
  TinyJSON::TJValueArray copied(arr);
  TinyJSON::TJValueArray assigned;
  assigned.add_number(42);
  assigned = copied;
  TinyJSON::TJValue* cloned = arr.clone();
  ASSERT_NE(nullptr, cloned);
  const auto* cloned_arr = dynamic_cast<const TinyJSON::TJValueArray*>(cloned);
  ASSERT_NE(nullptr, cloned_arr);
  ASSERT_EQ(10u, assigned.get_number_of_items());
  ASSERT_EQ(10u, cloned_arr->get_number_of_items());
  ASSERT_EQ(10, cloned_arr->at(9)->get_number());
  delete cloned;

  // Remove down past the inline threshold and verify remaining values.
  for (int i = 0; i < 7; ++i)
  {
    arr.remove_at(0);
  }
  ASSERT_EQ(3u, arr.get_number_of_items());
  ASSERT_EQ(8, arr.at(0)->get_number());
  ASSERT_EQ(9, arr.at(1)->get_number());
  ASSERT_EQ(10, arr.at(2)->get_number());
}

TEST(TestPerformanceP11, ParsedSmallAndLargeArraysAndErrors)
{
  // Small 2-element coordinate pairs (inline path) inside a larger outer array (heap path).
  TinyJSON::TJValue* root = TinyJSON::TJ::parse("[[1.5,2.5],[3.5,4.5],[5.5,6.5],[7.5,8.5],[9.5,10.5],[11.5,12.5]]");
  ASSERT_NE(nullptr, root);
  const auto* outer = dynamic_cast<const TinyJSON::TJValueArray*>(root);
  ASSERT_NE(nullptr, outer);
  ASSERT_EQ(6u, outer->get_number_of_items());
  for (int i = 0; i < 6; ++i)
  {
    const auto* pair = dynamic_cast<const TinyJSON::TJValueArray*>(outer->at(i));
    ASSERT_NE(nullptr, pair);
    ASSERT_EQ(2u, pair->get_number_of_items());
    ASSERT_DOUBLE_EQ(i * 2.0 + 1.5, static_cast<double>(pair->at(0)->get_float()));
    ASSERT_DOUBLE_EQ(i * 2.0 + 2.5, static_cast<double>(pair->at(1)->get_float()));
  }
  delete root;

  // Malformed arrays (both inline count and heap count) must fail cleanly without leaking.
  ASSERT_EQ(nullptr, TinyJSON::TJ::parse("[1, 2, ]"));
  ASSERT_EQ(nullptr, TinyJSON::TJ::parse("[1, 2, 3, 4, 5, 6, 7, 8 9]"));
}

TEST(TestPerformanceP12, InlineSmallObjectMoveCopyAndReuse)
{
  // Build an 8-key inline object (at the exact inline/hash boundary).
  TinyJSON::TJValueObject src;
  for (int i = 0; i < 8; ++i)
  {
    const std::string key = "k" + std::to_string(i);
    src.set_number(key.c_str(), i * 10);
  }
  ASSERT_EQ(8u, src.get_number_of_items());

  // Move-construct from inline storage, then reuse the moved-from object.
  TinyJSON::TJValueObject moved(std::move(src));
  ASSERT_EQ(0u, src.get_number_of_items());
  ASSERT_EQ(8u, moved.get_number_of_items());

  src.set_number("fresh", 777);
  ASSERT_EQ(1u, src.get_number_of_items());
  ASSERT_EQ(777, src.get_number("fresh"));

  for (int i = 0; i < 8; ++i)
  {
    const std::string key = "k" + std::to_string(i);
    const std::string upper_key = "K" + std::to_string(i);
    ASSERT_EQ(i * 10, moved.get_number(key.c_str(), true));
    ASSERT_EQ(i * 10, moved.get_number(upper_key.c_str(), false));
  }

  // Move-assign inline -> heap and heap -> inline.
  TinyJSON::TJValueObject heap_obj;
  for (int i = 0; i < 20; ++i)
  {
    const std::string key = "h" + std::to_string(i);
    heap_obj.set_number(key.c_str(), i);
  }
  // Build lazy CI table on heap_obj before moving.
  ASSERT_EQ(19, heap_obj.get_number("H19", false));

  // Inline -> heap target
  heap_obj = std::move(moved);
  ASSERT_EQ(8u, heap_obj.get_number_of_items());
  ASSERT_EQ(0u, moved.get_number_of_items());
  ASSERT_EQ(70, heap_obj.get_number("k7", true));
  ASSERT_EQ(70, heap_obj.get_number("K7", false));

  // Grow moved to heap + CI table, then move-assign heap -> inline target.
  for (int i = 0; i < 15; ++i)
  {
    const std::string key = "m" + std::to_string(i);
    moved.set_number(key.c_str(), i + 100);
  }
  ASSERT_EQ(114, moved.get_number("M14", false));

  heap_obj = std::move(moved);
  ASSERT_EQ(15u, heap_obj.get_number_of_items());
  ASSERT_EQ(0u, moved.get_number_of_items());
  ASSERT_EQ(114, heap_obj.get_number("m14", true));
  ASSERT_EQ(114, heap_obj.get_number("M14", false));
}

TEST(TestPerformanceP12, HeapObjectCloneAndCopyPreserveHashAndOrder)
{
  TinyJSON::TJValueObject obj;
  for (int i = 0; i < 50; ++i)
  {
    const std::string key = "Field_" + std::to_string(i);
    obj.set_number(key.c_str(), i);
  }

  TinyJSON::TJValueObject copied(obj);
  TinyJSON::TJValueObject assigned;
  assigned.set_number("small", 1);
  assigned = copied;

  TinyJSON::TJValue* cloned = obj.clone();
  ASSERT_NE(nullptr, cloned);
  const auto* cloned_obj = dynamic_cast<const TinyJSON::TJValueObject*>(cloned);
  ASSERT_NE(nullptr, cloned_obj);

  ASSERT_EQ(50u, copied.get_number_of_items());
  ASSERT_EQ(50u, assigned.get_number_of_items());
  ASSERT_EQ(50u, cloned_obj->get_number_of_items());

  for (int i = 0; i < 50; ++i)
  {
    const std::string key = "Field_" + std::to_string(i);
    const std::string lower = "field_" + std::to_string(i);
    ASSERT_STREQ(key.c_str(), assigned.at(i)->name());
    ASSERT_EQ(i, assigned.get_number(key.c_str(), true));
    ASSERT_EQ(i, assigned.get_number(lower.c_str(), false));
    ASSERT_EQ(i, cloned_obj->get_number(key.c_str(), true));
    ASSERT_EQ(i, cloned_obj->get_number(lower.c_str(), false));
  }
  delete cloned;
}

TEST(TestPerformanceP12, ParsedSmallAndLargeObjectsAndErrors)
{
  // Parse small nested objects (inline path) and a larger object (heap + hash path) with a duplicate key.
  std::string json = "{";
  for (int i = 0; i < 12; ++i)
  {
    json += "\"k" + std::to_string(i) + "\":{\"a\":1,\"b\":2},";
  }
  json += "\"k0\":{\"a\":99,\"b\":100}}";

  int trace_count = 0;
  TinyJSON::parse_options opts = {};
  opts.callback_function = [&trace_count](TinyJSON::parse_options::message_type type, const char*, int, int)
  {
    if (type == TinyJSON::parse_options::message_type::trace)
    {
      ++trace_count;
    }
  };

  TinyJSON::TJValue* root = TinyJSON::TJ::parse(json.c_str(), opts);
  ASSERT_NE(nullptr, root);
  ASSERT_EQ(1, trace_count);
  const auto* obj = dynamic_cast<const TinyJSON::TJValueObject*>(root);
  ASSERT_NE(nullptr, obj);
  ASSERT_EQ(12u, obj->get_number_of_items());
  const auto* k0 = dynamic_cast<const TinyJSON::TJValueObject*>(obj->try_get_value("k0"));
  ASSERT_NE(nullptr, k0);
  ASSERT_EQ(99, k0->get_number("a"));
  ASSERT_EQ(100, k0->get_number("b"));
  delete root;

  // Malformed objects (inline and heap counts) must fail cleanly without leaking.
  ASSERT_EQ(nullptr, TinyJSON::TJ::parse("{\"a\":1,\"b\":}"));
  ASSERT_EQ(nullptr, TinyJSON::TJ::parse("{\"k0\":0,\"k1\":1,\"k2\":2,\"k3\":3,\"k4\":4,\"k5\":5,\"k6\":6,\"k7\":7,\"k8\":8,\"k9\":}"));
}

TEST(TestPerformanceP9, DefaultParseAndParse5UseDefaultBehaviourAndAllowSetParseOptions)
{
  // 1-arg TJ::parse uses the zero-atomic default options path.
  TinyJSON::TJValue* root = TinyJSON::TJ::parse(R"({"nested":{"num":42,"arr":[1,2,3],"flag":true,"empty":null,"text":"hello"}})");
  ASSERT_NE(nullptr, root);
  auto* obj = dynamic_cast<TinyJSON::TJValueObject*>(root);
  ASSERT_NE(nullptr, obj);
  const auto* nested = dynamic_cast<const TinyJSON::TJValueObject*>(obj->try_get_value("nested"));
  ASSERT_NE(nullptr, nested);
  ASSERT_EQ(42, nested->get_number("num"));
  ASSERT_STREQ("hello", nested->get_string("text"));

  // Default options are non-throwing and non-strict.
  ASSERT_NO_THROW(nested->get_number("missing"));
  ASSERT_EQ(0, nested->get_number("missing"));

  // Calling set_parse_options later must still allocate and propagate options to all descendants.
  int error_count = 0;
  TinyJSON::parse_options strict_opts = {};
  strict_opts.strict = true;
  strict_opts.throw_exception = true;
  strict_opts.callback_function = [&error_count](TinyJSON::parse_options::message_type type, const char*, int, int)
  {
    if (type == TinyJSON::parse_options::message_type::error || type == TinyJSON::parse_options::message_type::fatal)
    {
      ++error_count;
    }
  };
  root->set_parse_options(strict_opts);
  ASSERT_THROW(nested->get_number("missing"), TinyJSON::TJParseException);
  ASSERT_GT(error_count, 0);
  delete root;

  // 1-arg TJ::parse5 uses the zero-atomic default JSON5 options path.
  TinyJSON::TJValue* root5 = TinyJSON::TJ::parse5("{ /* comment */ unquoted: 'val', hex: 0x10, trailing: [1, 2,], }");
  ASSERT_NE(nullptr, root5);
  auto* obj5 = dynamic_cast<TinyJSON::TJValueObject*>(root5);
  ASSERT_NE(nullptr, obj5);
  ASSERT_STREQ("val", obj5->get_string("unquoted"));
  ASSERT_EQ(16, obj5->get_number("hex"));
  ASSERT_NO_THROW(obj5->get_number("missing"));
  root5->set_parse_options(strict_opts);
  ASSERT_THROW(obj5->get_number("missing"), TinyJSON::TJParseException);
  delete root5;
}

TEST(TestPerformanceP9, ExplicitParseOptionsRetainedAfterScopeExit)
{
  int callback_count = 0;
  TinyJSON::TJValue* root = nullptr;
  TinyJSON::TJValue* root5 = nullptr;
  {
    TinyJSON::parse_options opts = {};
    opts.strict = true;
    opts.throw_exception = true;
    opts.callback_function = [&callback_count](TinyJSON::parse_options::message_type, const char*, int, int)
    {
      ++callback_count;
    };
    root = TinyJSON::TJ::parse(R"({"child":{"value":7}})", opts);
    root5 = TinyJSON::TJ::parse5("{ child: { value: 9, }, }", opts);
  }
  ASSERT_NE(nullptr, root);
  ASSERT_NE(nullptr, root5);

  const auto* child = dynamic_cast<const TinyJSON::TJValueObject*>(dynamic_cast<const TinyJSON::TJValueObject*>(root)->try_get_value("child"));
  const auto* child5 = dynamic_cast<const TinyJSON::TJValueObject*>(dynamic_cast<const TinyJSON::TJValueObject*>(root5)->try_get_value("child"));
  ASSERT_NE(nullptr, child);
  ASSERT_NE(nullptr, child5);
  ASSERT_EQ(7, child->get_number("value"));
  ASSERT_EQ(9, child5->get_number("value"));

  ASSERT_THROW(child->get_number("absent"), TinyJSON::TJParseException);
  ASSERT_THROW(child5->get_number("absent"), TinyJSON::TJParseException);
  ASSERT_GE(callback_count, 2);

  delete root;
  delete root5;
}

TEST(TestPerformanceP9, IsValidAndParseFileDefaultAndExplicitOverloads)
{
  // 1-arg is_valid
  ASSERT_TRUE(TinyJSON::TJ::is_valid(R"({"a":[1,2,3],"b":"ok"})"));
  ASSERT_FALSE(TinyJSON::TJ::is_valid("{invalid}"));
  ASSERT_FALSE(TinyJSON::TJ::is_valid("{unquoted: 1}"));

  // 2-arg is_valid with custom specification, callback, and throw_exception
  TinyJSON::parse_options json5_opts = {};
  json5_opts.specification = TinyJSON::parse_options::json5_1_0_0;
  ASSERT_TRUE(TinyJSON::TJ::is_valid("{unquoted: 1, /* c */ }", json5_opts));

  int error_or_fatal_count = 0;
  TinyJSON::parse_options throwing_opts = {};
  throwing_opts.strict = true;
  throwing_opts.throw_exception = true;
  throwing_opts.callback_function = [&error_or_fatal_count](TinyJSON::parse_options::message_type type, const char*, int, int)
  {
    if (type == TinyJSON::parse_options::message_type::error || type == TinyJSON::parse_options::message_type::fatal)
    {
      ++error_or_fatal_count;
    }
  };
  ASSERT_THROW(TinyJSON::TJ::is_valid("{bad}", throwing_opts), TinyJSON::TJParseException);
  ASSERT_EQ(1, error_or_fatal_count);

  // 1-arg and 2-arg parse_file
  const char* temp_path = "test_p9_parse_file.json";
  TinyJSON::TJValueObject to_write;
  to_write.set_number("count", 123);
  to_write.set_string("name", "p9");
  ASSERT_TRUE(TinyJSON::TJ::write_file(temp_path, to_write));

  TinyJSON::TJValue* parsed_default = TinyJSON::TJ::parse_file(temp_path);
  ASSERT_NE(nullptr, parsed_default);
  const auto* obj_default = dynamic_cast<const TinyJSON::TJValueObject*>(parsed_default);
  ASSERT_NE(nullptr, obj_default);
  ASSERT_EQ(123, obj_default->get_number("count"));
  ASSERT_STREQ("p9", obj_default->get_string("name"));
  ASSERT_NO_THROW(obj_default->get_number("missing"));
  delete parsed_default;

  TinyJSON::TJValue* parsed_explicit = TinyJSON::TJ::parse_file(temp_path, throwing_opts);
  ASSERT_NE(nullptr, parsed_explicit);
  const auto* obj_explicit = dynamic_cast<const TinyJSON::TJValueObject*>(parsed_explicit);
  ASSERT_NE(nullptr, obj_explicit);
  ASSERT_THROW(obj_explicit->get_number("missing"), TinyJSON::TJParseException);
  delete parsed_explicit;

  std::remove(temp_path);

  ASSERT_EQ(nullptr, TinyJSON::TJ::parse_file("definitely_missing_p9_file.json"));
  const int prev_errors = error_or_fatal_count;
  ASSERT_EQ(nullptr, TinyJSON::TJ::parse_file("definitely_missing_p9_file.json", throwing_opts));
  ASSERT_GT(error_or_fatal_count, prev_errors);
  ASSERT_THROW(TinyJSON::TJ::parse_file(nullptr, throwing_opts), TinyJSON::TJParseException);
}

TEST(TestPerformanceP10, DirectFloatAndExponentDumpingEdgeCases)
{
  // Direct float formatting: leading zeros, negatives, zero, very many leading zeros, special JSON5 values.
  TinyJSON::TJValueNumberFloat f1(12, 45, 4, true);
  ASSERT_STREQ("-12.0045", f1.dump(TinyJSON::formatting::minify));
  ASSERT_STREQ("-12.0045", f1.dump_string());

  TinyJSON::TJValueNumberFloat f1_copy(f1);
  TinyJSON::TJValueNumberFloat f1_assigned(0.0L);
  f1_assigned = f1_copy;
  TinyJSON::TJValueNumberFloat f1_moved(std::move(f1_copy));
  ASSERT_STREQ("-12.0045", f1_assigned.dump(TinyJSON::formatting::minify));
  ASSERT_STREQ("-12.0045", f1_moved.dump(TinyJSON::formatting::minify));

  // Float with > 64 leading fractional zeros (must format directly into dump buffer without fixed-size overflow).
  TinyJSON::TJValueNumberFloat f_tiny(0, 7, 70, false);
  const std::string expected_tiny = "0." + std::string(69, '0') + "7";
  ASSERT_STREQ(expected_tiny.c_str(), f_tiny.dump(TinyJSON::formatting::minify));

  // NaN / Infinity / -Infinity
  TinyJSON::TJValueNumberFloat f_nan(std::numeric_limits<long double>::quiet_NaN());
  TinyJSON::TJValueNumberFloat f_inf(std::numeric_limits<long double>::infinity());
  TinyJSON::TJValueNumberFloat f_ninf(-std::numeric_limits<long double>::infinity());
  ASSERT_STREQ("NaN", f_nan.dump(TinyJSON::formatting::minify));
  ASSERT_STREQ("Infinity", f_inf.dump(TinyJSON::formatting::minify));
  ASSERT_STREQ("-Infinity", f_ninf.dump(TinyJSON::formatting::minify));

  // Direct exponent formatting: with/without fraction, leading zeros, positive/negative/zero exponent.
  TinyJSON::TJValueNumberExponent e1(12, 45, 4, 12, true);
  ASSERT_STREQ("-12.0045e+12", e1.dump(TinyJSON::formatting::minify));
  TinyJSON::TJValueNumberExponent e2(5, 0, 0, -3, false);
  ASSERT_STREQ("5e-3", e2.dump(TinyJSON::formatting::minify));
  TinyJSON::TJValueNumberExponent e3(1, 25, 2, 0, false);
  ASSERT_STREQ("1.25e+0", e3.dump(TinyJSON::formatting::minify));

  TinyJSON::TJValueNumberExponent e1_copy(e1);
  TinyJSON::TJValueNumberExponent e1_moved(std::move(e1_copy));
  ASSERT_STREQ("-12.0045e+12", e1_moved.dump(TinyJSON::formatting::minify));

  // 2-digit lookup table integer boundaries (0, 1-digit, 2-digit, 3-digit, max uint64, min/max int64).
  TinyJSON::TJValueNumberInt i_zero(0ULL, false);
  TinyJSON::TJValueNumberInt i_one(7ULL, false);
  TinyJSON::TJValueNumberInt i_two(42ULL, true);
  TinyJSON::TJValueNumberInt i_three(105ULL, false);
  TinyJSON::TJValueNumberInt i_max(18446744073709551615ULL, false);
  TinyJSON::TJValueNumberInt i_llmin(9223372036854775808ULL, true);
  ASSERT_STREQ("0", i_zero.dump(TinyJSON::formatting::minify));
  ASSERT_STREQ("7", i_one.dump(TinyJSON::formatting::minify));
  ASSERT_STREQ("-42", i_two.dump(TinyJSON::formatting::minify));
  ASSERT_STREQ("105", i_three.dump(TinyJSON::formatting::minify));
  ASSERT_STREQ("18446744073709551615", i_max.dump(TinyJSON::formatting::minify));
  ASSERT_STREQ("-9223372036854775808", i_llmin.dump(TinyJSON::formatting::minify));
}

TEST(TestPerformanceP13, DeepIndentationCacheBoundaryAndCustomIndents)
{
  // Build a nested array of depth 40 (80 chars of 2-space indent, crossing the 64-char indent cache).
  std::string deep_json;
  for (int i = 0; i < 40; ++i)
  {
    deep_json += "{\"a\":[";
  }
  deep_json += "1";
  for (int i = 0; i < 40; ++i)
  {
    deep_json += "]}";
  }

  TinyJSON::parse_options opts = {};
  opts.max_depth = 100;
  TinyJSON::TJValue* root = TinyJSON::TJ::parse(deep_json.c_str(), opts);
  ASSERT_NE(nullptr, root);

  // Minified round-trip
  ASSERT_STREQ(deep_json.c_str(), root->dump(TinyJSON::formatting::minify));

  // Default 2-space indent (depth 80 -> 160 spaces, multi-chunk cache copy)
  const char* dumped_2 = root->dump(TinyJSON::formatting::indented, "  ");
  ASSERT_NE(nullptr, dumped_2);
  TinyJSON::TJValue* reparsed_2 = TinyJSON::TJ::parse(dumped_2, opts);
  ASSERT_NE(nullptr, reparsed_2);
  ASSERT_STREQ(deep_json.c_str(), reparsed_2->dump(TinyJSON::formatting::minify));
  delete reparsed_2;

  // 1-char tab indent
  const char* dumped_tab = root->dump(TinyJSON::formatting::indented, "\t");
  ASSERT_NE(nullptr, dumped_tab);
  TinyJSON::TJValue* reparsed_tab = TinyJSON::TJ::parse(dumped_tab, opts);
  ASSERT_NE(nullptr, reparsed_tab);
  ASSERT_STREQ(deep_json.c_str(), reparsed_tab->dump(TinyJSON::formatting::minify));
  delete reparsed_tab;

  // 3-char indent (non-power-of-2 cache tile size: 63)
  const char* dumped_3 = root->dump(TinyJSON::formatting::indented, "   ");
  ASSERT_NE(nullptr, dumped_3);
  TinyJSON::TJValue* reparsed_3 = TinyJSON::TJ::parse(dumped_3, opts);
  ASSERT_NE(nullptr, reparsed_3);
  ASSERT_STREQ(deep_json.c_str(), reparsed_3->dump(TinyJSON::formatting::minify));
  delete reparsed_3;

  // Custom indent longer than the 64-char cache (exercises uncached fallback cleanly)
  const std::string long_indent(70, ' ');
  TinyJSON::TJValueObject simple;
  simple.set_number("x", 1);
  const char* dumped_long = simple.dump(TinyJSON::formatting::indented, long_indent.c_str());
  ASSERT_NE(nullptr, dumped_long);
  const std::string expected_long = "{\n" + long_indent + "\"x\": 1\n}";
  ASSERT_STREQ(expected_long.c_str(), dumped_long);

  delete root;
}

TEST(TestPerformanceP13, StringEscapingTableAndUnescapedFastPath)
{
  TinyJSON::TJValueObject obj;
  obj.set_string("empty", "");
  obj.set_string("plain", "Hello, world! 0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ");
  obj.set_string("all_escapes", "\"\\/\b\f\n\r\t");
  obj.set_string("mixed", "start\"mid\\end/line\n\ttab\r\b\f!");
  const std::string long_plain(1500, 'a');
  const std::string long_escaped = std::string(600, 'b') + "\"\\\n" + std::string(600, 'c');
  obj.set_string("long_plain", long_plain.c_str());
  obj.set_string("long_escaped", long_escaped.c_str());

  const char* dumped = obj.dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, dumped);

  TinyJSON::TJValue* reparsed = TinyJSON::TJ::parse(dumped);
  ASSERT_NE(nullptr, reparsed);
  const auto* reparsed_obj = dynamic_cast<const TinyJSON::TJValueObject*>(reparsed);
  ASSERT_NE(nullptr, reparsed_obj);
  ASSERT_STREQ("", reparsed_obj->get_string("empty"));
  ASSERT_STREQ("Hello, world! 0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ", reparsed_obj->get_string("plain"));
  ASSERT_STREQ("\"\\/\b\f\n\r\t", reparsed_obj->get_string("all_escapes"));
  ASSERT_STREQ("start\"mid\\end/line\n\ttab\r\b\f!", reparsed_obj->get_string("mixed"));
  ASSERT_STREQ(long_plain.c_str(), reparsed_obj->get_string("long_plain"));
  ASSERT_STREQ(long_escaped.c_str(), reparsed_obj->get_string("long_escaped"));

  // dump_string() must emit raw unescaped text without quotes and properly null-terminated.
  TinyJSON::TJValueString s("raw\"text\\here");
  ASSERT_STREQ("raw\"text\\here", s.dump_string());

  delete reparsed;
}






