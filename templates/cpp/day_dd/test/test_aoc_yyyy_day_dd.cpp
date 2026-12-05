#include "aoc_yyyy/day_dd.hpp"

#include <sstream>
#include <string>
#include <utility>
#include <gtest/gtest.h>

namespace {

  using ParamT = std::pair<std::string, uint64_t>;
  class ExamplesPart1 : public testing::TestWithParam<ParamT> {
  };

  TEST_P(ExamplesPart1, Check) {
    const auto example = GetParam(); 
    std::istringstream input(example.first);
    aoc_yyyy::DayDd day(input);
    auto result = day.solvePartOne();
    EXPECT_EQ(result, example.second);
  }

  // TODO: update test parameters
  INSTANTIATE_TEST_SUITE_P(Aoc2026DayDd, ExamplesPart1,
    testing::Values(
      std::make_pair((
        "#...#\n"
        ".....\n"
        ".....\n"
        ".....\n"
        "#...#\n"
      ), 1),
      std::make_pair((
        "#####\n"
        "#####\n"
        "#####\n"
        "#####\n"
        "#####\n"
      ), 30)
    ));

// TODO: uncomment the following block for part 2
/*
  class ExamplesPart2 : public testing::TestWithParam<ParamT> {
  };

  TEST_P(ExamplesPart2, Check) {
    const auto example = GetParam();
    std::istringstream input(example.first);
    aoc_yyyy::DayDd day(input);
    auto result = day.solvePartTwo();
    EXPECT_EQ(result, example.second);
  }

  INSTANTIATE_TEST_SUITE_P(Aoc2026DayDd, ExamplesPart2,
    testing::Values(
      std::make_pair((
          "#..#..#\n"
          ".......\n"
          ".......\n"
          "#..#..#\n"
          ".......\n"
          ".......\n"
          "#..#..#\n"
        ), 6)
    ));
*/

}  // namespace
