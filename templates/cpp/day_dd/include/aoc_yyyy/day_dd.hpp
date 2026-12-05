#pragma once

#include <cstdint>
#include <istream>
#include <vector>

namespace aoc_yyyy {

  class DayDd {
   public:
    using T = bool; // TODO: change this to whatever

    DayDd(std::istream& input);

    uint64_t solvePartOne() const;
    uint64_t solvePartTwo() const;

   private:
    std::vector<T> inputData_;

    static std::vector<T> readData(std::istream& input);
  };

}  // namespace aoc_yyyy

