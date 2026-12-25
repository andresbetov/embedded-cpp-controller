# Embedded C++ controller

You build a host program that pretends each pass is one bare-metal tick. The program converts scripted ADC counts, keeps eight samples, and commands a heater duty. A fault forces that duty to 0 and holds it there.

Configure each build from the repository root.

```
cmake -S . -B build/gcc -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=g++
cmake -S . -B build/gcc-san -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=g++ -DECC_SANITIZE=ON
cmake -S . -B build/clang -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=clang++
cmake -S . -B build/clang-san -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=clang++ -DECC_SANITIZE=ON
```

Build the directory you configured before you run tests.

```
cmake --build build/gcc
```

The green run is `ctest --test-dir build/gcc -L capstone --output-on-failure`.

A ctest run with no label executes the failing stage tests. Those failures are the work for the stage you are on.

Start at `stages/01_tick/NOTES.md`.

Finish each justification before you open the next stage. Do not open `instructor/DEFECTS.md` until those files are written.
