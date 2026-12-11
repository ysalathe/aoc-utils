#pragma once

#include <cpp_utils/math.hpp>

#include <algorithm>
#include <cassert>
#include <ranges>

namespace cpp_utils {

  template <typename T, typename CoefT>
  size_t gauss(Array2DBase<CoefT>& mat, std::vector<T>& b) {
    // Gauss' elimination algorithm
    // brings mat into upper echelon form and permutes b accordingly
    // returns the number of successfully processed rows (rank)

    const auto m = mat.num_rows();
    const auto n = mat.num_columns();

    uint32_t h = 0;
    uint32_t k = 0;
    while (h < m && k < n) {
      // find non-zero pivot
      CoefT maxAbsPivot = std::fabs(mat(h, k));
      uint32_t maxIdx = h;
      for (uint32_t i = h + 1; i < m; i++) {
        const auto absPivot = std::fabs(mat(i, k));
        if (absPivot >= maxAbsPivot) {
          maxAbsPivot = absPivot;
          maxIdx = i;
        }
      }

      if (maxAbsPivot == 0) {
        // no non-zero pivot found, move to the next column
        k++;
        continue;
      }

      for (size_t j = k; j < n; j++) {
        std::swap(mat(h, j), mat(maxIdx, j));
      }
      std::swap(b.at(h), b.at(maxIdx));

      assert(mat(h, k) != 0);

      for (uint32_t i = h + 1; i < m; i++) {
        CoefT f = mat(i, k) / mat(h, k);
        // fill the lower part of the pivot column with zeros
        mat(i, k) = 0;
        for (uint32_t j = k + 1; j < n; j++) {
          mat(i, j) = mat(i, j) - mat(h, j) * f;
        }
        b.at(i) = b.at(i) - b.at(h) * f;
      }
      h++;
      k++;
    }
    return h;
  }


  template <typename T, typename CoefT>
  std::vector<T> gaussBacksubst(const Array2DBase<CoefT>& mat, const std::vector<T>& b) {
    // m must be already in upper-triangular form (call gauss for that)
    // only provides solutions if determined

    const auto m = mat.num_rows();
    const auto n = mat.num_columns();

    std::vector<std::optional<T>> solutions{n};

    uint32_t rowIdx = m;

    while (rowIdx-- != 0) {
      // find first non-zero column
      uint32_t colIdx = 0;
      while (colIdx < n && mat(rowIdx, colIdx) == 0) {
        colIdx++;
      }
      if (colIdx == n) {
        // the row is empty, go one row higher
        continue;
      }
      std::optional<T> rhs = b.at(rowIdx);
      for (size_t j = colIdx + 1; j < n; j++) {
        if (mat(rowIdx, j) != 0 && !solutions.at(j).has_value()) {
          // underdetrmined: pick a solution
          solutions.at(j) = T{};
        }
        *rhs -= mat(rowIdx, j) * *solutions.at(j);
      }
      if (rhs.has_value()) {
        solutions.at(colIdx) = *rhs / mat(rowIdx, colIdx);
      }
    }

    std::vector<T> ret;
    std::ranges::transform(solutions, std::back_inserter(ret), [](auto s) { return s.has_value() ? *s : T{}; });
    return ret;
  }

};
