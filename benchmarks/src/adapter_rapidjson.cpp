// Licensed to Florent Guelfucci under one or more agreements.
// Florent Guelfucci licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.
#include "runner.h"

#include <rapidjson/document.h>
#include <rapidjson/prettywriter.h>
#include <rapidjson/stringbuffer.h>
#include <rapidjson/writer.h>

namespace
{
  class rapidjson_adapter
  {
  public:
    static constexpr bool can_build = true;

    void prepare(const std::string& json)
    {
      _json = json;
    }

    bool parse()
    {
      _root = std::make_unique<rapidjson::Document>();
      _root->Parse(_json.data(), _json.size());
      return !_root->HasParseError();
    }

    void release()
    {
      _root.reset();
    }

    void visit(benchmarks::document_statistics& statistics) const
    {
      visit_value(*_root, statistics);
    }

    const char* write(bool indented)
    {
      _output = std::make_unique<rapidjson::StringBuffer>();
      if (indented)
      {
        rapidjson::PrettyWriter<rapidjson::StringBuffer> writer(*_output);
        writer.SetIndent(' ', 2);
        _root->Accept(writer);
      }
      else
      {
        rapidjson::Writer<rapidjson::StringBuffer> writer(*_output);
        _root->Accept(writer);
      }
      return _output->GetString();
    }

    std::int64_t lookup(const std::vector<std::string>& keys) const
    {
      std::int64_t total = 0;
      for (const auto& key : keys)
      {
        const rapidjson::Value name(rapidjson::StringRef(key.data(), key.size()));
        total += _root->FindMember(name)->value.GetInt64();
      }
      return total;
    }

    int build(int number_of_records) const
    {
      rapidjson::Document root;
      add_records(root, number_of_records);
      return static_cast<int>(root.Size());
    }

    std::string write_built(int number_of_records) const
    {
      rapidjson::Document root;
      add_records(root, number_of_records);
      rapidjson::StringBuffer output;
      rapidjson::Writer<rapidjson::StringBuffer> writer(output);
      root.Accept(writer);
      return output.GetString();
    }

  private:
    static void add_records(rapidjson::Document& root, int number_of_records)
    {
      auto& allocator = root.GetAllocator();
      root.SetArray();
      for (int i = 0; i < number_of_records; ++i)
      {
        rapidjson::Value tags(rapidjson::kArrayType);
        for (const char* tag : benchmarks::BUILD_TAGS)
        {
          tags.PushBack(rapidjson::Value(tag, allocator), allocator);
        }
        // The values are copied, like all the other libraries, the names are literals.
        rapidjson::Value record(rapidjson::kObjectType);
        record.AddMember("id", i, allocator);
        record.AddMember("name", rapidjson::Value(benchmarks::BUILD_NAME, allocator), allocator);
        record.AddMember("score", benchmarks::BUILD_SCORE, allocator);
        record.AddMember("active", i % 2 == 0, allocator);
        record.AddMember("tags", tags, allocator);
        root.PushBack(record, allocator);
      }
    }

    static void visit_value(const rapidjson::Value& value, benchmarks::document_statistics& statistics)
    {
      switch (value.GetType())
      {
      case rapidjson::kObjectType:
        statistics.add_object();
        for (const auto& member : value.GetObject())
        {
          statistics.add_key(member.name.GetString(), member.name.GetStringLength());
          visit_value(member.value, statistics);
        }
        break;
      case rapidjson::kArrayType:
        statistics.add_array();
        for (const auto& item : value.GetArray())
        {
          visit_value(item, statistics);
        }
        break;
      case rapidjson::kStringType:
        statistics.add_string(value.GetString(), value.GetStringLength());
        break;
      case rapidjson::kNumberType:
        statistics.add_number(value.GetDouble());
        break;
      case rapidjson::kTrueType:
      case rapidjson::kFalseType:
        statistics.add_boolean(value.GetBool());
        break;
      default:
        statistics.add_null();
        break;
      }
    }

    std::string _json;
    std::unique_ptr<rapidjson::Document> _root;
    std::unique_ptr<rapidjson::StringBuffer> _output;
  };
}

int main(int argc, char** argv)
{
  return benchmarks::run<rapidjson_adapter>(argc, argv);
}
