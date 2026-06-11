# Level 03 — Advanced C++

For developers who want to write professional, high-performance, modern C++.

## Learning Order

| # | File | Core Concept | Key Takeaway |
|---|------|--------------|--------------|
| 1 | `01_smart_pointers.cpp` | Ownership | `unique_ptr` by default; `shared_ptr` for shared ownership |
| 2 | `02_move_semantics.cpp` | Performance | Move semantics eliminate expensive copies of temporaries |
| 3 | `03_advanced_templates.cpp` | Generic mastery | Variadic, SFINAE, `if constexpr`, TMP |
| 4 | `04_lambda_functional.cpp` | Functional style | Lambdas + STL algorithms beat hand-written loops |
| 5 | `05_concurrency.cpp` | Parallelism | `std::async` for tasks; `mutex`/`atomic` for shared state |
| 6 | `06_design_patterns.cpp` | Architecture | Patterns as vocabulary; don't over-engineer |
| 7 | `07_modern_cpp_features.cpp` | C++17/20 | `optional`, `variant`, concepts, ranges |

## Compile

```bash
# C++17 (files 1-6 and most of 7)
g++ -std=c++17 -Wall -O2 filename.cpp -o out

# C++20 (file 7 for concepts/ranges)
g++ -std=c++20 -Wall -O2 07_modern_cpp_features.cpp -o modern

# Concurrency (Linux needs -pthread)
g++ -std=c++17 -Wall -O2 -pthread 05_concurrency.cpp -o concur
```

## What You Should Be Able to Do After This Level

- Write memory-safe code with no manual `new`/`delete`
- Use move semantics to eliminate unnecessary copies
- Write generic, type-safe code with templates and concepts
- Use lambdas and STL algorithms for expressive, correct code
- Write multi-threaded programs without data races
- Apply design patterns to solve common architectural problems
- Use C++17/20 features like `optional`, `variant`, and ranges

## Recommended Next Steps

- **Read:** *Effective Modern C++* by Scott Meyers
- **Read:** *C++ Concurrency in Action* by Anthony Williams
- **Practice:** Implement a real project: a JSON parser, a mini HTTP server, a game engine component
- **Explore:** C++23 features: `std::expected`, `std::flat_map`, `std::print`
