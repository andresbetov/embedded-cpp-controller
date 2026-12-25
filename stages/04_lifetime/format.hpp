#pragma once

#include "ecc/types.hpp"

#include <cstddef>
#include <string_view>

namespace ecc {

std::string_view format_temperature(Temperature temperature, char* buf, std::size_t buf_size);

}  // namespace ecc
