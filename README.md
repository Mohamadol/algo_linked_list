# Linked List Practice (C++ / CMake)

A minimal practice project to implement a **templated singly linked list** in C++.  
The project separates **declarations** (`linked_list.h`) and **template definitions** (`linked_list.tpp`) so code compiles cleanly while keeping the header tidy.

## Project Layout

```
.
├── CMakeLists.txt
├── main.cpp            # Test driver (append/prepend/add/remove/contains/clear)
├── linked_list.h       # Declarations (template class + prototypes)
└── linked_list.tpp     # Definitions (template method implementations)
```

> **Note:** With templates, implementations must be visible at the point of use.  
> We include `linked_list.tpp` at the end of `linked_list.h`.

## Build & Run

### Linux / macOS (Clang/GCC)
```bash
mkdir -p build
cd build
cmake ..
cmake --build . -j
./linked_list_test
```

### Windows (MSVC)
```powershell
mkdir build
cd build
cmake -G "Ninja" ..      # or "Visual Studio 17 2022"
cmake --build . -j
.\linked_list_test.exe
```

## Developer Tips

- **Warnings on:** `-Wall -Wextra -pedantic` (non-MSVC) via CMake.
- **Sanitizers (Clang/GCC):** optionally build with address/UB sanitizers:
  ```bash
  cd build && cmake -DCMAKE_BUILD_TYPE=Debug -DENABLE_ASAN=ON ..
  cmake --build .
  ASAN_OPTIONS=abort_on_error=1 ./linked_list_test
  ```
  You can add this block to your `CMakeLists.txt` if you want:
  ```cmake
  option(ENABLE_ASAN "Enable AddressSanitizer" OFF)
  if (ENABLE_ASAN AND CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
      target_compile_options(linked_list_test PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
      target_link_options(linked_list_test PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
  endif()
  ```

- **Static analysis:** run `clang-tidy` if available:
  ```bash
  cmake -DCMAKE_EXPORT_COMPILE_COMMANDS=ON ..
  clang-tidy -p . main.cpp
  ```

- **Valgrind (Linux/macOS x86-64):**
  ```bash
  valgrind --leak-check=full --show-leak-kinds=all ./linked_list_test
  ```

## What To Implement

Inside `linked_list.tpp`, implement the following (all `O(1)` unless noted):

- `append(const T& value)` → add to tail  
- `prepend(const T& value)` → add to head  
- `add(const T& value, size_t index)` → insert at index (`O(n)`)  
- `remove(size_t index)` → remove at index (`O(n)`)  
- `contains(const T& value) const` → `O(n)` scan  
- `size() const` → return `size_`  
- `print() const` → debug helper  
- `clear()` → delete all nodes, reset state

Recommended internal helper (optional):

```cpp
typename LinkedList<T>::Node* traverse(size_t index); // returns node at index
```

## Tests

`main.cpp` already includes:
- Edge-case inserts (head, tail, middle), invalid index exceptions  
- Removals (head, tail, middle), invalid index exceptions  
- Contains checks before/after operations  
- Clearing + re-inserting into empty list

Run and visually confirm output. You can add assertions or convert to a test framework later.

## Common Pitfalls

- **Template linkage:** keep implementations in `linked_list.tpp` and `#include` it at the bottom of `linked_list.h`.  
- **Tail maintenance:** update `tail` correctly when removing the last node or the only node.  
- **`clear()` correctness:** delete every node and reset `head = tail = nullptr; size_ = 0;`.  
- **Exceptions:** prefer `std::out_of_range` for bad indices (`#include <stdexcept>`).

## License

MIT (or any license you prefer)
