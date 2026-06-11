// =============================================================
// TOPIC: Advanced Templates
// =============================================================
// What you will learn:
//   - Variadic templates (parameter packs)
//   - Template template parameters
//   - SFINAE — Substitution Failure Is Not An Error
//   - std::enable_if — conditional template instantiation
//   - Type traits (std::is_integral, std::is_same, etc.)
//   - constexpr if (C++17) — compile-time branching
//   - Fold expressions (C++17)
//   - Template metaprogramming basics
//
// Compile:  g++ -std=c++17 03_advanced_templates.cpp -o adv_tpl
// Run:      ./adv_tpl
// =============================================================

#include <iostream>
#include <string>
#include <vector>
#include <type_traits>  // type traits
#include <utility>      // std::forward, std::integer_sequence

// =============================================================
// 1. VARIADIC TEMPLATES — accept any number of arguments
// =============================================================

// Base case: no arguments
void print_all() {
    std::cout << "\n";
}

// Recursive variadic template
template<typename First, typename... Rest>
void print_all(First first, Rest... rest) {
    std::cout << first;
    if constexpr (sizeof...(rest) > 0) std::cout << ", "; // C++17
    print_all(rest...); // peel off one arg at a time
}

// Count arguments at compile time
template<typename... Args>
constexpr size_t count_args(Args...) {
    return sizeof...(Args);
}

// Sum of any number of values (all same type)
template<typename T>
T sum(T val) { return val; }

template<typename T, typename... Rest>
T sum(T first, Rest... rest) {
    return first + sum(rest...);
}

void demo_variadic() {
    std::cout << "=== VARIADIC TEMPLATES ===\n";
    print_all(1, "hello", 3.14, true, 'X');

    std::cout << "count_args(a, b, c) = " << count_args(1, 2, 3) << "\n";
    std::cout << "sum(1,2,3,4,5) = " << sum(1, 2, 3, 4, 5) << "\n";
    std::cout << "sum(1.1, 2.2, 3.3) = " << sum(1.1, 2.2, 3.3) << "\n";
}

// =============================================================
// 2. FOLD EXPRESSIONS (C++17) — cleaner than recursive variadic
// =============================================================

// Unary fold: (... op pack) or (pack op ...)
template<typename... Args>
auto fold_sum(Args... args) {
    return (... + args);  // left fold: ((a + b) + c) + d
}

template<typename... Args>
auto fold_product(Args... args) {
    return (... * args);
}

template<typename... Args>
bool all_positive(Args... args) {
    return (... && (args > 0)); // all must be > 0
}

template<typename... Args>
bool any_zero(Args... args) {
    return (... || (args == 0)); // at least one must be 0
}

// Print with separator using fold
template<typename... Args>
void print_fold(Args&&... args) {
    ((std::cout << args << " "), ...); // comma fold
    std::cout << "\n";
}

void demo_fold() {
    std::cout << "\n=== FOLD EXPRESSIONS ===\n";
    std::cout << "fold_sum(1..5):    " << fold_sum(1, 2, 3, 4, 5) << "\n";
    std::cout << "fold_product(1..5): " << fold_product(1, 2, 3, 4, 5) << "\n";
    std::cout << std::boolalpha;
    std::cout << "all_positive(1,2,3): " << all_positive(1, 2, 3) << "\n";
    std::cout << "all_positive(1,-1,3):" << all_positive(1, -1, 3) << "\n";
    std::cout << "any_zero(1,0,3):     " << any_zero(1, 0, 3) << "\n";
    print_fold(42, "hello", 3.14, 'X');
}

// =============================================================
// 3. TYPE TRAITS — compile-time type inspection
// =============================================================

void demo_type_traits() {
    std::cout << "\n=== TYPE TRAITS ===\n";
    std::cout << std::boolalpha;

    // Checking type properties
    std::cout << "is_integral<int>:          " << std::is_integral<int>::value         << "\n";
    std::cout << "is_integral<double>:       " << std::is_integral<double>::value      << "\n";
    std::cout << "is_floating_point<float>:  " << std::is_floating_point<float>::value << "\n";
    std::cout << "is_pointer<int*>:          " << std::is_pointer<int*>::value         << "\n";
    std::cout << "is_const<const int>:       " << std::is_const<const int>::value      << "\n";
    std::cout << "is_same<int,int>:          " << std::is_same<int, int>::value        << "\n";
    std::cout << "is_same<int,long>:         " << std::is_same<int, long>::value       << "\n";
    std::cout << "is_base_of<A,B>:  (if B derives A)\n";

    // Type transformations
    std::cout << "remove_const<const int> -> int? "
              << std::is_same<std::remove_const_t<const int>, int>::value << "\n";
    std::cout << "add_pointer<int> -> int*? "
              << std::is_same<std::add_pointer_t<int>, int*>::value << "\n";

    // C++17 _v helpers (short for ::value)
    std::cout << "is_integral_v<int>: " << std::is_integral_v<int> << "\n";
    std::cout << "is_integral_v<float>: " << std::is_integral_v<float> << "\n";
}

// =============================================================
// 4. SFINAE — Substitution Failure Is Not An Error
// =============================================================
// When a template substitution fails, the compiler doesn't error —
// it just removes that overload from consideration.
// This lets us enable/disable template overloads based on type properties.

// Enable only for integral types (old-school C++11 style)
template<typename T>
typename std::enable_if<std::is_integral<T>::value, std::string>::type
describe_type(T) {
    return "integer type";
}

// Enable only for floating-point types
template<typename T>
typename std::enable_if<std::is_floating_point<T>::value, std::string>::type
describe_type(T) {
    return "floating-point type";
}

// C++17 style with if constexpr — much simpler!
template<typename T>
std::string describe_type_modern(T) {
    if constexpr (std::is_integral_v<T>)       return "integer";
    else if constexpr (std::is_floating_point_v<T>) return "floating-point";
    else if constexpr (std::is_pointer_v<T>)   return "pointer";
    else                                        return "other type";
}

void demo_sfinae() {
    std::cout << "\n=== SFINAE & ENABLE_IF ===\n";
    std::cout << "describe_type(42):    " << describe_type(42)     << "\n";
    std::cout << "describe_type(3.14):  " << describe_type(3.14)   << "\n";

    std::cout << "\n=== CONSTEXPR IF (C++17) ===\n";
    std::cout << "modern(42):     " << describe_type_modern(42)    << "\n";
    std::cout << "modern(3.14):   " << describe_type_modern(3.14)  << "\n";
    std::cout << "modern((int*)0):" << describe_type_modern((int*)nullptr) << "\n";
    std::cout << "modern(\"hi\"):   " << describe_type_modern("hi") << "\n";
}

// =============================================================
// 5. if constexpr — compile-time branching
// =============================================================
// Branches not taken are NOT compiled. This allows using operations
// that wouldn't compile for some types.

template<typename T>
void smart_print(const T& val) {
    if constexpr (std::is_integral_v<T>) {
        std::cout << "Int: " << val << " (hex: " << std::hex << val << std::dec << ")\n";
    } else if constexpr (std::is_floating_point_v<T>) {
        std::cout << "Float: " << val << " (approx: " << static_cast<long long>(val) << ")\n";
    } else if constexpr (std::is_same_v<T, std::string>) {
        std::cout << "String: \"" << val << "\" (len=" << val.length() << ")\n";
    } else {
        std::cout << "Unknown: " << val << "\n";
    }
}

void demo_constexpr_if() {
    std::cout << "\n=== IF CONSTEXPR ===\n";
    smart_print(255);
    smart_print(3.14159);
    smart_print(std::string("hello"));
}

// =============================================================
// 6. TEMPLATE METAPROGRAMMING — computed at compile time
// =============================================================

// Compile-time factorial
template<int N>
struct Factorial {
    static constexpr long long value = N * Factorial<N-1>::value;
};
template<>
struct Factorial<0> {
    static constexpr long long value = 1;
};

// Compile-time Fibonacci
template<int N>
struct Fibonacci {
    static constexpr long long value = Fibonacci<N-1>::value + Fibonacci<N-2>::value;
};
template<> struct Fibonacci<0> { static constexpr long long value = 0; };
template<> struct Fibonacci<1> { static constexpr long long value = 1; };

// Compile-time power
template<int Base, int Exp>
struct Power {
    static constexpr long long value = Base * Power<Base, Exp-1>::value;
};
template<int Base>
struct Power<Base, 0> {
    static constexpr long long value = 1;
};

// Type list — a compile-time list of types
template<typename... Types>
struct TypeList {
    static constexpr size_t size = sizeof...(Types);
};

using IntTypes = TypeList<char, short, int, long, long long>;

void demo_tmp() {
    std::cout << "\n=== TEMPLATE METAPROGRAMMING ===\n";

    // All computed at COMPILE TIME — zero runtime cost
    std::cout << "Factorial<10> = " << Factorial<10>::value << "\n";
    std::cout << "Factorial<15> = " << Factorial<15>::value << "\n";
    std::cout << "Fibonacci<10> = " << Fibonacci<10>::value << "\n";
    std::cout << "Fibonacci<20> = " << Fibonacci<20>::value << "\n";
    std::cout << "Power<2,20>   = " << Power<2,20>::value   << "\n";
    std::cout << "Power<3,10>   = " << Power<3,10>::value   << "\n";

    static_assert(Factorial<5>::value == 120, "5! must be 120");
    static_assert(Fibonacci<7>::value == 13,  "fib(7) must be 13");
    std::cout << "static_assert passed — computed at compile time\n";

    std::cout << "IntTypes has " << IntTypes::size << " types\n";
}

// =============================================================
// 7. TEMPLATE TEMPLATE PARAMETERS
// =============================================================
// A template whose parameter is itself a template

template<typename T, template<typename...> class Container>
class Wrapper {
    Container<T> data;
public:
    void add(const T& val) { data.push_back(val); }
    size_t size() const    { return data.size(); }
    void print() const {
        std::cout << "Wrapper[" << size() << "]: ";
        for (const auto& e : data) std::cout << e << " ";
        std::cout << "\n";
    }
};

void demo_template_template() {
    std::cout << "\n=== TEMPLATE TEMPLATE PARAMETER ===\n";

    Wrapper<int, std::vector> w1;
    w1.add(1); w1.add(2); w1.add(3);
    w1.print();

    Wrapper<std::string, std::vector> w2;
    w2.add("a"); w2.add("b"); w2.add("c");
    w2.print();
}

// =============================================================
// MAIN
// =============================================================
int main() {
    demo_variadic();
    demo_fold();
    demo_type_traits();
    demo_sfinae();
    demo_constexpr_if();
    demo_tmp();
    demo_template_template();

    return 0;
}

// =============================================================
// WHEN TO USE WHAT
// =============================================================
// Variadic templates + fold:  when you need a function/class that
//   accepts any number of arguments (printf-style, emplace, etc.)
//
// Type traits + if constexpr:  when template behavior must differ
//   by type (e.g., serialize ints differently from strings)
//
// SFINAE / enable_if:  for finer overload control (prefer if constexpr
//   in new code — it's cleaner and C++17)
//
// TMP (struct with ::value):  computed constants (prefer constexpr
//   functions in C++14+ — simpler and more readable)
//
// Concepts (C++20):  the modern replacement for SFINAE.
//   See 07_modern_cpp_features.cpp
// =============================================================
