// A generic 2D array implementation with support for dense and sparse arrays,
// iterators in various directions, and utility functions.
// TODO(YSA): Idea: implement coordinate view that allows to get the coordinates instead of the
// elements of the range

#pragma once

#include "array2d_iter.hpp"
#include "array2d_range.hpp"
#include "coords2d.hpp"
#include "input.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <functional>
#include <iterator>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

namespace cpp_utils {

  // Abstract base class for 2D arrays
  template <typename T>
  class Array2DBase {
   public:
    static constexpr Direction default_direction = Direction::East;
    static constexpr bool default_flatten = false;

    using reference = std::vector<T>::reference;
    using const_reference = std::vector<T>::const_reference;

    Array2DBase(std::tuple<Array2DDim, Array2DDim> dimensions)
        : num_rows_{std::get<0>(dimensions)}, num_columns_{std::get<1>(dimensions)} {}

    virtual ~Array2DBase() = default;

    virtual reference operator()(Array2DDim row, Array2DDim col) = 0;
    virtual const_reference operator()(Array2DDim row, Array2DDim col) const = 0;

    reference operator()(Array2DCoords coords) {
      return (*this)(coords.row(), coords.col());
    }

    const_reference operator()(Array2DCoords coords) const {
      return (*this)(coords.row(), coords.col());
    }

    reference operator()(Array2DCoordsSigned coords) {
      if (!this->is_valid_index(coords)) {
        throw std::out_of_range(fmt::format("coords {} are not valid", coords));
      }
      return (*this)(coords.row(), coords.col());
    }

    const_reference operator()(Array2DCoordsSigned coords) const {
      if (!this->is_valid_index(coords)) {
        throw std::out_of_range(fmt::format("coords {} are not valid", coords));
      }
      return (*this)(coords.row(), coords.col());
    }

    auto num_rows() const { return num_rows_; }
    auto num_columns() const { return num_columns_; }

    std::tuple<Array2DDim, Array2DDim> dimensions() const { return {num_rows_, num_columns_}; }

    bool is_valid_index(Array2DDim row, Array2DDim col) const {
      return row < num_rows_ && col < num_columns_;
    }

    bool is_valid_index(Array2DCoords coords) const {
      return is_valid_index(coords.row(), coords.col());
    }

    bool is_valid_index(Array2DCoordsSigned coords) const {
      if (coords.row() < 0 || coords.col() < 0) {
        return false;
      }
      return is_valid_index(coords.row(), coords.col());
    }

    Array2DCoords upper_left_corner() const { return Array2DCoords{0, 0}; }
    Array2DCoords upper_right_corner() const {
      return Array2DCoords{0, num_columns_ - 1};
    }
    Array2DCoords lower_left_corner() const {
      return Array2DCoords{num_rows_ - 1, 0};
    }
    Array2DCoords lower_right_corner() const {
      return Array2DCoords{num_rows_ - 1, num_columns_ - 1};
    }

    Array2DCoordsSigned step_coords_towards_direction(Array2DCoordsSigned coords,
                                                Direction direction,
                                                bool flatten = false) const;

    std::optional<Array2DCoords> step_coords_towards_direction(Array2DCoords coords,
                                                Direction direction,
                                                bool flatten = false) const;

    using Iterator = Array2DIterator<Array2DBase, T, false>;
    using ConstIterator = Array2DIterator<Array2DBase, T, true>;

    // Iterator functions that flatten the array
    Iterator begin(Direction direction = default_direction);
    ConstIterator begin(Direction direction = default_direction) const;

    Iterator end(Direction direction = default_direction);
    ConstIterator end(Direction direction = default_direction) const;

    // Iterators for specific rows
    Iterator begin_row(Array2DDim rowIdx);
    ConstIterator begin_row(Array2DDim rowIdx) const;
    Iterator end_row(Array2DDim rowIdx);
    ConstIterator end_row(Array2DDim rowIdx) const;

    // Range functions
    using Range = Array2DRange<Array2DBase, T, false>;
    using ConstRange = Array2DRange<Array2DBase, T, true>;

    Range range_from(Array2DCoords start_coords,
                     Direction direction = default_direction,
                     bool flatten = default_flatten);
    ConstRange range_from(Array2DCoords start_coords,
                          Direction direction = default_direction,
                          bool flatten = default_flatten) const;

    Range row_range(Array2DDim rowIdx, int startCol = 0);
    ConstRange row_range(Array2DDim rowIdx, int startCol = 0) const;

   private:
    friend class Array2DRange<Array2DBase, T, false>;
    friend class Array2DRange<Array2DBase, T, true>;

    Array2DCoords flatten_begin_coords(Direction direction) const;
    Array2DCoordsSigned flatten_end_coords(Direction direction) const;

    Array2DCoordsSigned end_coords(Array2DCoords start_coords, Direction direction) const;

    Array2DDim num_rows_;
    Array2DDim num_columns_;
  };

  template <typename T>
  class Array2D : public Array2DBase<T> {
    using base = Array2DBase<T>;

   public:
    // Constructors
    Array2D(std::tuple<Array2DDim, Array2DDim> dimensions)
        : base(dimensions),
          data_(std::get<0>(dimensions), std::vector<T>(std::get<1>(dimensions))) {}

    Array2D(std::vector<std::vector<T>> data)
        : base({data.size(), data.at(0).size()}), data_{std::move(data)} {
      assert(std::all_of(data.begin(), data.end(),
                         [this](auto const& row) { return row.size() == base::num_columns(); }));
    }

    Array2D(std::tuple<Array2DDim, Array2DDim> dimensions, T const& value)
        : base(dimensions),
          data_(std::get<0>(dimensions), std::vector<T>(std::get<1>(dimensions), value)) {}

    Array2D(std::tuple<Array2DDim, Array2DDim> dimensions,
            std::span<const T> const& values,
            Direction direction = base::default_direction)
        : base(dimensions),
          data_(std::get<0>(dimensions), std::vector<T>(std::get<1>(dimensions))) {
      assert(values.size() == base::num_rows() * base::num_columns());

      std::ranges::transform(values, base::begin(direction),
                             [](auto const& value) { return value; });
    }

    using base::operator();

    typename base::reference operator()(Array2DDim row, Array2DDim col) override {
      return data_.at(row).at(col);
    }

    typename base::const_reference operator()(Array2DDim row, Array2DDim col) const override {
      return data_.at(row).at(col);
    }

   private:
    std::vector<std::vector<T>> data_;
  };

  template <typename T>
  class SparseArray2D : virtual public Array2DBase<T> {
    using base = Array2DBase<T>;

   public:
    // Constructors
    SparseArray2D(Array2DDim num_rows, Array2DDim num_columns, T empty_element)
        : base({num_rows, num_columns}), empty_element_(empty_element) {}

    SparseArray2D(std::tuple<Array2DDim, Array2DDim> dimensions, T empty_element)
        : base(dimensions), empty_element_(empty_element) {}

    SparseArray2D(std::vector<std::vector<T>> data, T empty_element);

    SparseArray2D(int num_rows,
                  int num_columns,
                  std::span<const T> const& values,
                  T empty_element,
                  Direction direction = base::default_direction);

    SparseArray2D(std::tuple<Array2DDim, Array2DDim> dimensions,
                  std::span<const T> const& values,
                  T empty_element,
                  Direction direction = base::default_direction);

    SparseArray2D(const Array2D<T>& arr, T empty_element);

    using base::operator();
    typename base::reference operator()(Array2DDim row, Array2DDim col) override;
    typename base::const_reference operator()(Array2DDim row, Array2DDim col) const override;

    typename base::const_reference empty_element() const { return empty_element_; }

    Array2DDim size() const { return data_.size(); }

    auto const& elements() const { return data_; }

    void cleanup();

    bool is_empty(Array2DCoords const& coords) const {
      return !data_.contains(coords) || data_.at(coords) == empty_element_;
    }

    std::optional<Array2DCoords> find_coords_of_non_empty_element_in_direction(
        Array2DCoords const& coords,
        Direction direction) const;

    std::optional<Array2DCoords> find_coords_of_non_empty_element_east(
        Array2DCoords const& coords) const;

    std::optional<Array2DCoords> find_coords_of_non_empty_element_west(
        Array2DCoords const& coords) const;

    std::optional<Array2DCoords> find_coords_of_non_empty_element_south(
        Array2DCoords const& coords) const;

    std::optional<Array2DCoords> find_coords_of_non_empty_element_north(
        Array2DCoords const& coords) const;

   private:
    Coords2DMap<Array2DDim, T> data_;
    T empty_element_;
    std::optional<Array2DCoords> cleanup_coords_;
  };

}  // namespace cpp_utils

// Helper trait to check if a type is derived from Array2DBase
template <typename T>
struct is_array2d_base : std::false_type {};

template <typename T>
struct is_array2d_base<cpp_utils::Array2DBase<T>> : std::true_type {};

template <typename T>
inline constexpr bool is_array2d_base_v = is_array2d_base<T>::value;

#include "_template_definitions/array2d.ipp"
