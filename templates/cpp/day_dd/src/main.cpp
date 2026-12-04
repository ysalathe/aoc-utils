#include "aoc_yyyy/day_dd.hpp"

#include <fstream>
#include <string_view>
#include <fmt/core.h>


int main() {

  constexpr std::string_view filename = "input.txt";

  try {

    std::ifstream input(filename.begin());

    if (!input.is_open()) {
      throw std::runtime_error(fmt::format("unable to open file {}", filename));
    }

    aoc_yyyy::DayDd day(input);

    const auto part1_result = day.solvePartOne();
    fmt::print("Part 1: {}\n", part1_result);

//    const auto part2_result = day.solvePartTwo();
//    fmt::print("Part 2: {}\n", part2_result);

  } catch (const std::exception& e) {
    fmt::print(stderr, "Error: {}\n", e.what());
    return 1;
  }
  return 0;
}
