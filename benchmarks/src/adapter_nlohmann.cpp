// Licensed to Florent Guelfucci under one or more agreements.
// Florent Guelfucci licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.
#include "runner.h"

#include <nlohmann/json.hpp>

namespace
{
  class nlohmann_adapter
  {
  public:
    static constexpr bool can_build = true;

    void prepare(const std::string& json)
    {
      _json = json;
    }

    bool parse()
    {
      _root = nlohmann::json::parse(_json);
      return true;
    }

    void release()
    {
      _root = nullptr;
    }

    void visit(benchmarks::document_statistics& statistics) const
    {
      visit_value(_root, statistics);
    }

    const char* write(bool indented)
    {
      _output = _root.dump(indented ? 2 : -1);
      return _output.c_str();
    }

    std::int64_t lookup(const std::vector<std::string>& keys) const
    {
      std::int64_t total = 0;
      for (const auto& key : keys)
      {
        total += _root.find(key)->get<std::int64_t>();
      }
      return total;
    }

    int build(int number_of_records) const
    {
      return static_cast<int>(create_records(number_of_records).size());
    }

    std::string write_built(int number_of_records) const
    {
      return create_records(number_of_records).dump();
    }

  private:
    static nlohmann::json create_records(int number_of_records)
    {
      nlohmann::json root = nlohmann::json::array();
      for (int i = 0; i < number_of_records; ++i)
      {
        nlohmann::json tags = nlohmann::json::array();
        for (const char* tag : benchmarks::BUILD_TAGS)
        {
          tags.push_back(tag);
        }
        nlohmann::json record;
        record["id"] = i;
        record["name"] = benchmarks::BUILD_NAME;
        record["score"] = benchmarks::BUILD_SCORE;
        record["active"] = i % 2 == 0;
        record["tags"] = std::move(tags);
        root.push_back(std::move(record));
      }
      return root;
    }

    static void visit_value(const nlohmann::json& value, benchmarks::document_statistics& statistics)
    {
      switch (value.type())
      {
      case nlohmann::json::value_t::object:
        statistics.add_object();
        for (const auto& item : value.items())
        {
          statistics.add_key(item.key().data(), item.key().size());
          visit_value(item.value(), statistics);
        }
        break;
      case nlohmann::json::value_t::array:
        statistics.add_array();
        for (const auto& item : value)
        {
          visit_value(item, statistics);
        }
        break;
      case nlohmann::json::value_t::string:
      {
        const auto& text = value.get_ref<const std::string&>();
        statistics.add_string(text.data(), text.size());
        break;
      }
      case nlohmann::json::value_t::number_integer:
      case nlohmann::json::value_t::number_unsigned:
      case nlohmann::json::value_t::number_float:
        statistics.add_number(value.get<double>());
        break;
      case nlohmann::json::value_t::boolean:
        statistics.add_boolean(value.get<bool>());
        break;
      default:
        statistics.add_null();
        break;
      }
    }

    std::string _json;
    std::string _output;
    nlohmann::json _root;
  };
}

int main(int argc, char** argv)
{
  return benchmarks::run<nlohmann_adapter>(argc, argv);
}
