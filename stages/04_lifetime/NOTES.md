# Lifetime of a view

## What you build

You build a formatter that writes a temperature into a buffer the caller owns. The function returns a view of those bytes.

## What you should see

The app prints `temp_mC=37000` and exits 0. The app does not call the formatter. The sanitizer build of `stage04_test` fails.

## Why

The caller owns the buffer. A view is a pointer and a length. It does not keep the characters alive after that storage ends. This mistake is a view that outlives its storage.

## Alternatives

You can return the temperature as an integer and let the caller print it. You can also write the digits into the caller buffer and return how many bytes you wrote.

## Common errors

You return a view of storage that ends when the function returns. You read that view after the call.

## The file you edit

`stages/04_lifetime/format.cpp`

Do not edit `stages/04_lifetime/view_from.cpp`.

## The command you run

```
cmake -S . -B build/gcc-san -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=g++ -DECC_SANITIZE=ON
cmake --build build/gcc-san --target stage04_test
./build/gcc-san/stage04_test
```

## Where you write the justification

`stages/04_lifetime/JUSTIFICATION.md`
