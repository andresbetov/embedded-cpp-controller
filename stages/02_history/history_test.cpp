#include "history.hpp"

#include <gtest/gtest.h>

TEST(HistoryAverage, PartialHistoryAverage) {
  ecc::History history{};
  ecc::push(history, ecc::Temperature{1000});
  ecc::push(history, ecc::Temperature{2000});
  ecc::push(history, ecc::Temperature{3000});
  EXPECT_EQ(ecc::average(history).millicelsius, 2000);
}
