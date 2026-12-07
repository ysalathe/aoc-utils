#pragma once

#include "array2d.hpp"

#include <fmt/core.h>
#include <fmt/format.h>
#include <fmt/ranges.h>

namespace fmt {

  template <typename T>
  struct formatter<cpp_utils::Coords2D<T>> {
    constexpr auto parse(format_parse_context& ctx) { return ctx.begin(); }

    template <typename FormatContext>
    auto format(const cpp_utils::Coords2D<T>& coords, FormatContext& ctx)  const {
      return fmt::format_to(ctx.out(), "({}, {})", coords.row(), coords.col());
    }
  };

  // needed to make the formatter compatible with fmt::ranges
  // see https://github.com/fmtlib/fmt/issues/2735
  template <typename T>
  struct is_range<cpp_utils::Coords2D<T>, char> : std::false_type {};

}  // namespace fmt
