#include "format.hpp"

#include "view_from.hpp"

#include <cstdio>

namespace ecc {

std::string_view format_temperature(Temperature temperature, char* buf, std::size_t buf_size) {
  (void)buf;
  (void)buf_size;
  char local[32];
  const int written = std::snprintf(local, sizeof local, "%d", temperature.millicelsius);
  std::size_t size = 0;
  if (written > 0) {
    size = static_cast<std::size_t>(written);
  }
  return view_from(local, size);
}

}  // namespace ecc
