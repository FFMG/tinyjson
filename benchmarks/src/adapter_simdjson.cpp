// Licensed to Florent Guelfucci under one or more agreements.
// Florent Guelfucci licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.
#include "runner.h"

#include <simdjson.h>

namespace
{
  // The DOM api, as the other libraries also create a document we can keep.
  // The `On-Demand` api is usually faster, but it does not create a document.
  class simdjson_adapter
  {
  public:
    // the documents are read only.
    static constexpr bool can_build = false;

    void prepare(const std::string& json)
    {
      _json = simdjson::padded_string(json);
    }

    bool parse()
    {
      return _parser.parse(_json).get(_root) == simdjson::SUCCESS;
    }

    void release()
    {
      // The memory belongs to the parser and is used again, as recommended by the documentation.
    }

    void visit(benchmarks::document_statistics& statistics) const
    {
      visit_value(_root, statistics);
    }

    const char* write(bool indented)
    {
      _output = indented ? simdjson::prettify(_root, 2) : simdjson::minify(_root);
      return _output.c_str();
    }

    std::int64_t lookup(const std::vector<std::string>& keys) const
    {
      const simdjson::dom::object object = _root.get_object().value();
      std::int64_t total = 0;
      for (const auto& key : keys)
      {
        total += object.at_key(key).get_int64().value();
      }
      return total;
    }

  private:
    static void visit_value(const simdjson::dom::element& value, benchmarks::document_statistics& statistics)
    {
      switch (value.type())
      {
      case simdjson::dom::element_type::OBJECT:
        statistics.add_object();
        for (const auto member : value.get_object().value())
        {
          statistics.add_key(member.key.data(), member.key.size());
          visit_value(member.value, statistics);
        }
        break;
      case simdjson::dom::element_type::ARRAY:
        statistics.add_array();
        for (const auto item : value.get_array().value())
        {
          visit_value(item, statistics);
        }
        break;
      case simdjson::dom::element_type::STRING:
      {
        const std::string_view text = value.get_string().value();
        statistics.add_string(text.data(), text.size());
        break;
      }
      case simdjson::dom::element_type::INT64:
      case simdjson::dom::element_type::UINT64:
      case simdjson::dom::element_type::DOUBLE:
        statistics.add_number(value.get_double().value());
        break;
      case simdjson::dom::element_type::BOOL:
        statistics.add_boolean(value.get_bool().value());
        break;
      default:
        statistics.add_null();
        break;
      }
    }

    simdjson::padded_string _json;
    simdjson::dom::parser _parser;
    simdjson::dom::element _root;
    std::string _output;
  };
}

int main(int argc, char** argv)
{
  return benchmarks::run<simdjson_adapter>(argc, argv);
}
