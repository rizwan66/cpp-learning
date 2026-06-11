// =============================================================
// TOPIC: Functions
// =============================================================
// What you will learn:
//   - Declaring and defining functions
//   - Parameters: pass by value, by reference, by const reference
//   - Return values (including multiple via struct/pair)
//   - Default parameters
//   - Function overloading
//   - Recursion
//   - Inline functions
//   - Function prototypes (forward declarations)
//
// Compile:  g++ -std=c++17 05_functions.cpp -o funcs
// Run:      ./funcs
// =============================================================

#include <iostream>
#include <string>
#include <cmath>    // sqrt, pow
#include <utility>  // std::pair

// =============================================================
// FORWARD DECLARATIONS (prototypes)
// Allows calling a function before its definition appears.
// The compiler needs to know the signature, not the body.
// =============================================================
int add(int a, int b);
void greet(const std::string& name);
double circle_area(double radius);

// =============================================================
// BASIC FUNCTIONS
// =============================================================

// Function with no parameters, no return value (void)
void say_hello() {
    std::cout << "Hello from say_hello()!\n";
}

// Function returning a value
int add(int a, int b) {
    return a + b;
}

// Function with a const-reference parameter (efficient for large types)
void greet(const std::string& name) {
    // const& means: don't copy the string (pass address),
    // and guarantee we won't modify it
    std::cout << "Hello, " << name << "!\n";
}

// Returns a computed value
double circle_area(double radius) {
    const double PI = 3.14159265358979;
    return PI * radius * radius;
}

// =============================================================
// PASS BY VALUE vs PASS BY REFERENCE
// =============================================================

// Pass by VALUE: the function gets its own copy — changes don't affect the caller
void try_increment_value(int n) {
    n += 10; // modifies the local copy only
    std::cout << "  Inside (by value): n = " << n << "\n";
}

// Pass by REFERENCE (&): the function operates on the original variable
void increment_reference(int& n) {
    n += 10; // modifies the caller's variable directly
    std::cout << "  Inside (by ref): n = " << n << "\n";
}

// Swap using references (classic example)
void swap(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

// =============================================================
// DEFAULT PARAMETERS
// =============================================================
// Default values are specified in the declaration/definition.
// All defaults must be at the END of the parameter list.
void print_line(char ch = '-', int count = 20) {
    for (int i = 0; i < count; i++) std::cout << ch;
    std::cout << "\n";
}

// =============================================================
// FUNCTION OVERLOADING
// =============================================================
// Same function name, different parameter types or counts.
// The compiler picks the right version based on the arguments.

double area(double side) {
    // Square
    return side * side;
}

double area(double width, double height) {
    // Rectangle
    return width * height;
}

double area(double a, double b, double c) {
    // Triangle using Heron's formula
    double s = (a + b + c) / 2.0;
    return std::sqrt(s * (s-a) * (s-b) * (s-c));
}

// Overloading also works for different types
void print_value(int v)         { std::cout << "int: "    << v << "\n"; }
void print_value(double v)      { std::cout << "double: " << v << "\n"; }
void print_value(std::string v) { std::cout << "string: " << v << "\n"; }

// =============================================================
// RETURNING MULTIPLE VALUES
// =============================================================

// Option 1: return a struct
struct MinMax {
    int min;
    int max;
};

MinMax find_min_max(int a, int b, int c) {
    MinMax result;
    result.min = std::min({a, b, c});
    result.max = std::max({a, b, c});
    return result;
}

// Option 2: return std::pair (for exactly 2 values)
std::pair<double, double> solve_quadratic(double a, double b, double c) {
    double discriminant = b*b - 4*a*c;
    double x1 = (-b + std::sqrt(discriminant)) / (2*a);
    double x2 = (-b - std::sqrt(discriminant)) / (2*a);
    return {x1, x2}; // brace initialization
}

// Option 3: output parameters (via reference)
void circle_properties(double r, double& area_out, double& perimeter_out) {
    const double PI = 3.14159265358979;
    area_out      = PI * r * r;
    perimeter_out = 2.0 * PI * r;
}

// =============================================================
// RECURSION — a function that calls itself
// =============================================================
// Every recursive function needs:
// 1. Base case: the condition that stops the recursion
// 2. Recursive case: the function calling itself with a simpler input

// Factorial: n! = n * (n-1) * ... * 1,  and 0! = 1
long long factorial(int n) {
    if (n <= 1) return 1;      // base case
    return n * factorial(n-1); // recursive case
}

// Fibonacci: fib(n) = fib(n-1) + fib(n-2), fib(0)=0, fib(1)=1
int fibonacci(int n) {
    if (n <= 0) return 0;        // base case 1
    if (n == 1) return 1;        // base case 2
    return fibonacci(n-1) + fibonacci(n-2); // recursive case
}

// Power: x^n using recursion
double power(double base, int exp) {
    if (exp == 0) return 1.0;                    // base case
    if (exp < 0)  return 1.0 / power(base, -exp); // handle negative exponent
    if (exp % 2 == 0) {
        double half = power(base, exp / 2);
        return half * half;  // efficient: x^n = (x^(n/2))^2
    }
    return base * power(base, exp - 1);
}

// =============================================================
// INLINE FUNCTIONS — hint to compiler to paste the body at call site
// =============================================================
// Good for tiny functions where function call overhead matters.
inline int square(int x) {
    return x * x;
}

inline bool is_even(int x) {
    return (x % 2 == 0);
}

// =============================================================
// MAIN
// =============================================================
int main() {

    // Basic calls
    std::cout << "=== BASIC FUNCTIONS ===\n";
    say_hello();
    std::cout << "3 + 4 = " << add(3, 4) << "\n";
    greet("Alice");
    std::cout << "Circle area (r=5): " << circle_area(5.0) << "\n";

    // Pass by value vs reference
    std::cout << "\n=== PASS BY VALUE vs REFERENCE ===\n";
    int val = 10;
    std::cout << "Before value call: val = " << val << "\n";
    try_increment_value(val);
    std::cout << "After value call:  val = " << val << " (unchanged!)\n";

    std::cout << "Before ref call: val = " << val << "\n";
    increment_reference(val);
    std::cout << "After ref call:  val = " << val << " (changed!)\n";

    int a = 3, b = 7;
    std::cout << "Before swap: a=" << a << ", b=" << b << "\n";
    swap(a, b);
    std::cout << "After swap:  a=" << a << ", b=" << b << "\n";

    // Default parameters
    std::cout << "\n=== DEFAULT PARAMETERS ===\n";
    print_line();           // uses both defaults: '-', 20
    print_line('=');        // char='=', count=20 (default)
    print_line('*', 10);    // explicit both

    // Overloading
    std::cout << "\n=== FUNCTION OVERLOADING ===\n";
    std::cout << "Square area(5.0):       " << area(5.0) << "\n";
    std::cout << "Rectangle area(4,6):    " << area(4.0, 6.0) << "\n";
    std::cout << "Triangle area(3,4,5):   " << area(3.0, 4.0, 5.0) << "\n";
    print_value(42);
    print_value(3.14);
    print_value(std::string("hello"));

    // Multiple return values
    std::cout << "\n=== MULTIPLE RETURN VALUES ===\n";
    MinMax mm = find_min_max(8, 3, 12);
    std::cout << "Min: " << mm.min << ", Max: " << mm.max << "\n";

    auto [x1, x2] = solve_quadratic(1, -5, 6); // structured binding (C++17)
    std::cout << "Quadratic x^2 - 5x + 6 = 0: x1=" << x1 << ", x2=" << x2 << "\n";

    double circ_area, circ_perimeter;
    circle_properties(4.0, circ_area, circ_perimeter);
    std::cout << "Circle r=4: area=" << circ_area << ", perimeter=" << circ_perimeter << "\n";

    // Recursion
    std::cout << "\n=== RECURSION ===\n";
    for (int i = 0; i <= 6; i++) {
        std::cout << i << "! = " << factorial(i) << "\n";
    }
    std::cout << "Fibonacci sequence: ";
    for (int i = 0; i < 10; i++) {
        std::cout << fibonacci(i) << " ";
    }
    std::cout << "\n";
    std::cout << "2^10 = " << power(2, 10) << "\n";

    // Inline
    std::cout << "\n=== INLINE FUNCTIONS ===\n";
    std::cout << "square(7) = " << square(7) << "\n";
    std::cout << "is_even(4) = " << std::boolalpha << is_even(4) << "\n";
    std::cout << "is_even(7) = " << is_even(7) << "\n";

    return 0;
}

// =============================================================
// SUMMARY — KEY RULES
// =============================================================
// Pass small/primitive types (int, double) by VALUE.
// Pass large objects (string, vector) by CONST REFERENCE.
// Pass when the function must modify the caller's variable: by REFERENCE.
// Overloading: same name, different signatures (types or count).
// Recursion: always define a base case or it runs forever (stack overflow).
// Default params: must be at the right end of the parameter list.
// =============================================================
