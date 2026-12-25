ecc_add_stage(
  NAME stage06
  LIBS ecc_core
  APP main.cpp tick.cpp
  TEST tick_test.cpp tick.cpp)
