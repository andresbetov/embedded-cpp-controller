ecc_add_stage(
  NAME stage04
  SAN_TEST
  EXTRA_LABELS san
  APP main.cpp format.cpp view_from.cpp
  TEST format_test.cpp format.cpp view_from.cpp)
