#pragma once

#include <cstddef>
#include <string_view>

namespace ecc {

std::string_view view_from(const char* data, std::size_t size);

}  // namespace ecc
