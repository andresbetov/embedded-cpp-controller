#include "view_from.hpp"

namespace ecc {

std::string_view view_from(const char* data, std::size_t size) {
  return std::string_view{data, size};
}

}  // namespace ecc
