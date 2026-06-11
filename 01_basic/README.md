# Level 01 — Basic C++

Master these before moving on. Each file is self-contained — read and run it.

## Learning Order

| # | File | Core Concept | Key Takeaway |
|---|------|--------------|--------------|
| 1 | `01_hello_world.cpp` | Program structure | `main()` is the entry point |
| 2 | `02_variables_datatypes.cpp` | Types & memory | Choose the right type for your data |
| 3 | `03_operators.cpp` | Expressions | Know precedence; use parentheses when unsure |
| 4 | `04_control_flow.cpp` | Decisions & loops | `for` when you know the count; `while` when you don't |
| 5 | `05_functions.cpp` | Code organization | Small, focused functions; prefer `const&` for large params |
| 6 | `06_arrays_strings.cpp` | Collections & text | Prefer `std::vector` and `std::string` over C-style |
| 7 | `07_pointers_references.cpp` | Memory | Understand addresses; prefer references over pointers |

## Compile All

```bash
for f in *.cpp; do
    g++ -std=c++17 -Wall "$f" -o "${f%.cpp}" && echo "OK: $f"
done
```

## What You Should Be Able to Do After This Level

- Write a program that reads input, processes it, and prints output
- Organize code into functions
- Use arrays and strings
- Understand what a pointer is and why it matters
