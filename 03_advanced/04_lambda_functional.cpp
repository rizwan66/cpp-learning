// =============================================================
// TOPIC: Lambdas & Functional Programming
// =============================================================
// What you will learn:
//   - Lambda syntax: [capture](params) -> return_type { body }
//   - Capture modes: by value [=], by reference [&], mixed
//   - Mutable lambdas
//   - std::function — type-erased callable wrapper
//   - Higher-order functions: map, filter, reduce
//   - Function composition
//   - std::bind (and why lambdas are usually better)
//   - Algorithms with lambdas
//   - Immediately Invoked Lambda Expressions (IILE)
//
// Compile:  g++ -std=c++17 04_lambda_functional.cpp -o lambda
// Run:      ./lambda
// =============================================================

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <functional>  // std::function, std::bind
#include <numeric>     // std::accumulate, std::iota
#include <map>

// =============================================================
// 1. LAMBDA BASICS
// =============================================================
void demo_basic_lambda() {
    std::cout << "=== LAMBDA BASICS ===\n";

    // Simplest lambda: no capture, no params
    auto greet = []() { std::cout << "Hello, Lambda!\n"; };
    greet();

    // Lambda with parameters
    auto add = [](int a, int b) { return a + b; };
    std::cout << "add(3,4) = " << add(3, 4) << "\n";

    // Explicit return type
    auto divide = [](double a, double b) -> double {
        if (b == 0) throw std::invalid_argument("divide by zero");
        return a / b;
    };
    std::cout << "divide(10, 3) = " << divide(10, 3) << "\n";

    // Lambda as argument to std::sort
    std::vector<int> v = {5, 2, 8, 1, 9, 3};
    std::sort(v.begin(), v.end(), [](int a, int b) { return a > b; }); // descending
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";

    // Immediately Invoked Lambda (IILE) — called right where it's defined
    int result = [](int x, int y) { return x * x + y * y; }(3, 4);
    std::cout << "IILE: 3^2 + 4^2 = " << result << "\n";
}

// =============================================================
// 2. CAPTURES
// =============================================================
void demo_captures() {
    std::cout << "\n=== CAPTURES ===\n";

    int x = 10;
    double rate = 0.05;
    std::string label = "Total";

    // [x] — capture x by VALUE (copy made when lambda is created)
    auto by_value = [x]() { std::cout << "x by value: " << x << "\n"; };
    x = 999; // change x after lambda creation
    by_value(); // still prints 10 (captured the old value)

    // [&x] — capture x by REFERENCE (sees current value)
    x = 10; // reset
    auto by_ref = [&x]() { std::cout << "x by ref: " << x << "\n"; };
    x = 999;
    by_ref(); // prints 999 (sees the change)

    // [=] — capture ALL locals by value
    auto capture_all_val = [=]() {
        std::cout << "x=" << x << " rate=" << rate << " label=" << label << "\n";
    };
    capture_all_val();

    // [&] — capture ALL locals by reference
    auto capture_all_ref = [&]() {
        x++;
        std::cout << "x incremented to " << x << "\n";
    };
    capture_all_ref();
    std::cout << "x after: " << x << "\n";

    // [=, &rate] — most by value, rate by reference
    double total = 100.0;
    auto mixed = [=, &rate]() mutable {
        rate += 0.01; // modify rate by reference
        total *= (1 + rate); // total is a copy (mutable lets us modify it)
        return total;
    };
    std::cout << "Total with interest: " << mixed() << "\n";
    std::cout << "Rate changed to: " << rate << "\n";

    // Capture 'this' in a class method (see class example below)
    // [this] or [*this] (C++17: captures by value)
}

// =============================================================
// 3. MUTABLE LAMBDAS
// =============================================================
void demo_mutable_lambda() {
    std::cout << "\n=== MUTABLE LAMBDA ===\n";

    // By default, captured-by-value variables cannot be modified.
    // 'mutable' allows modifying the COPY (not the original).

    int counter = 0;
    auto increment = [counter]() mutable {
        ++counter; // modifies the local copy, NOT the outer counter
        return counter;
    };

    std::cout << increment() << "\n"; // 1
    std::cout << increment() << "\n"; // 2
    std::cout << increment() << "\n"; // 3
    std::cout << "outer counter: " << counter << "\n"; // 0 — unchanged

    // Counter that persists across calls (use ref capture for shared state)
    auto persistent_counter = [c = 0]() mutable { return ++c; };
    // c = 0 is an init-capture (C++14)
    for (int i = 0; i < 5; i++) std::cout << persistent_counter() << " ";
    std::cout << "\n";
}

// =============================================================
// 4. std::function — store any callable
// =============================================================
void demo_std_function() {
    std::cout << "\n=== std::function ===\n";

    // std::function<return_type(param_types...)>
    std::function<int(int, int)> op;

    // Assign a lambda
    op = [](int a, int b) { return a + b; };
    std::cout << "add: " << op(3, 4) << "\n";

    // Reassign to a different lambda
    op = [](int a, int b) { return a * b; };
    std::cout << "multiply: " << op(3, 4) << "\n";

    // Assign a regular function
    auto square_func = [](int x) { return x * x; };
    std::function<int(int)> f = square_func;
    std::cout << "square(5): " << f(5) << "\n";

    // std::function in a map (dispatch table)
    std::map<std::string, std::function<double(double,double)>> operations;
    operations["add"] = [](double a, double b) { return a + b; };
    operations["sub"] = [](double a, double b) { return a - b; };
    operations["mul"] = [](double a, double b) { return a * b; };
    operations["div"] = [](double a, double b) { return b != 0 ? a/b : 0; };

    for (const auto& [name, fn] : operations) {
        std::cout << "10 " << name << " 3 = " << fn(10, 3) << "\n";
    }
}

// =============================================================
// 5. HIGHER-ORDER FUNCTIONS
// =============================================================
// Functions that take or return other functions.

// MAP: apply a function to every element
template<typename T, typename F>
std::vector<T> map_vec(const std::vector<T>& v, F func) {
    std::vector<T> result;
    result.reserve(v.size());
    for (const auto& e : v) result.push_back(func(e));
    return result;
}

// FILTER: keep elements that satisfy a predicate
template<typename T, typename Predicate>
std::vector<T> filter_vec(const std::vector<T>& v, Predicate pred) {
    std::vector<T> result;
    std::copy_if(v.begin(), v.end(), std::back_inserter(result), pred);
    return result;
}

// REDUCE: combine all elements into a single value
template<typename T, typename BinOp>
T reduce_vec(const std::vector<T>& v, T init, BinOp op) {
    return std::accumulate(v.begin(), v.end(), init, op);
}

void demo_higher_order() {
    std::cout << "\n=== HIGHER-ORDER FUNCTIONS ===\n";

    std::vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    auto doubled = map_vec(nums, [](int x) { return x * 2; });
    std::cout << "doubled: ";
    for (int x : doubled) std::cout << x << " ";
    std::cout << "\n";

    auto evens = filter_vec(nums, [](int x) { return x % 2 == 0; });
    std::cout << "evens: ";
    for (int x : evens) std::cout << x << " ";
    std::cout << "\n";

    int product = reduce_vec(nums, 1, [](int a, int b) { return a * b; });
    std::cout << "product: " << product << "\n";

    // Chain: square the even numbers and sum them
    auto evens_only = filter_vec(nums, [](int x) { return x % 2 == 0; });
    auto evens_sq   = map_vec(evens_only, [](int x) { return x * x; });
    int sum = reduce_vec(evens_sq, 0, [](int a, int b) { return a + b; });
    std::cout << "sum of squares of evens: " << sum << "\n"; // 4+16+36+64+100 = 220
}

// =============================================================
// 6. FUNCTION COMPOSITION
// =============================================================
template<typename F, typename G>
auto compose(F f, G g) {
    return [f, g](auto x) { return f(g(x)); }; // f(g(x))
}

void demo_composition() {
    std::cout << "\n=== FUNCTION COMPOSITION ===\n";

    auto double_it  = [](int x) { return x * 2; };
    auto add_ten    = [](int x) { return x + 10; };
    auto square_it  = [](int x) { return x * x; };

    // Compose two functions: first double, then add ten
    auto double_then_add = compose(add_ten, double_it); // add_ten(double_it(x))
    std::cout << "double_then_add(5) = " << double_then_add(5) << "\n"; // (5*2)+10 = 20

    // Compose three functions
    auto three_step = compose(add_ten, compose(square_it, double_it));
    std::cout << "double->square->add10(3) = " << three_step(3) << "\n"; // (3*2)^2+10 = 46
}

// =============================================================
// 7. STL ALGORITHMS WITH LAMBDAS
// =============================================================
void demo_algorithms() {
    std::cout << "\n=== STL ALGORITHMS WITH LAMBDAS ===\n";

    std::vector<int> v = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5};

    // for_each
    std::cout << "squares: ";
    std::for_each(v.begin(), v.end(), [](int x) { std::cout << x*x << " "; });
    std::cout << "\n";

    // count_if
    int fives = std::count_if(v.begin(), v.end(), [](int x) { return x == 5; });
    std::cout << "count of 5s: " << fives << "\n";

    // find_if
    auto it = std::find_if(v.begin(), v.end(), [](int x) { return x > 7; });
    if (it != v.end()) std::cout << "first > 7: " << *it << "\n";

    // any_of / all_of / none_of
    std::cout << std::boolalpha;
    std::cout << "any > 8:  " << std::any_of(v.begin(), v.end(), [](int x) { return x > 8; }) << "\n";
    std::cout << "all > 0:  " << std::all_of(v.begin(), v.end(), [](int x) { return x > 0; }) << "\n";
    std::cout << "none < 0: " << std::none_of(v.begin(), v.end(),[](int x) { return x < 0; }) << "\n";

    // transform (in-place square)
    std::vector<int> result(v.size());
    std::transform(v.begin(), v.end(), result.begin(), [](int x) { return x * x; });
    std::cout << "transformed: ";
    for (int x : result) std::cout << x << " ";
    std::cout << "\n";

    // remove_if + erase (erase-remove idiom)
    std::vector<int> v2 = v;
    v2.erase(std::remove_if(v2.begin(), v2.end(), [](int x) { return x % 2 == 0; }),
             v2.end());
    std::cout << "odd-only: ";
    for (int x : v2) std::cout << x << " ";
    std::cout << "\n";

    // sort with custom comparator
    std::vector<std::string> words = {"banana", "apple", "cherry", "date", "elderberry"};
    std::sort(words.begin(), words.end(), [](const std::string& a, const std::string& b) {
        return a.length() < b.length(); // sort by string length
    });
    std::cout << "sorted by length: ";
    for (const auto& w : words) std::cout << w << " ";
    std::cout << "\n";
}

// =============================================================
// MAIN
// =============================================================
int main() {
    demo_basic_lambda();
    demo_captures();
    demo_mutable_lambda();
    demo_std_function();
    demo_higher_order();
    demo_composition();
    demo_algorithms();
    return 0;
}

// =============================================================
// LAMBDA CHEAT SHEET
// =============================================================
// []        → capture nothing
// [=]       → capture all by value
// [&]       → capture all by reference
// [x]       → capture x by value
// [&x]      → capture x by reference
// [x, &y]   → x by value, y by reference
// [=, &x]   → all by value except x by reference
// [x = expr]→ init-capture (C++14): create new variable x
// [this]    → capture the this pointer
// [*this]   → capture *this by value (C++17)
//
// Prefer lambdas over std::bind — lambdas are clearer.
// Use auto for lambda variable type, or std::function if you need to
// store it in a container or pass it across translation units.
// =============================================================
