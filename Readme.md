# Project Name

Perfer is trivial header only linux based library for measuring performance.
Right now it can measure only generalized hardware events such as: instructions, cycles, cache misses etc.
At the moment only counted events are supported.

## Build

```bash
cmake --preset debug/release
cmake --build --preset debug/release
```

## Usage

main.cpp contains simple example how to measure l1 data cache accesses

## Limitiations

Not all events that you can select for measurement may be available on your hardware, if you select one and run it, the exception will be thrown.

## Dependencies

- vcpkg
- gtest
