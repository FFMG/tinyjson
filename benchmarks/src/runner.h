// Licensed to Florent Guelfucci under one or more agreements.
// Florent Guelfucci licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.
#pragma once

#include <benchmark/benchmark.h>

#include <cstdint>
#include <exception>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

// Everything in this file is shared by all the libraries.
// Each adapter_*.cpp implements a class with the functions below and calls `run<Adapter>( ... )`
//
//   static constexpr bool can_build;                 can create a document in code
//   void prepare(const std::string& json);           copy the source, (not measured)
//   bool parse();                                    parse the prepared source
//   void release();                                  free the parsed document
//   void visit(document_statistics& statistics);     visit every key and value
//   const char* write(bool indented);                write, valid until the next call to write( ... )
//   std::int64_t lookup(const std::vector<std::string>& keys);  add the value of all the keys
//   int build(int number_of_records);                create a document and free it
//   std::string write_built(int number_of_records);  the same document as text, (not measured)
namespace benchmarks
{
  // A crc32, compatible with zlib, used to verify the strings and never while measuring.
  inline std::uint32_t crc32(const char* data, std::size_t length)
  {
    std::uint32_t crc = 0xffffffffu;
    for (std::size_t i = 0; i < length; ++i)
    {
      crc ^= static_cast<unsigned char>(data[i]);
      for (int bit = 0; bit < 8; ++bit)
      {
        crc = (crc >> 1) ^ ((crc & 1u) != 0 ? 0xedb88320u : 0u);
      }
    }
    return ~crc;
  }

  // What we found when visiting a document.
  class document_statistics
  {
  public:
    explicit document_statistics(bool verify) :
      _verify(verify)
    {
    }

    inline void add_object()
    {
      ++_objects;
    }

    inline void add_array()
    {
      ++_arrays;
    }

    inline void add_key(const char* text, std::size_t length)
    {
      ++_keys;
      add_text(text, length);
    }

    inline void add_string(const char* text, std::size_t length)
    {
      ++_strings;
      add_text(text, length);
    }

    inline void add_number(double value)
    {
      ++_numbers;
      _number_sum += value;
    }

    inline void add_boolean(bool value)
    {
      if (value)
      {
        ++_trues;
      }
      else
      {
        ++_falses;
      }
    }

    inline void add_null()
    {
      ++_nulls;
    }

    void write_json(std::ostream& output) const
    {
      output << std::setprecision(17)
        << "{\"objects\":" << _objects
        << ",\"arrays\":" << _arrays
        << ",\"keys\":" << _keys
        << ",\"strings\":" << _strings
        << ",\"numbers\":" << _numbers
        << ",\"trues\":" << _trues
        << ",\"falses\":" << _falses
        << ",\"nulls\":" << _nulls
        << ",\"text-bytes\":" << _text_bytes
        << ",\"text-checksum\":" << _text_checksum
        << ",\"number-sum\":" << _number_sum << "}";
    }

  private:
    inline void add_text(const char* text, std::size_t length)
    {
      _text_bytes += length;
      if (_verify)
      {
        // a sum does not depend on the order, some libraries sort the keys.
        _text_checksum += crc32(text, length);
      }
    }

    bool _verify;
    std::uint64_t _objects = 0;
    std::uint64_t _arrays = 0;
    std::uint64_t _keys = 0;
    std::uint64_t _strings = 0;
    std::uint64_t _numbers = 0;
    std::uint64_t _trues = 0;
    std::uint64_t _falses = 0;
    std::uint64_t _nulls = 0;
    std::uint64_t _text_bytes = 0;
    std::uint64_t _text_checksum = 0;
    double _number_sum = 0;
  };

  struct dataset
  {
    std::string name;
    std::string json;
  };

  // The names and values used by the `build` scenario, the same for everybody.
  // run_benchmarks.py has the same values to verify what was created.
  static const char* const BUILD_NAME = "A record with a name";
  static const char* const BUILD_TAGS[] = { "red", "green", "blue" };
  static constexpr double BUILD_SCORE = 1.5;
  static constexpr int BUILD_SIZES[] = { 10, 1000 };
  static constexpr int LOOKUP_SIZES[] = { 10, 1000 };

  inline std::vector<std::string> make_lookup_keys(int number_of_keys)
  {
    std::vector<std::string> keys;
    keys.reserve(number_of_keys);
    for (int i = 0; i < number_of_keys; ++i)
    {
      // 7 and the sizes are co-prime, so we get every key once, but not in the document order.
      const int index = (i * 7 + 3) % number_of_keys;
      keys.push_back("property_" + std::to_string(index));
    }
    return keys;
  }

  inline std::string make_lookup_json(int number_of_keys)
  {
    std::string json = "{";
    for (int i = 0; i < number_of_keys; ++i)
    {
      json += (i == 0 ? "\"property_" : ",\"property_") + std::to_string(i) + "\":" + std::to_string(i);
    }
    return json + "}";
  }

  template<typename Adapter>
  void read_benchmark(benchmark::State& state, const dataset* data)
  {
    Adapter adapter;
    adapter.prepare(data->json);
    for (auto _ : state)
    {
      bool parsed = adapter.parse();
      benchmark::DoNotOptimize(parsed);
      adapter.release();
    }
  }

  template<typename Adapter>
  void read_and_use_benchmark(benchmark::State& state, const dataset* data)
  {
    Adapter adapter;
    adapter.prepare(data->json);
    for (auto _ : state)
    {
      adapter.parse();
      document_statistics statistics(false);
      adapter.visit(statistics);
      benchmark::DoNotOptimize(statistics);
      adapter.release();
    }
  }

  template<typename Adapter>
  void write_benchmark(benchmark::State& state, const dataset* data, bool indented)
  {
    Adapter adapter;
    adapter.prepare(data->json);
    adapter.parse();
    for (auto _ : state)
    {
      const char* text = adapter.write(indented);
      benchmark::DoNotOptimize(text);
      benchmark::ClobberMemory();
    }
    adapter.release();
  }

  template<typename Adapter>
  void lookup_benchmark(benchmark::State& state, int number_of_keys)
  {
    const auto keys = make_lookup_keys(number_of_keys);
    Adapter adapter;
    adapter.prepare(make_lookup_json(number_of_keys));
    adapter.parse();
    for (auto _ : state)
    {
      std::int64_t total = adapter.lookup(keys);
      benchmark::DoNotOptimize(total);
    }
    adapter.release();
  }

  template<typename Adapter>
  void build_benchmark(benchmark::State& state, int number_of_records)
  {
    Adapter adapter;
    for (auto _ : state)
    {
      int number_of_items = adapter.build(number_of_records);
      benchmark::DoNotOptimize(number_of_items);
    }
  }

  inline void write_file(const std::string& path, const std::string& content)
  {
    std::ofstream file(path, std::ios::binary);
    file << content;
  }

  // Write everything the library read, wrote and created.
  // It is run_benchmarks.py that checks it, using the python json module as the reference.
  template<typename Adapter>
  void verify(const std::vector<dataset>& datasets, const std::string& directory)
  {
    for (const auto& data : datasets)
    {
      Adapter adapter;
      adapter.prepare(data.json);
      std::ofstream statistics_file(directory + "/" + data.name + ".statistics.json", std::ios::binary);
      if (!adapter.parse())
      {
        statistics_file << "{\"error\":\"could not parse\"}";
        continue;
      }
      document_statistics statistics(true);
      adapter.visit(statistics);
      statistics.write_json(statistics_file);
      write_file(directory + "/" + data.name + ".write_minified.json", adapter.write(false));
      write_file(directory + "/" + data.name + ".write_indented.json", adapter.write(true));
      adapter.release();
    }

    for (const int number_of_keys : LOOKUP_SIZES)
    {
      Adapter adapter;
      adapter.prepare(make_lookup_json(number_of_keys));
      adapter.parse();
      const auto total = adapter.lookup(make_lookup_keys(number_of_keys));
      write_file(directory + "/lookup." + std::to_string(number_of_keys) + ".json", std::to_string(total));
      adapter.release();
    }

    if constexpr (Adapter::can_build)
    {
      for (const int number_of_records : BUILD_SIZES)
      {
        Adapter adapter;
        write_file(directory + "/build." + std::to_string(number_of_records) + ".json", adapter.write_built(number_of_records));
      }
    }
  }

  // We use the real time as the resolution of the cpu time on Windows is only ~16ms.
  template<typename Adapter>
  void register_benchmarks(const std::vector<dataset>& datasets)
  {
    for (const auto& data : datasets)
    {
      benchmark::RegisterBenchmark("read/" + data.name, read_benchmark<Adapter>, &data)->UseRealTime();
      benchmark::RegisterBenchmark("read_and_use/" + data.name, read_and_use_benchmark<Adapter>, &data)->UseRealTime();
      benchmark::RegisterBenchmark("write_minified/" + data.name, write_benchmark<Adapter>, &data, false)->UseRealTime();
      benchmark::RegisterBenchmark("write_indented/" + data.name, write_benchmark<Adapter>, &data, true)->UseRealTime();
    }
    for (const int number_of_keys : LOOKUP_SIZES)
    {
      benchmark::RegisterBenchmark("lookup/" + std::to_string(number_of_keys), lookup_benchmark<Adapter>, number_of_keys)->UseRealTime();
    }
    if constexpr (Adapter::can_build)
    {
      for (const int number_of_records : BUILD_SIZES)
      {
        benchmark::RegisterBenchmark("build/" + std::to_string(number_of_records), build_benchmark<Adapter>, number_of_records)->UseRealTime();
      }
    }
  }

  // usage: bench_xyz [--verify=directory] [google benchmark arguments] name=file.json ...
  template<typename Adapter>
  int run(int argc, char** argv)
  {
    try
    {
      benchmark::Initialize(&argc, argv);
      const std::string verify_argument = "--verify=";
      std::string verify_directory;
      std::vector<dataset> datasets;
      for (int i = 1; i < argc; ++i)
      {
        const std::string argument = argv[i];
        if (argument.compare(0, verify_argument.size(), verify_argument) == 0)
        {
          verify_directory = argument.substr(verify_argument.size());
          continue;
        }
        const auto separator = argument.find('=');
        if (separator == std::string::npos)
        {
          std::cerr << "Invalid argument: " << argument << "\n";
          return 1;
        }
        std::ifstream file(argument.substr(separator + 1), std::ios::binary);
        if (!file)
        {
          std::cerr << "Could not open: " << argument << "\n";
          return 1;
        }
        datasets.push_back({ argument.substr(0, separator),
          std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()) });
      }

      if (!verify_directory.empty())
      {
        verify<Adapter>(datasets, verify_directory);
        return 0;
      }
      register_benchmarks<Adapter>(datasets);
      benchmark::RunSpecifiedBenchmarks();
      benchmark::Shutdown();
      return 0;
    }
    catch (const std::exception& error)
    {
      std::cerr << "Error: " << error.what() << "\n";
      return 1;
    }
  }
}
