#include "apply.hpp"

#include <cstdio>

int main() {
  ecc::Controller controller{};
  ecc::apply(controller, ecc::Temperature{0});
  std::printf("duty=%u count=%u\n", static_cast<unsigned>(controller.commanded.percent),
              static_cast<unsigned>(controller.history.count));
  return 0;
}
