# Stack and queue

A C++20 exercise with a stack and a bounded queue. The `min()` operation returns the minimum queue value in O(1) time.

Build the application and Google Test suite with CMake:

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```
