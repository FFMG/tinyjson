// Licensed to Florent Guelfucci under one or more agreements.
// Florent Guelfucci licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.
#include <gtest/gtest.h>
#define TJ_USE_CHAR 1
#include "../src/TinyJSON.h"

TEST(TestStrings, StringIsAfterMissingColon) {
  auto json = TinyJSON::TJ::parse(R"(
    {
      "a" "b"
    }
    )"
  );
  ASSERT_EQ(nullptr, json);
}

TEST(TestStrings, TheStringNameValueIsSaved) {
  auto json = TinyJSON::TJ::parse(R"(
{
  "Hello" : "World"
}
)"
);
  ASSERT_NE(nullptr, json);

  auto jobject = dynamic_cast<TinyJSON::TJValueObject*>(json);
  ASSERT_NE(nullptr, jobject);

  ASSERT_STREQ(jobject->try_get_string("Hello"), "World");

  delete json;
}

TEST(TestStrings, TheStringNameValueIsSavedMultiLine) {
  auto json = TinyJSON::TJ::parse(R"(
{
  "Hello" 
    : 
  "World"
}
)"
);
  ASSERT_NE(nullptr, json);
  auto jobject = dynamic_cast<TinyJSON::TJValueObject*>(json);
  ASSERT_NE(nullptr, jobject);

  ASSERT_STREQ(jobject->try_get_string("Hello"), "World");

  delete json;
}

TEST(TestStrings, TheStringNameValueIsSavedNultiplItems) {
  auto json = TinyJSON::TJ::parse(R"(
{
  "a name" : "a value",
  "b name" : "b value",
  "c name" : "c value"
}
)"
);
  ASSERT_NE(nullptr, json);
  auto jobject = dynamic_cast<TinyJSON::TJValueObject*>(json);
  ASSERT_NE(nullptr, jobject);

  ASSERT_STREQ(jobject->try_get_string("a name"), "a value");
  ASSERT_STREQ(jobject->try_get_string("b name"), "b value");
  ASSERT_STREQ(jobject->try_get_string("c name"), "c value");

  delete json;
}

TEST(TestStrings, ArrayOfString) {
  auto json = TinyJSON::TJ::parse(R"(
[
  "Hello" , "World"
]
)"
);
  ASSERT_NE(nullptr, json);

  auto jarray = dynamic_cast<TinyJSON::TJValueArray*>(json);
  ASSERT_NE(nullptr, jarray);

  ASSERT_EQ(2, jarray->get_number_of_items());
  ASSERT_STREQ("Hello", jarray->at(0)->dump_string());
  ASSERT_STREQ("World", jarray->at(1)->dump_string());

  delete json;
}

TEST(TestStrings, CheckThatValueWithAVeryLongKeyValuePair) {
  auto json = TinyJSON::TJ::parse(R"(
{
  "ThisIsALongStringThatIsNormallyLongerThanTheDefault" : "The longest word is Pneumonoultramicroscopicsilicovolcanoconiosis"
}
)"
);
  ASSERT_NE(nullptr, json);

  auto jobject = dynamic_cast<TinyJSON::TJValueObject*>(json);
  ASSERT_NE(nullptr, jobject);

  auto string_value = jobject->try_get_value("ThisIsALongStringThatIsNormallyLongerThanTheDefault");
  ASSERT_NE(nullptr, string_value);
  ASSERT_STREQ("The longest word is Pneumonoultramicroscopicsilicovolcanoconiosis", string_value->dump_string());
  ASSERT_TRUE(string_value->is_string());

  delete json;
}

TEST(TestStrings, CheckThatValueIsString) {
  auto json = TinyJSON::TJ::parse(R"(
{
  "Hello" : "World"
}
)"
);
  ASSERT_NE(nullptr, json);

  auto jobject = dynamic_cast<TinyJSON::TJValueObject*>(json);
  ASSERT_NE(nullptr, jobject);

  auto string_value = jobject->try_get_value("Hello");
  ASSERT_NE(nullptr, string_value);

  ASSERT_FALSE(string_value->is_object());
  ASSERT_FALSE(string_value->is_array());
  ASSERT_TRUE(string_value->is_string());
  ASSERT_FALSE(string_value->is_number());
  ASSERT_FALSE(string_value->is_true());
  ASSERT_FALSE(string_value->is_false());
  ASSERT_FALSE(string_value->is_null());

  delete json;
}

TEST(TestStrings, CheckThatValueIsStringInArray) {
  auto json = TinyJSON::TJ::parse(R"(
[
  "Hello", "World"
]
)"
);
  ASSERT_NE(nullptr, json);

  auto tjarray = dynamic_cast<TinyJSON::TJValueArray*>(json);
  ASSERT_NE(nullptr, tjarray);

  auto string_value = tjarray->at(0);
  ASSERT_NE(nullptr, string_value);

  ASSERT_FALSE(string_value->is_object());
  ASSERT_FALSE(string_value->is_array());
  ASSERT_TRUE(string_value->is_string());
  ASSERT_FALSE(string_value->is_number());
  ASSERT_FALSE(string_value->is_true());
  ASSERT_FALSE(string_value->is_false());
  ASSERT_FALSE(string_value->is_null());

  delete json;
}

TEST(TestStrings, DifferentEscapeTypes) {
  auto json = TinyJSON::TJ::parse(R"(
[
  "\\\"Hello\\\"",
  "\/\"Hello\/\""
]
)"
);
  ASSERT_NE(nullptr, json);

  auto jarray = dynamic_cast<TinyJSON::TJValueArray*>(json);
  ASSERT_NE(nullptr, jarray);

  ASSERT_STREQ(R"(\"Hello\")", jarray->at(0)->dump_string());
  ASSERT_STREQ(R"(/"Hello/")", jarray->at(1)->dump_string());

  delete json;
}

TEST(TestStrings, EscapeQuoteInString) {
  auto json = TinyJSON::TJ::parse(R"(
[
  "\\\"Escape Then quote\\\"",
  "\"Quote\""
]
)"
);
  ASSERT_NE(nullptr, json);

  auto jarray = dynamic_cast<TinyJSON::TJValueArray*>(json);
  ASSERT_NE(nullptr, jarray);

  ASSERT_STREQ(R"(\"Escape Then quote\")", jarray->at(0)->dump_string());
  ASSERT_STREQ(R"("Quote")", jarray->at(1)->dump_string());

  delete json;
}

TEST(TestStrings, EscapeFormFeedInString) {
  auto json = TinyJSON::TJ::parse(R"(
[
  "This is a \fA Form feed"
]
)"
);
  ASSERT_NE(nullptr, json);

  auto jarray = dynamic_cast<TinyJSON::TJValueArray*>(json);
  ASSERT_NE(nullptr, jarray);

  ASSERT_STREQ("This is a \fA Form feed", jarray->at(0)->dump_string());

  delete json;
}

TEST(TestStrings, EscapeBackSpaceInString) {
  auto json = TinyJSON::TJ::parse(R"(
[
  "This is a \bA backspace"
]
)"
);
  ASSERT_NE(nullptr, json);

  auto jarray = dynamic_cast<TinyJSON::TJValueArray*>(json);
  ASSERT_NE(nullptr, jarray);

  ASSERT_STREQ("This is a \bA backspace", jarray->at(0)->dump_string());

  delete json;
}

TEST(TestStrings, EscapeNewLineInString) {
  auto json = TinyJSON::TJ::parse(R"(
[
  "This is a \nNew Line"
]
)"
);
  ASSERT_NE(nullptr, json);

  auto jarray = dynamic_cast<TinyJSON::TJValueArray*>(json);
  ASSERT_NE(nullptr, jarray);

  ASSERT_STREQ("This is a \nNew Line", jarray->at(0)->dump_string());

  delete json;
}

TEST(TestStrings, EscapeCarriageReturnInString) {
  auto json = TinyJSON::TJ::parse(R"(
[
  "This is a \rCarriage return"
]
)"
);
  ASSERT_NE(nullptr, json);

  auto jarray = dynamic_cast<TinyJSON::TJValueArray*>(json);
  ASSERT_NE(nullptr, jarray);

  ASSERT_STREQ("This is a \rCarriage return", jarray->at(0)->dump_string());

  delete json;
}

TEST(TestStrings, EscapeTabInString) {
  auto json = TinyJSON::TJ::parse(R"(
[
  "This is a \tTab"
]
)"
);
  ASSERT_NE(nullptr, json);

  auto jarray = dynamic_cast<TinyJSON::TJValueArray*>(json);
  ASSERT_NE(nullptr, jarray);

  ASSERT_STREQ("This is a \tTab", jarray->at(0)->dump_string());

  delete json;
}

TEST(TestStrings, EscapeQuoteInStringKeyValuePair) {
  auto json = TinyJSON::TJ::parse(R"(
{
  "\\\"Hello\\\"" : "\"World\""
}
)"
);
  ASSERT_NE(nullptr, json);

  auto tjobject = dynamic_cast<TinyJSON::TJValueObject*>(json);
  ASSERT_NE(nullptr, tjobject);

  // the name should be escaped.
  ASSERT_STREQ(R"("World")", tjobject->try_get_string(R"(\"Hello\")"));
  delete json;
}

TEST(TestStrings, TheLastItemInOurBrokenJsonIsAnEscape) {
  auto json = TinyJSON::TJ::parse(R"(
[
"test1"
"tes2\)"
);
  ASSERT_EQ(nullptr, json);
  delete json;
}

TEST(TestStrings, ADumpedStringWithAReverseSolidusKeepsReverseSolidus) {
  auto json = TinyJSON::TJ::parse(R"("This is a string.\\And this is after a reverse solidus")");
  ASSERT_NE(nullptr, json);

  const auto& text = json->dump_string();
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ("This is a string.\\And this is after a reverse solidus", text);
  delete json;
}

TEST(TestStrings, ADumpedStringWithABackSpaceKeepsTheBackSpace) {
  auto json = TinyJSON::TJ::parse(R"("This is a string.\bAnd this is after a backspace")");
  ASSERT_NE(nullptr, json);

  const auto& text = json->dump_string();
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ("This is a string.\bAnd this is after a backspace", text);
  delete json;
}

TEST(TestStrings, ADumpedStringWithAFormFeedKeepsTheFormFeed) {
  auto json = TinyJSON::TJ::parse(R"("This is a string.\fAnd this is after a form feed")");
  ASSERT_NE(nullptr, json);

  const auto& text = json->dump_string();
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ("This is a string.\fAnd this is after a form feed", text);
  delete json;
}

TEST(TestStrings, ADumpedStringWithANewLineKeepsTheNewLine) {
  auto json = TinyJSON::TJ::parse(R"("This is a string.\nAnd this is a new line")");
  ASSERT_NE(nullptr, json);

  const auto& text = json->dump_string();
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ("This is a string.\nAnd this is a new line", text);
  delete json;
}

TEST(TestStrings, ADumpedStringWithACarriageReturnKeepsTheCarriageReturn) {
  auto json = TinyJSON::TJ::parse(R"("This is a string.\rAnd this is after a carriage return")");
  ASSERT_NE(nullptr, json);

  const auto& text = json->dump_string();
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ("This is a string.\rAnd this is after a carriage return", text);
  delete json;
}

TEST(TestStrings, ADumpedStringWithATabKeepsTheTab) {
  auto json = TinyJSON::TJ::parse(R"("This is a string.\tAnd this is after a tab")");
  ASSERT_NE(nullptr, json);

  const auto& text = json->dump_string();
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ("This is a string.\tAnd this is after a tab", text);
  delete json;
}

TEST(TestStrings, ItemInAnObjectHasALineFeed) {
  auto json = TinyJSON::TJ::parse(R"(
{
  "Hello" : "Line 1\nLine2"
}
)"
);
  ASSERT_NE(nullptr, json);

  auto tjobject = dynamic_cast<TinyJSON::TJValueObject*>(json);
  ASSERT_NE(nullptr, tjobject);

  // the name should be escaped.
  ASSERT_STREQ("Line 1\nLine2", tjobject->try_get_string("Hello"));
  delete json;
}

TEST(TestStrings, ItemInAnObjectHasAFormFeed) {
  auto json = TinyJSON::TJ::parse(R"(
{
  "Hello" : "Item 1\fItem2"
}
)"
);
  ASSERT_NE(nullptr, json);

  auto tjobject = dynamic_cast<TinyJSON::TJValueObject*>(json);
  ASSERT_NE(nullptr, tjobject);

  // the name should be escaped.
  ASSERT_STREQ("Item 1\fItem2", tjobject->try_get_string("Hello"));
  delete json;
}

TEST(TestStrings, ItemInAnObjectHasACarriageReturnAndLineFeed) {
  auto json = TinyJSON::TJ::parse(R"(
{
  "Hello" : "Item 1\r\nItem2"
}
)"
);
  ASSERT_NE(nullptr, json);

  auto tjobject = dynamic_cast<TinyJSON::TJValueObject*>(json);
  ASSERT_NE(nullptr, tjobject);

  // the name should be escaped.
  ASSERT_STREQ("Item 1\r\nItem2", tjobject->try_get_string("Hello"));
  delete json;
}

TEST(TestStrings, ADumpedWithAReverseSolidusKeepsReverseSolidus) {
  auto json = TinyJSON::TJ::parse(R"("This is a string.\\And this is after a reverse solidus")");
  ASSERT_NE(nullptr, json);

  const auto& text = json->dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ(R"("This is a string.\\And this is after a reverse solidus")", text);
  delete json;
}

TEST(TestStrings, ADumpedWithABackSpaceKeepsTheBackSpace) {
  auto json = TinyJSON::TJ::parse(R"("This is a string.\bAnd this is after a backspace")");
  ASSERT_NE(nullptr, json);

  const auto& text = json->dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ(R"("This is a string.\bAnd this is after a backspace")", text);
  delete json;
}

TEST(TestStrings, ADumpedWithAFormFeedKeepsTheFormFeed) {
  auto json = TinyJSON::TJ::parse(R"("This is a string.\fAnd this is after a form feed")");
  ASSERT_NE(nullptr, json);

  const auto& text = json->dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ(R"("This is a string.\fAnd this is after a form feed")", text);
  delete json;
}

TEST(TestStrings, ADumpedWithANewLineKeepsTheNewLine) {
  auto json = TinyJSON::TJ::parse(R"("This is a string.\nAnd this is a new line")");
  ASSERT_NE(nullptr, json);

  const auto& text = json->dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ(R"("This is a string.\nAnd this is a new line")", text);
  delete json;
}

TEST(TestStrings, ADumpedWithACarriageReturnKeepsTheCarriageReturn) {
  auto json = TinyJSON::TJ::parse(R"("This is a string.\rAnd this is after a carriage return")");
  ASSERT_NE(nullptr, json);

  const auto& text = json->dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ(R"("This is a string.\rAnd this is after a carriage return")", text);
  delete json;
}

TEST(TestStrings, ADumpedWithATabKeepsTheTab) {
  auto json = TinyJSON::TJ::parse(R"("This is a string.\tAnd this is after a tab")");
  ASSERT_NE(nullptr, json);

  const auto& text = json->dump(TinyJSON::formatting::minify);
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ(R"("This is a string.\tAnd this is after a tab")", text);
  delete json;
}

TEST(TestStrings, YouCannotHaveALineFeedInAString) {
  auto json = TinyJSON::TJ::parse(R"(
    [
      "This is
Invalid"])"
  );
  ASSERT_EQ(nullptr, json);
}

TEST(TestStrings, YouCannotHaveAFormFeedInAString) {
  auto json = TinyJSON::TJ::parse("[   \"This is \fInvalid\"]   ");
  ASSERT_EQ(nullptr, json);
}

TEST(TestStrings, YouCannotHaveASingleReverseSolidusInAString) {
  auto json = TinyJSON::TJ::parse("[\"This\\ is invalid\"]");
  ASSERT_EQ(nullptr, json);
}

TEST(TestStrings, YouCannotHaveATabInAString) {
  auto json = TinyJSON::TJ::parse("[   \"This is \\\tInvalid\"]   ");
  ASSERT_EQ(nullptr, json);
}

TEST(TestStrings, YouCanHaveATabBeforeAndAfterAString) {
  auto json = TinyJSON::TJ::parse("\t\"This is valid\"\t");
  ASSERT_NE(nullptr, json);

  const auto& text = json->dump_string();
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ("This is valid", text);

  delete json;
}

TEST(TestStrings, JustControls) {
  auto json = TinyJSON::TJ::parse(R"("\b\f\n\r\t")");
  ASSERT_NE(nullptr, json);

  const auto& text = json->dump_string();
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ("\b\f\n\r\t", text);

  delete json;
}

TEST(TestStrings, JustControlsInObject) {
  auto json = TinyJSON::TJ::parse(R"({"controls": "\b\f\n\r\t"})");
  ASSERT_NE(nullptr, json);

  auto jobject = dynamic_cast<TinyJSON::TJValueObject*>(json);
  ASSERT_NE(nullptr, jobject);

  auto controls = jobject->try_get_value("controls");
  ASSERT_NE(nullptr, controls);

  const auto& text = controls->dump_string();
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ("\b\f\n\r\t", text);

  delete json;
}

TEST(TestStrings, JustSlash) {
  auto json = TinyJSON::TJ::parse(R"("/ & \/")");
  ASSERT_NE(nullptr, json);

  const auto& text = json->dump_string();
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ("/ & /", text);

  delete json;
}

TEST(TestStrings, JustSlashInObject) {
  auto json = TinyJSON::TJ::parse(R"({"slash": "/ & \/"})");
  ASSERT_NE(nullptr, json);

  auto jobject = dynamic_cast<TinyJSON::TJValueObject*>(json);
  ASSERT_NE(nullptr, jobject);

  auto controls = jobject->try_get_value("slash");
  ASSERT_NE(nullptr, controls);

  const auto& text = controls->dump_string();
  ASSERT_NE(nullptr, text);

  ASSERT_STREQ("/ & /", text);

  delete json;
}

TEST(TestStrings, YouCanHaveATabBeforeAndAfterAStringInObject) {
  auto json = TinyJSON::TJ::parse("{\"a\" : \t\"This is valid\"\t}");
  ASSERT_NE(nullptr, json);

  auto jobject = dynamic_cast<TinyJSON::TJValueObject*>(json);
  ASSERT_NE(nullptr, jobject);

  ASSERT_NE(nullptr, jobject->try_get_value("a"));
  ASSERT_STREQ(jobject->try_get_string("a"), "This is valid");

  delete json;
}

TEST(TestStrings, ValidHexValues) {
  auto json = TinyJSON::TJ::parse(R"(
[
  "\u0123\u4567\u89AB\uCDEF\uabcd\uef4A"
]
)"
);

  ASSERT_NE(nullptr, json);

  auto jarray = dynamic_cast<TinyJSON::TJValueArray*>(json);
  ASSERT_NE(nullptr, jarray);

  ASSERT_EQ(1, jarray->get_number_of_items());
  // \u0123 -> \xC4\xA3
  // \u4567 -> \xE4\x95\xA7
  // \u89AB -> \xE8\xA6\xAB
  // \uCDEF -> \xEC\xB7\xAF
  // \uabcd -> \xEA\xAF\x8D
  // \uef4A -> \xEE\xBD\x8A
  ASSERT_STREQ("\xC4\xA3\xE4\x95\xA7\xE8\xA6\xAB\xEC\xB7\xAF\xEA\xAF\x8D\xEE\xBD\x8A", jarray->at(0)->dump_string());

  delete json;
}

TEST(TestStrings, KeysAreNotCaseSensitive)
{
  auto tjjson = TinyJSON::TJ::parse(R"(
{
  "e" : 12,
  "e" : 14,
  "E" : 15,
  "Hello" : "a",
  "HELLO" : "b"
}
)"
);

  ASSERT_NE(nullptr, tjjson);

  auto json = tjjson->dump();

  ASSERT_STREQ(json, R"({
  "e": 14,
  "E": 15,
  "Hello": "a",
  "HELLO": "b"
})");
  
  delete tjjson;
}

TEST(TestStrings, GetValueAsStringFromObject)
{
  auto tjjson = TinyJSON::TJ::parse(R"(
{
  "hello" : "world"
}
)"
);
  ASSERT_NE(nullptr, tjjson);
  ASSERT_TRUE(tjjson->is_object());
  
  auto jobject = dynamic_cast<TinyJSON::TJValueObject*>(tjjson);
  ASSERT_NE(nullptr, jobject);

  // get the string
  auto string = jobject->try_get_string("hello");
  ASSERT_STRCASEEQ("world", string);

  delete tjjson;
}

TEST(TestStrings, GetValueAsStringFromString)
{
  TinyJSON::TJValueString* tjjson = new TinyJSON::TJValueString("world");
  ASSERT_TRUE(tjjson->is_string());

  // get the string
  auto string = tjjson->dump_string();
  ASSERT_STRCASEEQ("world", string);

  delete tjjson;
}

TEST(TestStrings, GetValueAsStringEscapedString)
{
  auto json = TinyJSON::TJ::parse(R"({"message": "This is a JSON string with \"quotes\" and backslashes: \\"})");
  ASSERT_NE(nullptr, json);

  auto jobject = dynamic_cast<TinyJSON::TJValueObject*>(json);
  ASSERT_NE(nullptr, jobject);

  auto value = jobject->try_get_value("message");
  ASSERT_NE(nullptr, value);
  auto dump = value->dump_string();
  ASSERT_STRCASEEQ(R"(This is a JSON string with "quotes" and backslashes: \)", dump);

  // get the string
  auto string = jobject->try_get_string("message");
  ASSERT_NE(nullptr, string);
  ASSERT_STRCASEEQ(R"(This is a JSON string with "quotes" and backslashes: \)", string);

  delete json;
}

TEST(TestStrings, Json5AllowsSingleQuotes) {
  TinyJSON::parse_options options;
  options.specification = TinyJSON::parse_options::json5_1_0_0;

  auto json = TinyJSON::TJ::parse(R"('I can use quotes"')", options);
  ASSERT_NE(nullptr, json);
  ASSERT_STREQ(json->get_string(), "I can use quotes\"");
  delete json;
}

TEST(TestStrings, Json5AllowsEscapedSingleQuotes) {
  TinyJSON::parse_options options;
  options.specification = TinyJSON::parse_options::json5_1_0_0;

  auto json = TinyJSON::TJ::parse(R"('I can\'t wait')", options);
  ASSERT_NE(nullptr, json);
  ASSERT_STREQ(json->get_string(), "I can't wait");
  delete json;
}

TEST(TestStrings, StandardJsonRejectsSingleQuotes) {
  TinyJSON::parse_options options;
  options.specification = TinyJSON::parse_options::rfc8259;

  auto json = TinyJSON::TJ::parse(R"('I can use quotes"')", options);
  ASSERT_EQ(nullptr, json);
}

TEST(TestStrings, StandardJsonAllowsDoubleQuotes) {
  TinyJSON::parse_options options;
  options.specification = TinyJSON::parse_options::rfc8259;

  auto json = TinyJSON::TJ::parse(R"("I can't wait")", options);
  ASSERT_NE(nullptr, json);
  ASSERT_STREQ(json->get_string(), "I can't wait");
  delete json;
}

TEST(TestStrings, StandardJsonAllowsEscapedDoubleQuotes) {
  TinyJSON::parse_options options;
  options.specification = TinyJSON::parse_options::rfc8259;

  auto json = TinyJSON::TJ::parse(R"("I can use quotes\"")", options);
  ASSERT_NE(nullptr, json);
  ASSERT_STREQ(json->get_string(), "I can use quotes\"");
  delete json;
}

TEST(TestStrings, Json5AllowsDoubleQuotes) {
  TinyJSON::parse_options options;
  options.specification = TinyJSON::parse_options::json5_1_0_0;

  auto json = TinyJSON::TJ::parse(R"("I can't wait")", options);
  ASSERT_NE(nullptr, json);
  ASSERT_STREQ(json->get_string(), "I can't wait");
  delete json;
}

TEST(TestStrings, Json5AllowsEscapedDoubleQuotes) {
  TinyJSON::parse_options options;
  options.specification = TinyJSON::parse_options::json5_1_0_0;

  auto json = TinyJSON::TJ::parse(R"("I can use quotes\"")", options);
  ASSERT_NE(nullptr, json);
  ASSERT_STREQ(json->get_string(), "I can use quotes\"");
  delete json;
}

TEST(TestStrings, OperatorBracketAccess)
{
  auto json = TinyJSON::TJ::parse(R"("hello")");
  ASSERT_NE(nullptr, json);
  
  // operator[] on string should return null
  ASSERT_TRUE((*json)["any_key"].is_null());
  
  delete json;
}

TEST(TestStrings, ParsedInlineStringsAndKeysMoveCopyAndOutliveSource)
{
  std::string long_text(1000, 'a');
  std::string source = "{\"\":\"empty\",\"utf8\":\"caf\xC3\xA9 \xE6\x9D\xB1\xE4\xBA\xAC\",\"long\":\"" + long_text + "\",\"escaped\":\"line1\\nline2\"}";
  std::unique_ptr<TinyJSON::TJValue> parsed(TinyJSON::TJ::parse(source.c_str()));
  ASSERT_NE(nullptr, parsed);
  source.assign(source.size(), 'x');

  auto& obj = static_cast<TinyJSON::TJValueObject&>(*parsed);
  ASSERT_STREQ("empty", obj.get_string(""));
  ASSERT_STREQ("caf\xC3\xA9 \xE6\x9D\xB1\xE4\xBA\xAC", obj.get_string("utf8"));
  ASSERT_STREQ(long_text.c_str(), obj.get_string("long"));
  ASSERT_STREQ("line1\nline2", obj.get_string("escaped"));

  TinyJSON::TJValueArray moved_out;
  moved_out.add(std::move(*obj.at(2)->value()));
  ASSERT_STREQ(long_text.c_str(), moved_out.at(0)->get_string());
  ASSERT_STREQ("", obj.get_string("long"));

  TinyJSON::TJMember moved_member(std::move(*obj.at(1)));
  ASSERT_STREQ("utf8", moved_member.name());
  ASSERT_STREQ("caf\xC3\xA9 \xE6\x9D\xB1\xE4\xBA\xAC", moved_member.value()->get_string());
  ASSERT_EQ(nullptr, obj.at(1)->name());
}

TEST(TestStrings, ParsedJson5UnquotedAndSingleQuotedKeys)
{
  std::unique_ptr<TinyJSON::TJValue> parsed(TinyJSON::TJ::parse5("{ unquoted_key: 'single', 'quoted_key': \"double\" }"));
  ASSERT_NE(nullptr, parsed);
  auto& obj = static_cast<TinyJSON::TJValueObject&>(*parsed);
  ASSERT_STREQ("single", obj.get_string("unquoted_key"));
  ASSERT_STREQ("double", obj.get_string("quoted_key"));
  ASSERT_EQ(nullptr, TinyJSON::TJ::parse5("{ unquoted_key 'missing_colon' }"));
}
