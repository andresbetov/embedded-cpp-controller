#include "ecc/types.hpp"

#include <cstdio>

int main() {
  const ecc::Temperature temperature{37000};
  std::printf("temp_mC=%d\n", static_cast<int>(temperature.millicelsius));
  return 0;
}
