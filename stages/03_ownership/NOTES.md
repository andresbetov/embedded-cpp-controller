# Ownership of the controller

## What you build

You build a function that records one sample and updates the commanded duty.

## What you should see

The app prints `duty=0 count=0` and exits 0. The test `CallerKeepsDuty` fails.

## Why

This function takes the controller by value. The call then works on a copy. Writes on that copy end when the function returns. The caller still holds the original object. This mistake is updating a copy instead of the caller's controller.

## Alternatives

You can return a controller by value and let the caller store that object. You can also pass a pointer to the caller's controller and write through that pointer.

## Common errors

You check the object inside the function and stop there. The caller never sees those writes. You change a field and forget that the parameter is a separate object.

## The file you edit

`stages/03_ownership/apply.hpp`

## The command you run

```
cmake --build build/gcc --target stage03_test
./build/gcc/stage03_test --gtest_filter=*CallerKeepsDuty
```

## Where you write the justification

`stages/03_ownership/JUSTIFICATION.md`
