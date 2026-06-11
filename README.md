# C++ Learning Project

A structured, self-contained curriculum to take you from zero C++ knowledge to advanced proficiency.

## How to Use This Project

Work through each level in order. Every file is standalone — compile and run it, read the code, then move on.

```bash
# Compile any file
g++ -std=c++17 -Wall filename.cpp -o output
./output
```

---

## Level 01 — Basic

| File | Topic |
|------|-------|
| 01_hello_world.cpp | Your first program, how compilation works |
| 02_variables_datatypes.cpp | Types, sizes, literals, type casting |
| 03_operators.cpp | Arithmetic, relational, logical, bitwise |
| 04_control_flow.cpp | if/else, switch, loops (for/while/do-while) |
| 05_functions.cpp | Declaration, definition, overloading, recursion |
| 06_arrays_strings.cpp | C-arrays, std::string, std::array |
| 07_pointers_references.cpp | Memory addresses, pointers, references |

**Goal:** Write programs that use variables, make decisions, repeat actions, and organize code into functions.

---

## Level 02 — Intermediate

| File | Topic |
|------|-------|
| 01_classes_objects.cpp | Encapsulation, access modifiers, member functions |
| 02_constructors_destructors.cpp | Object lifecycle, copy/move, RAII |
| 03_inheritance.cpp | Base/derived classes, access specifiers |
| 04_polymorphism.cpp | Virtual functions, abstract classes, vtable |
| 05_templates_intro.cpp | Function templates, class templates, type safety |
| 06_stl_containers.cpp | vector, map, set, list, deque — when to use each |
| 07_file_io.cpp | Reading/writing files, streams, serialization |
| 08_exception_handling.cpp | try/catch/throw, custom exceptions, RAII cleanup |

**Goal:** Design programs using objects, reuse code with templates, and handle errors robustly.

---

## Level 03 — Advanced

| File | Topic |
|------|-------|
| 01_smart_pointers.cpp | unique_ptr, shared_ptr, weak_ptr — no raw ownership |
| 02_move_semantics.cpp | rvalue refs, std::move, perfect forwarding |
| 03_advanced_templates.cpp | Variadic templates, SFINAE, template specialization |
| 04_lambda_functional.cpp | Lambdas, captures, std::function, higher-order functions |
| 05_concurrency.cpp | std::thread, mutex, condition_variable, futures |
| 06_design_patterns.cpp | Singleton, Factory, Observer, Strategy in C++ |
| 07_modern_cpp_features.cpp | C++17/20: structured bindings, ranges, concepts, std::optional |

**Goal:** Write high-performance, safe, modern C++ that leverages the full language.

---

## Prerequisites

- A C++ compiler: `g++` (GCC) or `clang++`
- C++17 standard or later: pass `-std=c++17`
- For Level 03 concurrency: link with `-pthread` on Linux

## Recommended Compiler Flags

```bash
g++ -std=c++17 -Wall -Wextra -pedantic file.cpp -o out
```
