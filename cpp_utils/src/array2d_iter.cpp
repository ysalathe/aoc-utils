#include <cpp_utils/array2d_iter.hpp>

namespace cpp_utils {

  Array2DCoordsSigned to_signed_coords(Array2DCoords coords) {
    return Array2DCoordsSigned{static_cast<Array2DDimSigned>(coords.row()),
                               static_cast<Array2DDimSigned>(coords.col())};
  }

  std::optional<Array2DCoords> from_signed_coords(Array2DCoordsSigned coords) {
    if (coords.row() < 0 || coords.col() < 0) {
      return {};
    }
    return Array2DCoords{static_cast<Array2DDim>(coords.row()),
                         static_cast<Array2DDim>(coords.col())};
  }

}
