add_library(ecc_flags INTERFACE)

target_compile_features(ecc_flags INTERFACE cxx_std_20)
target_compile_options(ecc_flags INTERFACE
  -Wall
  -Wextra
  -Werror
  -Wpedantic
  -Wconversion
  -fno-exceptions
  -fno-rtti)
target_compile_definitions(ecc_flags INTERFACE
  _GLIBCXX_ASSERTIONS
  _POSIX_C_SOURCE=200809L)

if(ECC_SANITIZE)
  target_compile_options(ecc_flags INTERFACE
    -fsanitize=address,undefined
    -fno-sanitize-recover=all
    -fno-omit-frame-pointer)
  target_link_options(ecc_flags INTERFACE
    -fsanitize=address,undefined
    -fno-sanitize-recover=all)
endif()
