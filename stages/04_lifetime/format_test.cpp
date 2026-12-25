#include "format.hpp"

#include <gtest/gtest.h>

TEST(FormatTemperature, CallerBuffer) {
  char buf[32] = {};
  const std::string_view text = ecc::format_temperature(ecc::Temperature{37000}, buf, sizeof buf);
  EXPECT_EQ(text[0], '3');
}
