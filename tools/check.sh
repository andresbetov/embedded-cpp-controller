#!/bin/sh
set -eu

root=$(CDPATH= cd -- "$(dirname "$0")/.." && pwd)
cd "$root"

configure() {
  dir=$1
  compiler=$2
  extra=$3
  # shellcheck disable=SC2086
  cmake -S . -B "$dir" -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER="$compiler" $extra
  cmake --build "$dir" -j
}

configure build/gcc g++ ""
configure build/gcc-san g++ -DECC_SANITIZE=ON
configure build/clang clang++ ""
configure build/clang-san clang++ -DECC_SANITIZE=ON

ctest --test-dir build/gcc -L capstone --output-on-failure
ctest --test-dir build/gcc-san -L capstone --output-on-failure
ctest --test-dir build/clang -L capstone --output-on-failure
ctest --test-dir build/clang-san -L capstone --output-on-failure

( cd build/gcc && "${root}/tests/smoke.sh" )

if ctest --test-dir build/gcc -N | grep -q 'stage04_test'; then
  printf 'stage04_test must not be registered when ECC_SANITIZE is off\n' >&2
  exit 1
fi
if ! ctest --test-dir build/gcc-san -N -L san | grep -q 'stage04_test'; then
  printf 'stage04_test missing from the sanitizer configure\n' >&2
  exit 1
fi
if ! ctest --test-dir build/gcc -N -L learner | grep -q 'stage01_test'; then
  printf 'stage01_test missing learner label\n' >&2
  exit 1
fi

run_filter() {
  bin=$1
  filter=$2
  "$bin" --gtest_filter="$filter"
}

if ! run_filter ./build/gcc/stage05_test '*SuccessTickRecordsDuration' >/dev/null 2>&1; then
  printf 'SuccessTickRecordsDuration must pass\n' >&2
  exit 1
fi
if run_filter ./build/gcc/stage05_test '*FaultTickStillRecordsDuration' >/dev/null 2>&1; then
  printf 'FaultTickStillRecordsDuration must fail\n' >&2
  exit 1
fi
if ! run_filter ./build/gcc/stage07_test '*EndpointTemperatures' >/dev/null 2>&1; then
  printf 'EndpointTemperatures must pass\n' >&2
  exit 1
fi
if run_filter ./build/gcc/stage07_test '*MidCountIsLinear' >/dev/null 2>&1; then
  printf 'MidCountIsLinear must fail\n' >&2
  exit 1
fi

expect_fail() {
  label=$1
  bin=$2
  if [ ! -x "$bin" ]; then
    printf 'missing %s\n' "$bin" >&2
    exit 1
  fi
  if "$bin" >/dev/null 2>&1; then
    printf '%s passed, but the planted bug must fail it\n' "$label" >&2
    exit 1
  fi
}

expect_fail stage01_test ./build/gcc/stage01_test
expect_fail stage02_test ./build/gcc/stage02_test
expect_fail stage03_test ./build/gcc/stage03_test
expect_fail stage05_test ./build/gcc/stage05_test
expect_fail stage06_test ./build/gcc/stage06_test
expect_fail stage07_test ./build/gcc/stage07_test
expect_fail stage04_test ./build/gcc-san/stage04_test

expect_app() {
  bin=$1
  want=$2
  if [ ! -x "$bin" ]; then
    printf 'missing %s\n' "$bin" >&2
    exit 1
  fi
  out=$("$bin") || {
    printf '%s exited non-zero\n' "$bin" >&2
    exit 1
  }
  printf '%s\n' "$out" | grep -F -q -- "$want" || {
    printf '%s did not print %s\n' "$bin" "$want" >&2
    printf '%s\n' "$out" >&2
    exit 1
  }
}

for dir in build/gcc build/gcc-san build/clang build/clang-san; do
  expect_app "$dir/stage01" 'elapsed_ns=1200000000'
  expect_app "$dir/stage02" 'average_mC=0'
  expect_app "$dir/stage03" 'duty=0 count=0'
  expect_app "$dir/stage04" 'temp_mC=37000'
  expect_app "$dir/stage05" 'ok_ns=1000 fault_ns=0'
  expect_app "$dir/stage06" 'duty=100 fault=none'
  expect_app "$dir/stage07" 'adc=1000 temp_mC=0'
done
