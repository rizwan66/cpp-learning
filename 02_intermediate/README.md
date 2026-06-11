# Level 02 — Intermediate C++

Assumes you're comfortable with Level 01 basics.

## Learning Order

| # | File | Core Concept | Key Takeaway |
|---|------|--------------|--------------|
| 1 | `01_classes_objects.cpp` | Encapsulation | Keep data `private`; expose a minimal interface |
| 2 | `02_constructors_destructors.cpp` | Object lifecycle | RAII: tie resource lifetime to object lifetime |
| 3 | `03_inheritance.cpp` | Code reuse | IS-A relationships; always use `virtual` destructors |
| 4 | `04_polymorphism.cpp` | Runtime dispatch | Virtual functions let one pointer call many implementations |
| 5 | `05_templates_intro.cpp` | Generic code | One implementation, any type; specialization for exceptions |
| 6 | `06_stl_containers.cpp` | Standard containers | `vector` by default; switch when you have a specific need |
| 7 | `07_file_io.cpp` | Persistence | `ifstream`/`ofstream`; `stringstream` for in-memory parsing |
| 8 | `08_exception_handling.cpp` | Error handling | Throw by value, catch by `const&`; RAII handles cleanup |

## Compile All

```bash
for f in *.cpp; do
    g++ -std=c++17 -Wall "$f" -o "${f%.cpp}" && echo "OK: $f"
done
```

## What You Should Be Able to Do After This Level

- Design a class hierarchy with proper encapsulation
- Write a generic container using templates
- Use STL containers and algorithms confidently
- Read and write files
- Handle errors with exceptions without leaking resources
