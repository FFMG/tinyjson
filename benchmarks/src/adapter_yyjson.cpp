// Licensed to Florent Guelfucci under one or more agreements.
// Florent Guelfucci licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.
#include "runner.h"

#include <cstdlib>

#include <yyjson.h>

namespace
{
  struct document_deleter
  {
    void operator()(yyjson_doc* document) const
    {
      yyjson_doc_free(document);
    }
    void operator()(yyjson_mut_doc* document) const
    {
      yyjson_mut_doc_free(document);
    }
    void operator()(char* text) const
    {
      std::free(text);
    }
  };

  class yyjson_adapter
  {
  public:
    static constexpr bool can_build = true;

    void prepare(const std::string& json)
    {
      _json = json;
    }

    bool parse()
    {
      _document.reset(yyjson_read(_json.data(), _json.size(), YYJSON_READ_NOFLAG));
      return _document != nullptr;
    }

    void release()
    {
      _document.reset();
    }

    void visit(benchmarks::document_statistics& statistics) const
    {
      visit_value(yyjson_doc_get_root(_document.get()), statistics);
    }

    const char* write(bool indented)
    {
      _output.reset(yyjson_write(_document.get(), indented ? YYJSON_WRITE_PRETTY_TWO_SPACES : YYJSON_WRITE_NOFLAG, nullptr));
      return _output.get();
    }

    std::int64_t lookup(const std::vector<std::string>& keys) const
    {
      yyjson_val* object = yyjson_doc_get_root(_document.get());
      std::int64_t total = 0;
      for (const auto& key : keys)
      {
        total += yyjson_get_sint(yyjson_obj_getn(object, key.data(), key.size()));
      }
      return total;
    }

    int build(int number_of_records) const
    {
      const mutable_document document(yyjson_mut_doc_new(nullptr));
      add_records(document.get(), number_of_records);
      return static_cast<int>(yyjson_mut_arr_size(yyjson_mut_doc_get_root(document.get())));
    }

    std::string write_built(int number_of_records) const
    {
      const mutable_document document(yyjson_mut_doc_new(nullptr));
      add_records(document.get(), number_of_records);
      const std::unique_ptr<char, document_deleter> text(yyjson_mut_write(document.get(), YYJSON_WRITE_NOFLAG, nullptr));
      return text.get();
    }

  private:
    using mutable_document = std::unique_ptr<yyjson_mut_doc, document_deleter>;

    static void add_records(yyjson_mut_doc* document, int number_of_records)
    {
      yyjson_mut_val* root = yyjson_mut_arr(document);
      yyjson_mut_doc_set_root(document, root);
      for (int i = 0; i < number_of_records; ++i)
      {
        // The values are copied, (strcpy), like all the other libraries, the names are literals.
        yyjson_mut_val* record = yyjson_mut_arr_add_obj(document, root);
        yyjson_mut_obj_add_int(document, record, "id", i);
        yyjson_mut_obj_add_strcpy(document, record, "name", benchmarks::BUILD_NAME);
        yyjson_mut_obj_add_real(document, record, "score", benchmarks::BUILD_SCORE);
        yyjson_mut_obj_add_bool(document, record, "active", i % 2 == 0);
        yyjson_mut_val* tags = yyjson_mut_obj_add_arr(document, record, "tags");
        for (const char* tag : benchmarks::BUILD_TAGS)
        {
          yyjson_mut_arr_add_strcpy(document, tags, tag);
        }
      }
    }

    static void visit_value(yyjson_val* value, benchmarks::document_statistics& statistics)
    {
      switch (yyjson_get_type(value))
      {
      case YYJSON_TYPE_OBJ:
      {
        statistics.add_object();
        yyjson_obj_iter iterator = yyjson_obj_iter_with(value);
        yyjson_val* key = yyjson_obj_iter_next(&iterator);
        while (key != nullptr)
        {
          statistics.add_key(yyjson_get_str(key), yyjson_get_len(key));
          visit_value(yyjson_obj_iter_get_val(key), statistics);
          key = yyjson_obj_iter_next(&iterator);
        }
        break;
      }
      case YYJSON_TYPE_ARR:
      {
        statistics.add_array();
        yyjson_arr_iter iterator = yyjson_arr_iter_with(value);
        yyjson_val* item = yyjson_arr_iter_next(&iterator);
        while (item != nullptr)
        {
          visit_value(item, statistics);
          item = yyjson_arr_iter_next(&iterator);
        }
        break;
      }
      case YYJSON_TYPE_STR:
        statistics.add_string(yyjson_get_str(value), yyjson_get_len(value));
        break;
      case YYJSON_TYPE_NUM:
        statistics.add_number(yyjson_get_num(value));
        break;
      case YYJSON_TYPE_BOOL:
        statistics.add_boolean(yyjson_get_bool(value));
        break;
      default:
        statistics.add_null();
        break;
      }
    }

    std::string _json;
    std::unique_ptr<yyjson_doc, document_deleter> _document;
    std::unique_ptr<char, document_deleter> _output;
  };
}

int main(int argc, char** argv)
{
  return benchmarks::run<yyjson_adapter>(argc, argv);
}
