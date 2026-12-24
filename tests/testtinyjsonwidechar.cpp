// Licensed to Florent Guelfucci under one or more agreements.
// Florent Guelfucci licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.

// Tests for the TJ_USE_CHAR != 1 builds, (char8_t, char16_t and char32_t).
// This file is built in its own executable, together with its own copy of TinyJSON.cpp,
// because TJ_USE_CHAR changes the signature of every class.
// It only covers the code paths that differ from the char build.
#include <gtest/gtest.h>
#include <cstdio>
#include <memory>
#include <string>
#include <vector>

#include "../src/TinyJSON.h"

// In a char build, (for example when every tests/*.cpp file is compiled together), this file is empty.
#if TJ_USE_CHAR != 1

using tjstring = std::basic_string<TJCHAR>;

/// <summary>
/// Convert a TJCHAR string to printable ASCII so gtest can show it when a test fails.
/// </summary>
static std::string to_printable(const TJCHAR* value)
{
  if (nullptr == value)
  {
    return "<nullptr>";
  }
  std::string result;
  for (const TJCHAR* p = value; *p != 0; ++p)
  {
    const unsigned long code_unit = static_cast<unsigned long>(*p);
    if (code_unit >= 0x20 && code_unit <= 0x7E)
    {
      result += static_cast<char>(code_unit);
    }
    else
    {
      char escaped[16] = {};
      std::snprintf(escaped, sizeof(escaped), "\\u%04lx", code_unit);
      result += escaped;
    }
  }
  return result;
}

static ::testing::AssertionResult tjchar_equal(const TJCHAR* expected, const TJCHAR* actual)
{
  if (nullptr != expected && nullptr != actual && tjstring(expected) == tjstring(actual))
  {
    return ::testing::AssertionSuccess();
  }
  return ::testing::AssertionFailure()
    << "expected: \"" << to_printable(expected) << "\"\n"
    << "  actual: \"" << to_printable(actual) << "\"";
}

static tjstring to_tjstring(const std::string& ascii)
{
  tjstring result;
  for (const char c : ascii)
  {
    result += static_cast<TJCHAR>(static_cast<unsigned char>(c));
  }
  return result;
}

/// <summary>
/// Callback functor that records every message it is given.
/// </summary>
struct message_recorder
{
public:
  explicit message_recorder(std::vector<tjstring>* messages) :
    _messages(messages)
  {
  }

  void operator()(TinyJSON::parse_options::message_type, const TJCHAR* message, int, int) const
  {
    _messages->push_back(nullptr == message ? tjstring() : tjstring(message));
  }

private:
  std::vector<tjstring>* _messages;
};

static TinyJSON::parse_options make_recording_options(std::vector<tjstring>* messages, bool strict, bool throw_exception)
{
  TinyJSON::parse_options options = {};
  options.strict = strict;
  options.throw_exception = throw_exception;
  options.callback_function = message_recorder(messages);
  return options;
}

TEST(TestWideChar, TJCharMatchesTheBuild)
{
#if TJ_USE_CHAR == 8
  ASSERT_EQ(1u, sizeof(TJCHAR));
#elif TJ_USE_CHAR == 16
  ASSERT_EQ(2u, sizeof(TJCHAR));
#elif TJ_USE_CHAR == 32
  ASSERT_EQ(4u, sizeof(TJCHAR));
#endif
}

TEST(TestWideChar, CaseSensitiveKeysOnLinearAndHashPath)
{
  TinyJSON::TJValueObject obj;

  // Keys that only differ above 0x7F must stay distinct.
  obj.set_number(TJCHARPREFIX("\u00e9t\u00e9"), 1);
  obj.set_number(TJCHARPREFIX("\u00c9t\u00e9"), 2);
  ASSERT_EQ(2u, obj.get_number_of_items());
  ASSERT_EQ(1, obj.get_number(TJCHARPREFIX("\u00e9t\u00e9"), true));
  ASSERT_EQ(2, obj.get_number(TJCHARPREFIX("\u00c9t\u00e9"), true));

  // Cross the small-object threshold so the hash table, (and its unsigned hashing), is used.
  for (int i = 0; i < 20; ++i)
  {
    const tjstring key = TJCHARPREFIX("cl\u00e9_") + to_tjstring(std::to_string(i));
    obj.set_number(key.c_str(), i);
  }
  ASSERT_EQ(22u, obj.get_number_of_items());
  ASSERT_EQ(1, obj.get_number(TJCHARPREFIX("\u00e9t\u00e9"), true));
  ASSERT_EQ(2, obj.get_number(TJCHARPREFIX("\u00c9t\u00e9"), true));
  for (int i = 0; i < 20; ++i)
  {
    const tjstring key = TJCHARPREFIX("cl\u00e9_") + to_tjstring(std::to_string(i));
    ASSERT_EQ(i, obj.get_number(key.c_str(), true));
  }

  // Overwrite on the hash path keeps the count and the position.
  obj.set_number(TJCHARPREFIX("cl\u00e9_5"), 555);
  ASSERT_EQ(22u, obj.get_number_of_items());
  ASSERT_EQ(555, obj.get_number(TJCHARPREFIX("cl\u00e9_5"), true));
  ASSERT_TRUE(tjchar_equal(TJCHARPREFIX("cl\u00e9_5"), obj.at(7)->name()));
}

static void assert_case_insensitive_folds_ascii_only(const TinyJSON::TJValueObject& obj)
{
  // ASCII letters fold.
  ASSERT_EQ(10, obj.get_number(TJCHARPREFIX("mIxEd"), false));

  // Only ASCII is folded, so U+00C9 does not match U+00E9.
  ASSERT_TRUE(obj.has_key(TJCHARPREFIX("\u00e9t\u00e9"), false));
  ASSERT_FALSE(obj.has_key(TJCHARPREFIX("\u00c9T\u00c9"), false));

#if TJ_USE_CHAR != 8
  // U+0141 has 'A' as its low byte, it must never be folded to 'a'.
  ASSERT_FALSE(obj.has_key(TJCHARPREFIX("a"), false));
  ASSERT_TRUE(obj.has_key(TJCHARPREFIX("\u0141"), false));
#endif
}

TEST(TestWideChar, CaseInsensitiveFoldsAsciiOnlyOnLinearPath)
{
  TinyJSON::TJValueObject obj;
  obj.set_number(TJCHARPREFIX("Mixed"), 10);
  obj.set_number(TJCHARPREFIX("\u00e9t\u00e9"), 20);
  obj.set_number(TJCHARPREFIX("\u0141"), 30);
  ASSERT_EQ(3u, obj.get_number_of_items());
  assert_case_insensitive_folds_ascii_only(obj);
}

TEST(TestWideChar, CaseInsensitiveFoldsAsciiOnlyOnHashPath)
{
  TinyJSON::TJValueObject obj;
  obj.set_number(TJCHARPREFIX("Mixed"), 10);
  obj.set_number(TJCHARPREFIX("\u00e9t\u00e9"), 20);
  obj.set_number(TJCHARPREFIX("\u0141"), 30);
  for (int i = 0; i < 20; ++i)
  {
    const tjstring key = TJCHARPREFIX("pad_") + to_tjstring(std::to_string(i));
    obj.set_number(key.c_str(), i);
  }
  ASSERT_EQ(23u, obj.get_number_of_items());
  assert_case_insensitive_folds_ascii_only(obj);
}

TEST(TestWideChar, StringLengthAndCopy)
{
  tjstring long_text;
  for (int i = 0; i < 500; ++i)
  {
    long_text += TJCHARPREFIX("a\u00e9");
  }

  TinyJSON::TJValueString original(long_text.c_str());
  ASSERT_TRUE(tjchar_equal(long_text.c_str(), original.raw_value()));

  TinyJSON::TJValueString copied(original);
  ASSERT_TRUE(tjchar_equal(long_text.c_str(), copied.raw_value()));

  TinyJSON::TJValueString assigned(TJCHARPREFIX(""));
  assigned = copied;
  ASSERT_TRUE(tjchar_equal(long_text.c_str(), assigned.raw_value()));

  TinyJSON::TJValue* cloned = original.clone();
  ASSERT_TRUE(tjchar_equal(long_text.c_str(), cloned->get_string()));
  delete cloned;

  TinyJSON::TJValueString empty(TJCHARPREFIX(""));
  ASSERT_TRUE(tjchar_equal(TJCHARPREFIX(""), empty.raw_value()));
}

TEST(TestWideChar, DumpEscapingIndentationAndNumbers)
{
  TinyJSON::TJValue* root = TinyJSON::TJ::parse(TJCHARPREFIX("{\"s\":\"a\\\"b\\\\\u00e9\",\"n\":-12,\"f\":3.5,\"arr\":[1,true,null]}"));
  ASSERT_NE(nullptr, root);
  auto* obj = dynamic_cast<TinyJSON::TJValueObject*>(root);
  ASSERT_NE(nullptr, obj);

  const TinyJSON::TJValueNumberExponent exponent(1ULL, 23ULL, 2u, 45, false);
  obj->set(TJCHARPREFIX("e"), static_cast<const TinyJSON::TJValue*>(&exponent));

  ASSERT_TRUE(tjchar_equal(
    TJCHARPREFIX("{\"s\":\"a\\\"b\\\\\u00e9\",\"n\":-12,\"f\":3.5,\"arr\":[1,true,null],\"e\":1.23e+45}"),
    root->dump(TinyJSON::formatting::minify)));

  // Multi-character indent uses the memcpy path, (it must copy sizeof(TJCHAR) bytes per character).
  ASSERT_TRUE(tjchar_equal(
    TJCHARPREFIX("{\n")
    TJCHARPREFIX("    \"s\": \"a\\\"b\\\\\u00e9\",\n")
    TJCHARPREFIX("    \"n\": -12,\n")
    TJCHARPREFIX("    \"f\": 3.5,\n")
    TJCHARPREFIX("    \"arr\": [\n")
    TJCHARPREFIX("        1,\n")
    TJCHARPREFIX("        true,\n")
    TJCHARPREFIX("        null\n")
    TJCHARPREFIX("    ],\n")
    TJCHARPREFIX("    \"e\": 1.23e+45\n")
    TJCHARPREFIX("}"),
    root->dump(TinyJSON::formatting::indented, TJCHARPREFIX("    "))));

  // Single-character indent uses the fill path.
  ASSERT_TRUE(tjchar_equal(
    TJCHARPREFIX("{\n")
    TJCHARPREFIX("\t\"s\": \"a\\\"b\\\\\u00e9\",\n")
    TJCHARPREFIX("\t\"n\": -12,\n")
    TJCHARPREFIX("\t\"f\": 3.5,\n")
    TJCHARPREFIX("\t\"arr\": [\n")
    TJCHARPREFIX("\t\t1,\n")
    TJCHARPREFIX("\t\ttrue,\n")
    TJCHARPREFIX("\t\tnull\n")
    TJCHARPREFIX("\t],\n")
    TJCHARPREFIX("\t\"e\": 1.23e+45\n")
    TJCHARPREFIX("}"),
    root->dump(TinyJSON::formatting::indented, TJCHARPREFIX("\t"))));

  delete root;
}

TEST(TestWideChar, DumpLongEscapedStringAcrossBufferResize)
{
  tjstring padding;
  for (int i = 0; i < 300; ++i)
  {
    padding += TJCHARPREFIX("\u00e9");
  }
  const tjstring raw = padding + TJCHARPREFIX("\"\n") + padding;
  TinyJSON::TJValueString value(raw.c_str());

  const tjstring expected = TJCHARPREFIX("\"") + padding + TJCHARPREFIX("\\\"\\n") + padding + TJCHARPREFIX("\"");
  ASSERT_TRUE(tjchar_equal(expected.c_str(), value.dump(TinyJSON::formatting::minify)));
}

#if TJ_USE_CHAR != 8
TEST(TestWideChar, ParseUnicodeEscapeToSingleCodeUnit)
{
  // char16_t and char32_t store a BMP code point in a single code unit.
  TinyJSON::TJValue* root = TinyJSON::TJ::parse(TJCHARPREFIX("[\"caf\\u00e9\"]"));
  ASSERT_NE(nullptr, root);
  const auto* arr = dynamic_cast<const TinyJSON::TJValueArray*>(root);
  ASSERT_NE(nullptr, arr);
  ASSERT_TRUE(tjchar_equal(TJCHARPREFIX("caf\u00e9"), arr->at(0)->get_string()));
  delete root;
}
#endif

TEST(TestWideChar, StrictErrorsGiveWideCallbackMessages)
{
  std::vector<tjstring> messages;
  const auto options = make_recording_options(&messages, true, true);

  TinyJSON::TJValueObject obj(options);
  obj.set_string(TJCHARPREFIX("s"), TJCHARPREFIX("abc"));

  // The exception message is narrow, but the callback must get the TJCHAR version.
  const TinyJSON::TJValue* value = obj.try_get_value(TJCHARPREFIX("s"));
  ASSERT_NE(nullptr, value);
  ASSERT_THROW((void)value->get_number(), TinyJSON::TJParseException);
  ASSERT_EQ(1u, messages.size());
  ASSERT_TRUE(tjchar_equal(TJCHARPREFIX("The value is not a number!"), messages[0].c_str()));

  // Missing key message is built from TJCHAR parts, (including the key).
  ASSERT_THROW((void)obj.get_number(TJCHARPREFIX("missing")), TinyJSON::TJParseException);
  ASSERT_EQ(2u, messages.size());
  ASSERT_TRUE(tjchar_equal(TJCHARPREFIX("The key 'missing' was not found!"), messages[1].c_str()));
}

TEST(TestWideChar, ParseErrorGivesWideCallbackMessage)
{
  std::vector<tjstring> messages;
  const auto options = make_recording_options(&messages, false, true);

  ASSERT_THROW((void)TinyJSON::TJ::parse(TJCHARPREFIX("// only a comment"), options), TinyJSON::TJParseException);
  ASSERT_FALSE(messages.empty());
  ASSERT_TRUE(tjchar_equal(TJCHARPREFIX("Comments are only allowed in json5_1_0_0 specification."), messages.back().c_str()));
}

TEST(TestWideChar, FileWriteAndReadRoundTrip)
{
  const std::string narrow_path = "tinyjson_wide_round_trip_" + std::to_string(TJ_USE_CHAR) + ".json";
  const tjstring path = to_tjstring(narrow_path);

  TinyJSON::TJValue* root = TinyJSON::TJ::parse(TJCHARPREFIX("{\"k\u00e9y\":\"v\u00e2lue\",\"n\":[1,2,3]}"));
  ASSERT_NE(nullptr, root);
  ASSERT_TRUE(TinyJSON::TJ::write_file(path.c_str(), *root));

  TinyJSON::TJValue* reloaded = TinyJSON::TJ::parse_file(path.c_str());
  std::remove(narrow_path.c_str());
  ASSERT_NE(nullptr, reloaded);
  ASSERT_TRUE(tjchar_equal(root->dump(TinyJSON::formatting::minify), reloaded->dump(TinyJSON::formatting::minify)));

  delete reloaded;
  delete root;
}

TEST(TestWideChar, FileErrorsGiveWideCallbackMessages)
{
  std::vector<tjstring> messages;
  const auto options = make_recording_options(&messages, false, false);

  ASSERT_EQ(nullptr, TinyJSON::TJ::parse_file(TJCHARPREFIX("tinyjson_wide_does_not_exist.json"), options));
  ASSERT_EQ(1u, messages.size());
  ASSERT_TRUE(tjchar_equal(TJCHARPREFIX("File 'tinyjson_wide_does_not_exist.json' could not be found!"), messages[0].c_str()));

  // The directory check used to be char only.
  ASSERT_EQ(nullptr, TinyJSON::TJ::parse_file(TJCHARPREFIX("."), options));
  ASSERT_EQ(2u, messages.size());
  ASSERT_TRUE(tjchar_equal(TJCHARPREFIX("File '.' is a directory!"), messages[1].c_str()));
}

TEST(TestWideChar, BuiltKeysAndStringsAreKept)
{
  const tjstring long_text = to_tjstring(std::string(500, 't'));
  TinyJSON::TJValueObject object;
  object.set_string(TJCHARPREFIX("name"), TJCHARPREFIX("hello"));
  object.set_string(TJCHARPREFIX("long"), long_text.c_str());
  object.set_number(TJCHARPREFIX(""), 1);
  TinyJSON::TJValueArray tags;
  tags.add_string(TJCHARPREFIX("x"));
  object.set(TJCHARPREFIX("tags"), std::move(tags));

  std::unique_ptr<TinyJSON::TJValue> cloned(object.clone());
  const tjstring expected = TJCHARPREFIX("{\"name\":\"hello\",\"long\":\"") + long_text + TJCHARPREFIX("\",\"\":1,\"tags\":[\"x\"]}");
  ASSERT_TRUE(tjchar_equal(expected.c_str(), object.dump(TinyJSON::formatting::minify)));
  ASSERT_TRUE(tjchar_equal(expected.c_str(), cloned->dump(TinyJSON::formatting::minify)));
  ASSERT_TRUE(tjchar_equal(TJCHARPREFIX("long"), object.at(1)->name()));

  std::unique_ptr<TinyJSON::TJValue> parsed(TinyJSON::TJ::parse(expected.c_str()));
  ASSERT_NE(nullptr, parsed);
  ASSERT_TRUE(tjchar_equal(expected.c_str(), parsed->dump(TinyJSON::formatting::minify)));
}

#endif // TJ_USE_CHAR != 1
