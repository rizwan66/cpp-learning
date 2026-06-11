// =============================================================
// TOPIC: Pointers & References
// =============================================================
// What you will learn:
//   - Memory addresses and the address-of operator &
//   - Pointers: declaration, dereferencing, pointer arithmetic
//   - nullptr — the safe null pointer
//   - References — aliases for existing variables
//   - Pointers vs references: when to use each
//   - Pointers to arrays
//   - Dynamic memory: new and delete (and why smart pointers replace this)
//   - Common pointer mistakes
//
// Compile:  g++ -std=c++17 07_pointers_references.cpp -o ptrs
// Run:      ./ptrs
// =============================================================

#include <iostream>
#include <string>

int main() {

    // ----------------------------------------------------------
    // 1. MEMORY ADDRESSES
    // ----------------------------------------------------------
    std::cout << "=== MEMORY ADDRESSES ===\n";

    int x = 42;
    // & before a variable = "address of" operator — returns the memory address
    std::cout << "Value of x:   " << x  << "\n";
    std::cout << "Address of x: " << &x << "\n"; // e.g., 0x7fff5fbff5ac

    double d = 3.14;
    std::cout << "Address of d: " << &d << "\n";

    // Each variable lives at a unique address in RAM
    // Address changes every run (stack layout varies)

    // ----------------------------------------------------------
    // 2. POINTERS
    // ----------------------------------------------------------
    // A pointer is a variable that STORES an address.
    // int* ptr  means "ptr holds the address of an int"

    std::cout << "\n=== POINTERS ===\n";

    int value = 100;
    int* ptr = &value;  // ptr now holds the address of 'value'

    std::cout << "value:     " << value   << "\n"; // 100
    std::cout << "ptr:       " << ptr     << "\n"; // address, e.g. 0x...
    std::cout << "*ptr:      " << *ptr    << "\n"; // 100  (dereference: go to that address)

    // Modifying through a pointer
    *ptr = 200; // changes 'value' to 200
    std::cout << "After *ptr = 200, value = " << value << "\n"; // 200

    // Pointer size (always the same regardless of what it points to)
    std::cout << "Size of int*:    " << sizeof(int*)    << " bytes\n";
    std::cout << "Size of double*: " << sizeof(double*) << " bytes\n";
    // Both are 8 bytes on 64-bit systems

    // ----------------------------------------------------------
    // 3. nullptr — THE SAFE NULL POINTER
    // ----------------------------------------------------------
    std::cout << "\n=== nullptr ===\n";

    int* null_ptr = nullptr; // points to "nothing"
    // Never dereference a null pointer — it crashes with segfault
    // Always check before dereferencing if the pointer could be null

    if (null_ptr == nullptr) {
        std::cout << "null_ptr is null — safe, not dereferenced\n";
    }

    // WRONG (undefined behavior / crash):
    // *null_ptr = 5;  // DO NOT DO THIS

    // ----------------------------------------------------------
    // 4. POINTER ARITHMETIC
    // ----------------------------------------------------------
    std::cout << "\n=== POINTER ARITHMETIC ===\n";

    int arr[] = {10, 20, 30, 40, 50};
    int* p = arr; // pointer to first element (same as &arr[0])

    std::cout << "p[0] = " << *p     << "\n"; // 10
    std::cout << "p[1] = " << *(p+1) << "\n"; // 20  (advance by sizeof(int))
    std::cout << "p[2] = " << *(p+2) << "\n"; // 30

    // Increment the pointer itself
    p++;
    std::cout << "After p++, *p = " << *p << "\n"; // 20

    // Pointer subtraction gives the number of elements between them
    int* first = arr;
    int* last  = arr + 4;
    std::cout << "Distance: " << (last - first) << " elements\n"; // 4

    // Iterating an array with a pointer
    std::cout << "Array via pointer: ";
    for (int* q = arr; q < arr + 5; q++) {
        std::cout << *q << " ";
    }
    std::cout << "\n";

    // ----------------------------------------------------------
    // 5. CONST AND POINTERS
    // ----------------------------------------------------------
    std::cout << "\n=== CONST POINTERS ===\n";

    int a = 10, b = 20;

    // const int* : pointer to CONST int — cannot change the value through ptr
    const int* ptr_to_const = &a;
    // *ptr_to_const = 99;  // ERROR: value is const
    ptr_to_const = &b;      // OK: can change what the pointer points to

    // int* const : CONST pointer — pointer itself cannot change
    int* const const_ptr = &a;
    *const_ptr = 99;         // OK: can change the value
    // const_ptr = &b;       // ERROR: pointer is const

    // const int* const : both are const
    const int* const both_const = &a;
    // *both_const = 5;      // ERROR
    // both_const = &b;      // ERROR

    std::cout << "a after *const_ptr = 99: " << a << "\n"; // 99

    // ----------------------------------------------------------
    // 6. REFERENCES — ALIASES
    // ----------------------------------------------------------
    // A reference is another name for an existing variable.
    // It MUST be initialized when declared and cannot be re-bound.

    std::cout << "\n=== REFERENCES ===\n";

    int original = 50;
    int& ref = original; // ref IS original — they share the same memory

    std::cout << "original: " << original << "\n"; // 50
    std::cout << "ref:      " << ref      << "\n"; // 50

    ref = 999; // modifying ref modifies original
    std::cout << "After ref = 999, original = " << original << "\n"; // 999

    // References in functions (covered in functions topic, recap here)
    // Prefer const& to avoid copies:
    auto print_str = [](const std::string& s) {
        std::cout << "String: " << s << " (length " << s.length() << ")\n";
    };
    print_str("Hello, Reference!");

    // ----------------------------------------------------------
    // 7. POINTER vs REFERENCE — SIDE BY SIDE
    // ----------------------------------------------------------
    std::cout << "\n=== POINTER vs REFERENCE ===\n";

    int val = 77;

    // Pointer version
    int* pval = &val;
    *pval = 88;
    std::cout << "After pointer write: val = " << val << "\n"; // 88

    // Reference version
    int& rval = val;
    rval = 99;
    std::cout << "After reference write: val = " << val << "\n"; // 99

    // Key differences:
    // - References cannot be null; pointers can
    // - References cannot be re-seated; pointers can point elsewhere
    // - References have cleaner syntax (no * or ->)
    // - Pointers are necessary for dynamic memory, arrays, optional values

    // ----------------------------------------------------------
    // 8. DYNAMIC MEMORY — new / delete
    // ----------------------------------------------------------
    // Heap-allocated memory: persists beyond function scope until manually freed.
    // In modern C++, use smart pointers (covered in Advanced) instead.

    std::cout << "\n=== DYNAMIC MEMORY ===\n";

    // Allocate a single int on the heap
    int* heap_int = new int(42);
    std::cout << "Heap int: " << *heap_int << "\n";
    delete heap_int;   // MUST free! Otherwise: memory leak
    heap_int = nullptr; // Best practice: null the pointer after delete

    // Allocate an array on the heap
    int size = 5;
    int* heap_arr = new int[size];
    for (int i = 0; i < size; i++) heap_arr[i] = i * 10;

    std::cout << "Heap array: ";
    for (int i = 0; i < size; i++) std::cout << heap_arr[i] << " ";
    std::cout << "\n";

    delete[] heap_arr; // MUST use delete[] for arrays (not delete)
    heap_arr = nullptr;

    // Why smart pointers are better: they free memory automatically.
    // See 03_advanced/01_smart_pointers.cpp

    // ----------------------------------------------------------
    // 9. COMMON MISTAKES
    // ----------------------------------------------------------
    std::cout << "\n=== COMMON MISTAKES ===\n";

    // 1. Dangling pointer: using a pointer after the memory was freed
    int* dangling = new int(10);
    delete dangling;
    // dangling = nullptr; // always do this!
    // std::cout << *dangling; // UNDEFINED BEHAVIOR — never do this

    // 2. Double delete: freeing the same memory twice
    // delete dangling; // CRASH — memory was already freed

    // 3. Memory leak: allocating without deleting
    // int* leak = new int(5); // never freed — memory leak

    // 4. Wrong delete for arrays
    // int* arr2 = new int[10];
    // delete arr2;   // WRONG — use delete[]
    // delete[] arr2; // CORRECT

    std::cout << "See comments in source for common mistakes to avoid.\n";

    return 0;
}

// =============================================================
// MENTAL MODEL: POINTERS
// =============================================================
// RAM is a giant array of bytes, each with an address.
//
//   Address:  100  101  102  103  104  105  106  107
//   Value:    [42] [0 ] [0 ] [0 ] [  ] [  ] [  ] [  ]
//              ^
//              int x = 42 lives at address 100
//
//   int* ptr = &x;
//   ptr holds the VALUE 100 (the address)
//   *ptr reads/writes the memory AT address 100
//
// =============================================================
// POINTER vs REFERENCE CHEAT SHEET
// =============================================================
// Feature          | Pointer         | Reference
// -----------------|-----------------|-------------------
// Can be null?     | Yes (nullptr)   | No
// Can be re-bound? | Yes             | No
// Needs init?      | No              | Yes
// Syntax to access | *ptr, ptr->     | name directly
// Used for         | optional, heap, | alias, parameters
//                  | arrays, re-seat |
// =============================================================
