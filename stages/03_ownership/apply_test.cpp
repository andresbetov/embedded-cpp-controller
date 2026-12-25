#include "apply.hpp"

#include <gtest/gtest.h>

TEST(ApplyOwnership, CallerKeepsDuty) {
  ecc::Controller controller{};
  ecc::apply(controller, ecc::Temperature{0});
  EXPECT_EQ(static_cast<int>(controller.commanded.percent), 100);
  EXPECT_EQ(static_cast<int>(controller.history.count), 1);
}
