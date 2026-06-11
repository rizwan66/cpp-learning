// =============================================================
// TOPIC: Variables & Data Types
// =============================================================
// What you will learn:
//   - Fundamental types: int, float, double, char, bool
//   - Sizes of types (sizeof)
//   - Declaring and initializing variables
//   - Constants (const, constexpr)
//   - Type casting (implicit and explicit)
//   - auto — letting the compiler deduce the type
//
// Compile:  g++ -std=c++17 02_variables_datatypes.cpp -o vars
// Run:      ./vars
// =============================================================

#include <iostream>
#include <limits>    // std::numeric_limits — shows min/max of each type
#include <string>    // std::string

int main() {

    // ----------------------------------------------------------
    // 1. INTEGER TYPES
    // ----------------------------------------------------------
    // int is the default whole-number type (usually 32 bits = 4 bytes)
    int age = 25;
    int negative = -100;

    // Modifiers: short (smaller), long, long long (larger)
    short s = 32767;          // 16-bit, max ~32K
    long l = 2147483647L;     // at least 32-bit (suffix L)
    long long ll = 9000000000LL; // 64-bit (suffix LL)

    // Unsigned: only non-negative values, doubles the positive range
    unsigned int u = 4294967295U;

    std::cout << "=== INTEGER TYPES ===\n";
    std::cout << "int:        " << age << " (size: " << sizeof(int) << " bytes)\n";
    std::cout << "short:      " << s   << " (size: " << sizeof(short) << " bytes)\n";
    std::cout << "long long:  " << ll  << " (size: " << sizeof(long long) << " bytes)\n";
    std::cout << "unsigned:   " << u   << " (size: " << sizeof(unsigned int) << " bytes)\n";

    // ----------------------------------------------------------
    // 2. FLOATING-POINT TYPES
    // ----------------------------------------------------------
    float  f  = 3.14f;     // 32-bit, ~7 decimal digits precision (suffix f)
    double d  = 3.14159265358979; // 64-bit, ~15 decimal digits precision
    long double ld = 3.141592653589793238L; // 80 or 128-bit

    std::cout << "\n=== FLOATING-POINT TYPES ===\n";
    std::cout << "float:       " << f  << " (size: " << sizeof(float) << " bytes)\n";
    std::cout << "double:      " << d  << " (size: " << sizeof(double) << " bytes)\n";

    // Precision matters! float loses accuracy:
    std::cout << "float  pi:   " << std::fixed;
    std::cout.precision(15);
    std::cout << f << " (notice the inaccuracy)\n";
    std::cout << "double pi:   " << d << "\n";

    // ----------------------------------------------------------
    // 3. CHARACTER TYPE
    // ----------------------------------------------------------
    char letter = 'A';           // Single character, stored as integer (ASCII)
    char newline_char = '\n';    // Escape sequences are single chars
    unsigned char byte = 255;    // Used for raw byte values

    std::cout << "\n=== CHAR TYPE ===\n";
    std::cout << "char 'A':     " << letter << "\n";
    std::cout << "ASCII of 'A': " << static_cast<int>(letter) << "\n";
    std::cout << "char 'A'+1:   " << static_cast<char>(letter + 1) << " (that's 'B')\n";

    // ----------------------------------------------------------
    // 4. BOOLEAN TYPE
    // ----------------------------------------------------------
    bool is_raining = false;
    bool is_sunny   = true;

    std::cout << "\n=== BOOL TYPE ===\n";
    // boolalpha makes cout print "true"/"false" instead of 1/0
    std::cout << std::boolalpha;
    std::cout << "is_raining: " << is_raining << "\n";
    std::cout << "is_sunny:   " << is_sunny   << "\n";
    std::cout << "!is_sunny:  " << !is_sunny  << "\n";

    // ----------------------------------------------------------
    // 5. std::string
    // ----------------------------------------------------------
    std::string name = "Alice";
    std::string greeting = "Hello, " + name + "!";  // String concatenation

    std::cout << "\n=== STRING ===\n";
    std::cout << greeting << "\n";
    std::cout << "Length: " << name.length() << " chars\n";
    std::cout << "First char: " << name[0] << "\n";

    // ----------------------------------------------------------
    // 6. CONSTANTS
    // ----------------------------------------------------------
    // const: value cannot change after initialization
    const double PI = 3.14159265358979;

    // constexpr: evaluated at compile time (better for performance)
    constexpr int MAX_SIZE = 100;
    constexpr double GRAVITY = 9.81;

    std::cout << "\n=== CONSTANTS ===\n";
    std::cout << "PI = " << PI << "\n";
    std::cout << "MAX_SIZE = " << MAX_SIZE << "\n";
    // PI = 3.14;  // ERROR: cannot assign to const variable

    // ----------------------------------------------------------
    // 7. AUTO — TYPE DEDUCTION
    // ----------------------------------------------------------
    auto x = 42;          // deduced as int
    auto y = 3.14;        // deduced as double
    auto z = 'Z';         // deduced as char
    auto w = true;        // deduced as bool
    auto greeting2 = std::string("Hi"); // deduced as std::string

    std::cout << "\n=== AUTO TYPE DEDUCTION ===\n";
    std::cout << "auto x = 42    -> int,    value: " << x << "\n";
    std::cout << "auto y = 3.14  -> double, value: " << y << "\n";
    std::cout << "auto z = 'Z'   -> char,   value: " << z << "\n";

    // ----------------------------------------------------------
    // 8. TYPE CASTING
    // ----------------------------------------------------------
    double price = 9.99;
    int rounded_down = static_cast<int>(price);  // explicit cast: 9 (truncates)

    int total_cents = 999;
    double dollars = static_cast<double>(total_cents) / 100; // 9.99

    std::cout << "\n=== TYPE CASTING ===\n";
    std::cout << "double 9.99 -> int: " << rounded_down << " (truncated, NOT rounded)\n";
    std::cout << "999 cents -> dollars: " << dollars << "\n";

    // IMPLICIT cast (happens automatically, can be surprising)
    int a = 5;
    int b = 2;
    double result_wrong  = a / b;          // integer division! result = 2.0
    double result_correct = (double)a / b; // 2.5

    std::cout << "5/2 (int division):    " << result_wrong   << " (WRONG — use cast!)\n";
    std::cout << "5/2 (double division): " << result_correct << "\n";

    // ----------------------------------------------------------
    // 9. OVERFLOW — WHAT HAPPENS WHEN YOU EXCEED THE RANGE
    // ----------------------------------------------------------
    std::cout << "\n=== OVERFLOW WARNING ===\n";
    std::cout << "int max: " << std::numeric_limits<int>::max() << "\n";
    int overflow = std::numeric_limits<int>::max() + 1; // undefined behavior!
    std::cout << "int max + 1 = " << overflow << " (undefined behavior — wraps around)\n";

    return 0;
}

// =============================================================
// SUMMARY — TYPE CHEAT SHEET
// =============================================================
// Type         | Size    | Range / Notes
// -------------|---------|----------------------------------
// bool         | 1 byte  | true / false
// char         | 1 byte  | -128 to 127 (ASCII characters)
// short        | 2 bytes | -32,768 to 32,767
// int          | 4 bytes | -2.1B to 2.1B
// long long    | 8 bytes | -9.2e18 to 9.2e18
// float        | 4 bytes | ~7 significant digits
// double       | 8 bytes | ~15 significant digits
// std::string  | varies  | sequence of characters
// =============================================================
