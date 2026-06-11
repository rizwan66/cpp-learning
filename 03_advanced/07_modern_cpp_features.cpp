// =============================================================
// TOPIC: Modern C++ Features — C++17 & C++20
// =============================================================
// What you will learn (C++17):
//   - Structured bindings
//   - std::optional — a value that may or may not be present
//   - std::variant — a type-safe union
//   - std::any — type-erased value
//   - std::string_view — non-owning string reference
//   - if/switch with initializer
//   - Inline variables
//   - Parallel algorithms (std::execution)
//
// What you will learn (C++20):
//   - Concepts — express template requirements clearly
//   - Ranges — composable lazy transformations
//   - std::span — non-owning view over contiguous data
//   - std::format (if available) / three-way comparison (<=>)
//   - Coroutines (brief overview)
//
// Compile:  g++ -std=c++20 07_modern_cpp_features.cpp -o modern
//           (use -std=c++17 if C++20 isn't available)
// Run:      ./modern
// =============================================================

#include <iostream>
#include <string>
#include <string_view>
#include <optional>
#include <variant>
#include <any>
#include <vector>
#include <map>
#include <tuple>
#include <algorithm>
#include <numeric>
#include <type_traits>

// =============================================================
// C++17 FEATURES
// =============================================================

// ----- 1. STRUCTURED BINDINGS -----
// Decompose tuple-like objects into named variables.

void demo_structured_bindings() {
    std::cout << "=== STRUCTURED BINDINGS (C++17) ===\n";

    // Decompose a pair
    std::pair<int, std::string> person = {25, "Alice"};
    auto [age, name] = person;
    std::cout << name << " is " << age << " years old\n";

    // Decompose a tuple
    auto [x, y, z] = std::make_tuple(1.0, 2.0, 3.0);
    std::cout << "Point: (" << x << ", " << y << ", " << z << ")\n";

    // Decompose a struct (aggregate)
    struct Point { int row; int col; };
    Point p = {3, 7};
    auto [r, c] = p;
    std::cout << "Grid: row=" << r << ", col=" << c << "\n";

    // Most useful: iterating a map
    std::map<std::string, int> scores = {{"Alice", 95}, {"Bob", 82}, {"Carol", 91}};
    for (const auto& [student, score] : scores) {
        std::cout << student << ": " << score << "\n";
    }

    // Decompose the result of insert (returns pair<iterator, bool>)
    auto [it, inserted] = scores.insert({"Dave", 88});
    std::cout << std::boolalpha << "Inserted Dave: " << inserted << "\n";
}

// ----- 2. std::optional — a value that might not be present -----
// Better than returning -1 or nullptr to signal "no result"

std::optional<double> safe_sqrt(double x) {
    if (x < 0) return std::nullopt; // no result
    return std::sqrt(x);
}

std::optional<std::string> find_user(int id) {
    std::map<int, std::string> db = {{1, "Alice"}, {2, "Bob"}, {3, "Carol"}};
    auto it = db.find(id);
    if (it == db.end()) return std::nullopt;
    return it->second;
}

void demo_optional() {
    std::cout << "\n=== std::optional (C++17) ===\n";

    // Check with has_value() or just bool conversion
    auto result = safe_sqrt(16.0);
    if (result.has_value()) {
        std::cout << "sqrt(16) = " << *result << "\n"; // dereference to get value
    }

    auto no_result = safe_sqrt(-4.0);
    std::cout << "sqrt(-4) exists: " << std::boolalpha << no_result.has_value() << "\n";

    // value_or: provide a default if empty
    std::cout << "sqrt(-4) value_or(0) = " << no_result.value_or(0) << "\n";

    // Find user
    for (int id : {1, 5, 3}) {
        if (auto user = find_user(id)) {
            std::cout << "User " << id << ": " << *user << "\n";
        } else {
            std::cout << "User " << id << ": not found\n";
        }
    }

    // Optional in a container
    std::vector<std::optional<int>> sparse = {1, std::nullopt, 3, std::nullopt, 5};
    int sum = 0;
    for (const auto& v : sparse) {
        if (v) sum += *v; // skip nullopt entries
    }
    std::cout << "Sparse sum: " << sum << "\n";
}

// ----- 3. std::variant — type-safe union -----
// Holds exactly one value of a set of possible types.

using NumberOrString = std::variant<int, double, std::string>;

void process_value(const NumberOrString& v) {
    // std::visit calls the right overload based on the active type
    std::visit([](const auto& val) {
        using T = std::decay_t<decltype(val)>;
        if constexpr (std::is_same_v<T, int>) {
            std::cout << "int: " << val << " (hex: " << std::hex << val << std::dec << ")\n";
        } else if constexpr (std::is_same_v<T, double>) {
            std::cout << "double: " << val << "\n";
        } else {
            std::cout << "string: \"" << val << "\"\n";
        }
    }, v);
}

void demo_variant() {
    std::cout << "\n=== std::variant (C++17) ===\n";

    NumberOrString v1 = 42;
    NumberOrString v2 = 3.14;
    NumberOrString v3 = std::string("hello");

    process_value(v1);
    process_value(v2);
    process_value(v3);

    // Check which type is active
    std::cout << "v1 holds int: " << std::boolalpha << std::holds_alternative<int>(v1) << "\n";
    std::cout << "v1 index: " << v1.index() << "\n"; // 0=int, 1=double, 2=string

    // Safe get
    if (auto* p = std::get_if<int>(&v1)) {
        std::cout << "got int: " << *p << "\n";
    }

    // Error state: variant for error handling (monad-like)
    using Result = std::variant<int, std::string>; // int = ok, string = error
    auto safe_div = [](int a, int b) -> Result {
        if (b == 0) return std::string("division by zero");
        return a / b;
    };

    auto r1 = safe_div(10, 2);
    auto r2 = safe_div(10, 0);

    auto print_result = [](const Result& r) {
        if (auto* v = std::get_if<int>(&r))
            std::cout << "Result: " << *v << "\n";
        else
            std::cout << "Error: " << std::get<std::string>(r) << "\n";
    };
    print_result(r1);
    print_result(r2);
}

// ----- 4. std::string_view — non-owning string reference -----
// Cheaper than std::string when you just need to read a string.
// Does NOT own the data — the underlying string must outlive the view.

size_t count_vowels(std::string_view sv) {
    // sv is a view: no allocation, no copy
    return std::count_if(sv.begin(), sv.end(), [](char c) {
        return std::string("aeiouAEIOU").find(c) != std::string::npos;
    });
}

void demo_string_view() {
    std::cout << "\n=== std::string_view (C++17) ===\n";

    std::string str = "Hello, World!";
    std::string_view sv = str; // no copy

    // Read operations only
    std::cout << "sv = " << sv << "\n";
    std::cout << "length: " << sv.length() << "\n";
    std::cout << "substr(0,5): " << sv.substr(0, 5) << "\n"; // no allocation!

    // Pass to function — works with string literals, std::string, etc.
    std::cout << "vowels in 'Hello': " << count_vowels("Hello, World!") << "\n";

    // string_view from substring — no allocation
    std::string_view hello_part = sv.substr(0, 5);
    std::cout << "Part: " << hello_part << "\n";
}

// ----- 5. if/switch WITH INITIALIZER -----
void demo_init_statement() {
    std::cout << "\n=== IF WITH INITIALIZER (C++17) ===\n";

    std::map<std::string, int> inventory = {{"apples", 5}, {"bananas", 0}};

    // Classic: declare it, then use it
    // auto it = inventory.find("apples"); if (it != inventory.end()) ...
    //
    // Modern: initializer lives only within the if scope
    if (auto it = inventory.find("apples"); it != inventory.end()) {
        std::cout << "Found apples: " << it->second << "\n";
    }

    if (auto it = inventory.find("grapes"); it != inventory.end()) {
        std::cout << "Found grapes\n";
    } else {
        std::cout << "No grapes in inventory\n";
    }
    // 'it' is NOT accessible here — tighter scope, cleaner code

    // switch with initializer
    auto get_error_code = []() { return 404; };
    switch (int code = get_error_code(); code) {
        case 200: std::cout << "OK\n"; break;
        case 404: std::cout << "Not Found\n"; break;
        case 500: std::cout << "Server Error\n"; break;
        default:  std::cout << "Unknown: " << code << "\n";
    }
}

// ----- 6. std::any — type-erased container -----
void demo_any() {
    std::cout << "\n=== std::any (C++17) ===\n";

    std::any a = 42;
    std::cout << "any holds int: " << std::any_cast<int>(a) << "\n";

    a = std::string("hello");
    std::cout << "any holds string: " << std::any_cast<std::string>(a) << "\n";

    a = 3.14;
    std::cout << "any holds double: " << std::any_cast<double>(a) << "\n";

    // Safe cast with pointer form (returns nullptr on wrong type)
    if (auto* p = std::any_cast<double>(&a)) {
        std::cout << "Safe cast: " << *p << "\n";
    }
    if (auto* p = std::any_cast<int>(&a)) {
        std::cout << "Wrong type — won't print\n";
    } else {
        std::cout << "std::any doesn't hold int right now\n";
    }
}

// =============================================================
// C++20 FEATURES
// =============================================================

// ----- 7. CONCEPTS — express template requirements -----
// (Requires C++20)

#if __cplusplus >= 202002L

#include <concepts>
#include <ranges>
#include <span>

// Define a concept: a named constraint on a template type
template<typename T>
concept Numeric = std::is_integral_v<T> || std::is_floating_point_v<T>;

template<typename T>
concept Printable = requires(T t) {
    { std::cout << t } -> std::same_as<std::ostream&>; // must support <<
};

template<typename T>
concept Container = requires(T c) {
    { c.begin() } -> std::input_or_output_iterator;
    { c.end() }   -> std::input_or_output_iterator;
    { c.size() }  -> std::convertible_to<size_t>;
};

// Function constrained by a concept (much cleaner than SFINAE)
template<Numeric T>
T multiply(T a, T b) { return a * b; }

template<Printable T>
void print_it(const T& val) { std::cout << "Printable: " << val << "\n"; }

// Concept in abbreviated form (C++20)
void print_all_elements(Container auto& c) {
    for (const auto& e : c) std::cout << e << " ";
    std::cout << "\n";
}

void demo_concepts() {
    std::cout << "\n=== CONCEPTS (C++20) ===\n";
    std::cout << "multiply(3, 4) = " << multiply(3, 4) << "\n";
    std::cout << "multiply(2.5, 4.0) = " << multiply(2.5, 4.0) << "\n";
    // multiply("a", "b"); // ERROR: "a" doesn't satisfy Numeric

    print_it(42);
    print_it(std::string("hello"));

    std::vector<int> v = {1, 2, 3};
    print_all_elements(v);
}

// ----- 8. RANGES (C++20) — lazy, composable transformations -----
void demo_ranges() {
    std::cout << "\n=== RANGES (C++20) ===\n";
    namespace ranges = std::ranges;
    namespace views  = std::ranges::views;

    std::vector<int> v = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Compose views lazily (nothing computed until iterated)
    auto result = v | views::filter([](int x) { return x % 2 == 0; })
                    | views::transform([](int x) { return x * x; })
                    | views::take(3);

    std::cout << "first 3 squares of evens: ";
    for (int x : result) std::cout << x << " "; // 4 16 36
    std::cout << "\n";

    // Sort in place
    std::vector<int> v2 = {5, 2, 8, 1, 9};
    ranges::sort(v2);
    std::cout << "sorted: ";
    for (int x : v2) std::cout << x << " ";
    std::cout << "\n";

    // views::iota — generate a sequence
    for (int x : views::iota(1, 6)) std::cout << x << " ";
    std::cout << "(iota 1..5)\n";
}

// ----- 9. std::span (C++20) — non-owning view over contiguous data -----
double average(std::span<const double> data) {
    if (data.empty()) return 0.0;
    return std::accumulate(data.begin(), data.end(), 0.0) / data.size();
}

void demo_span() {
    std::cout << "\n=== std::span (C++20) ===\n";

    // Works with C arrays, std::array, std::vector — no need for overloads
    double arr[] = {1.0, 2.0, 3.0, 4.0, 5.0};
    std::vector<double> vec = {10.0, 20.0, 30.0};
    std::array<double, 4> sa = {1.5, 2.5, 3.5, 4.5};

    std::cout << "C array average:    " << average(arr) << "\n";
    std::cout << "vector average:     " << average(vec) << "\n";
    std::cout << "std::array average: " << average(sa)  << "\n";

    // Subspan
    std::span<const double> full_span(arr);
    auto first_three = full_span.first(3);
    std::cout << "first 3 average: " << average(first_three) << "\n";
}

// ----- 10. THREE-WAY COMPARISON (spaceship operator) -----
struct Version {
    int major, minor, patch;

    // <=> generates ==, !=, <, >, <=, >= automatically
    auto operator<=>(const Version&) const = default;
};

void demo_spaceship() {
    std::cout << "\n=== SPACESHIP OPERATOR (C++20) ===\n";
    Version v1 = {1, 2, 3};
    Version v2 = {1, 3, 0};
    Version v3 = {1, 2, 3};

    std::cout << std::boolalpha;
    std::cout << "v1 < v2:  " << (v1 < v2)  << "\n"; // true
    std::cout << "v1 > v2:  " << (v1 > v2)  << "\n"; // false
    std::cout << "v1 == v3: " << (v1 == v3) << "\n"; // true
}

#else

void demo_concepts()   { std::cout << "\n[concepts skipped — need C++20]\n"; }
void demo_ranges()     { std::cout << "\n[ranges skipped — need C++20]\n"; }
void demo_span()       { std::cout << "\n[span skipped — need C++20]\n"; }
void demo_spaceship()  { std::cout << "\n[spaceship skipped — need C++20]\n"; }

#endif

// =============================================================
// MAIN
// =============================================================
int main() {
    // C++17
    demo_structured_bindings();
    demo_optional();
    demo_variant();
    demo_string_view();
    demo_init_statement();
    demo_any();

    // C++20
    demo_concepts();
    demo_ranges();
    demo_span();
    demo_spaceship();

    return 0;
}

// =============================================================
// C++17 QUICK REFERENCE
// =============================================================
// Structured bindings:  auto [a, b] = pair_or_tuple_or_struct
// std::optional<T>:     may or may not hold a T
// std::variant<Ts...>:  holds exactly one of the listed types
// std::string_view:     non-owning, fast string reference
// if (init; cond):      scope the variable to the if block
// std::any:             type-erased value
// inline variables:     define in header, one definition per program
//
// C++20 QUICK REFERENCE
// =============================================================
// Concepts:     template<Concept T> — express type requirements
// Ranges:       v | views::filter(...) | views::transform(...)
// std::span<T>: non-owning view over contiguous data
// <=>:          one definition generates all 6 comparison operators
// std::format:  Python-like formatting (if <format> is available)
// Coroutines:   co_await, co_yield, co_return — async/generator primitives
// =============================================================
