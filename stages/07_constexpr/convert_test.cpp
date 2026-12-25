#include "convert.hpp"

#include <gtest/gtest.h>

TEST(ConvertCount, EndpointTemperatures) {
  EXPECT_EQ(ecc::convert_count(ecc::AdcCount{0}).millicelsius, 0);
  EXPECT_EQ(ecc::convert_count(ecc::AdcCount{4095}).millicelsius, ecc::kTempMaxMc);
}

TEST(ConvertCount, MidCountIsLinear) {
  EXPECT_EQ(ecc::convert_count(ecc::AdcCount{1000}).millicelsius, 24420);
}
