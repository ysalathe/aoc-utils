#pragma once

#include <cpp_utils/array2d.hpp>

#include <functional>
#include <limits>
#include <vector>

namespace cpp_utils {

  template <typename T>
    requires std::numeric_limits<T>::is_integer
  inline auto ceilDiv(T numerator, T denominator) {
    // Computes the ceiling of the division numerator / denominator
    // The argument type must be integers.
    return (numerator + denominator - 1) / denominator;
  }

  template <class T>
  inline void hashCombine(std::size_t& seed, const T& v) {
    std::hash<T> hasher;
    seed ^= hasher(v) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
  }

  template <typename T, typename CoefT>
  size_t gauss(Array2DBase<CoefT>& m, std::vector<T>& b);

  template <typename T, typename CoefT>
  std::vector<T> gaussBacksubst(const Array2DBase<CoefT>& mat, const std::vector<T>& b);

}  // namespace cpp_utils

#include "_template_definitions/math.ipp"
