// Licensed to Florent Guelfucci under one or more agreements.
// Florent Guelfucci licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.
#include "runner.h"

#include <cstring>
#include <type_traits>
#include <utility>

#include <TinyJSON.h>

namespace
{
  // Since 0.2.13 values can be moved into an array or an object, older versions can only copy them.
  template<typename Array, typename = void>
  struct can_move_values : std::false_type
  {
  };

  template<typename Array>
  struct can_move_values<Array, decltype(void(std::declval<Array&>().add(std::declval<TinyJSON::TJValueObject&&>())))> : std::true_type
  {
  };

  template<typename Array, typename Object, typename Tags>
  void add_record(Array& root, Object& record, Tags& tags, std::true_type)
  {
    record.set("tags", std::move(tags));
    root.add(std::move(record));
  }

  template<typename Array, typename Object, typename Tags>
  void add_record(Array& root, Object& record, Tags& tags, std::false_type)
  {
    record.set("tags", &tags);
    root.add(&record);
  }

  // The same code is used for all the versions of TinyJSON.
  class tinyjson_adapter
  {
  public:
    static constexpr bool can_build = true;

    void prepare(const std::string& json)
    {
      _json = json;
    }

    bool parse()
    {
      _root.reset(TinyJSON::TJ::parse(_json.c_str()));
      return _root != nullptr;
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
      return _root->dump(indented ? TinyJSON::formatting::indented : TinyJSON::formatting::minify);
    }

    std::int64_t lookup(const std::vector<std::string>& keys) const
    {
      const auto& object = static_cast<const TinyJSON::TJValueObject&>(*_root);
      std::int64_t total = 0;
      for (const auto& key : keys)
      {
        total += object.try_get_value(key.c_str())->get_number();
      }
      return total;
    }

    int build(int number_of_records) const
    {
      TinyJSON::TJValueArray root;
      add_records(root, number_of_records);
      return static_cast<int>(root.get_number_of_items());
    }

    std::string write_built(int number_of_records) const
    {
      TinyJSON::TJValueArray root;
      add_records(root, number_of_records);
      return root.dump(TinyJSON::formatting::minify);
    }

  private:
    // The nested values are moved in when the version allows it, otherwise they are copied.
    static void add_records(TinyJSON::TJValueArray& root, int number_of_records)
    {
      for (int i = 0; i < number_of_records; ++i)
      {
        TinyJSON::TJValueArray tags;
        for (const char* tag : benchmarks::BUILD_TAGS)
        {
          tags.add_string(tag);
        }
        TinyJSON::TJValueObject record;
        record.set_number("id", i);
        record.set_string("name", benchmarks::BUILD_NAME);
        record.set_float("score", benchmarks::BUILD_SCORE);
        record.set_boolean("active", i % 2 == 0);
        add_record(root, record, tags, can_move_values<TinyJSON::TJValueArray>());
      }
    }

    static void visit_value(const TinyJSON::TJValue& value, benchmarks::document_statistics& statistics)
    {
      if (value.is_object())
      {
        statistics.add_object();
        const auto& object = static_cast<const TinyJSON::TJValueObject&>(value);
        const int number_of_items = static_cast<int>(object.get_number_of_items());
        for (int i = 0; i < number_of_items; ++i)
        {
          const auto* member = object.at(i);
          statistics.add_key(member->name(), std::strlen(member->name()));
          visit_value(*member->value(), statistics);
        }
      }
      else if (value.is_array())
      {
        statistics.add_array();
        for (const auto& item : value)
        {
          visit_value(item, statistics);
        }
      }
      else if (value.is_string())
      {
        const char* text = value.get_string();
        statistics.add_string(text, std::strlen(text));
      }
      else if (value.is_number())
      {
        statistics.add_number(static_cast<double>(value.get_float()));
      }
      else if (value.is_true() || value.is_false())
      {
        statistics.add_boolean(value.is_true());
      }
      else
      {
        statistics.add_null();
      }
    }

    std::string _json;
    std::unique_ptr<TinyJSON::TJValue> _root;
  };
}

int main(int argc, char** argv)
{
  return benchmarks::run<tinyjson_adapter>(argc, argv);
}
