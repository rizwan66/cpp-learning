// =============================================================
// TOPIC: Templates — Introduction
// =============================================================
// What you will learn:
//   - Why templates exist (avoid code duplication for different types)
//   - Function templates
//   - Class templates
//   - Template type deduction
//   - Template specialization (full and partial)
//   - Non-type template parameters
//   - Templates with multiple type parameters
//
// Compile:  g++ -std=c++17 05_templates_intro.cpp -o templates
// Run:      ./templates
// =============================================================

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

// =============================================================
// THE PROBLEM TEMPLATES SOLVE
// =============================================================
// Without templates, you'd write:
//   int    max_int(int a, int b)       { return (a > b) ? a : b; }
//   double max_double(double a, double b) { return (a > b) ? a : b; }
//   string max_string(string a, string b) { return (a > b) ? a : b; }
// Same logic, just different types — wasteful!
//
// With templates, one definition works for any type:

// =============================================================
// FUNCTION TEMPLATES
// =============================================================

// template<typename T>: T is a placeholder for any type
template<typename T>
T my_max(T a, T b) {
    return (a > b) ? a : b;
}

// Template with multiple type parameters
template<typename T, typename U>
void print_pair(T first, U second) {
    std::cout << "(" << first << ", " << second << ")\n";
}

// Template that works on any container
template<typename Container>
void print_container(const Container& c, const std::string& label = "") {
    if (!label.empty()) std::cout << label << ": ";
    std::cout << "[";
    bool first = true;
    for (const auto& elem : c) {
        if (!first) std::cout << ", ";
        std::cout << elem;
        first = false;
    }
    std::cout << "]\n";
}

// Template returning a different type (uses two type params)
template<typename T, typename U>
auto add(T a, U b) -> decltype(a + b) {  // trailing return type
    return a + b;
}

// Swap using templates
template<typename T>
void my_swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// =============================================================
// CLASS TEMPLATE — a generic container (simplified stack)
// =============================================================
template<typename T>
class Stack {
private:
    std::vector<T> elements;

public:
    void push(const T& item) {
        elements.push_back(item);
    }

    T pop() {
        if (elements.empty()) {
            throw std::underflow_error("Stack is empty");
        }
        T top = elements.back();
        elements.pop_back();
        return top;
    }

    const T& peek() const {
        if (elements.empty()) {
            throw std::underflow_error("Stack is empty");
        }
        return elements.back();
    }

    bool empty() const { return elements.empty(); }
    size_t size() const { return elements.size(); }

    void print() const {
        std::cout << "Stack [bottom -> top]: ";
        for (const auto& e : elements) std::cout << e << " ";
        std::cout << "\n";
    }
};

// =============================================================
// CLASS TEMPLATE: Pair (like std::pair but educational)
// =============================================================
template<typename First, typename Second>
class Pair {
public:
    First  first;
    Second second;

    Pair(const First& f, const Second& s) : first(f), second(s) {}

    void print() const {
        std::cout << "Pair<" << first << ", " << second << ">\n";
    }

    // Swap the pair values (the types must match)
    void swap_values() {
        First temp = first;
        first  = static_cast<First>(second);
        second = static_cast<Second>(temp);
    }
};

// =============================================================
// NON-TYPE TEMPLATE PARAMETERS — a value (not a type) as parameter
// =============================================================
// Example: std::array<int, 5> uses a non-type parameter for size.

template<typename T, int N>
class FixedArray {
private:
    T data[N];

public:
    FixedArray() {
        for (int i = 0; i < N; i++) data[i] = T{};
    }

    T& operator[](int i)             { return data[i]; }
    const T& operator[](int i) const { return data[i]; }
    int size() const { return N; }

    void fill(const T& val) {
        for (int i = 0; i < N; i++) data[i] = val;
    }

    void print() const {
        std::cout << "FixedArray<" << N << ">: [";
        for (int i = 0; i < N; i++) {
            std::cout << data[i];
            if (i + 1 < N) std::cout << ", ";
        }
        std::cout << "]\n";
    }
};

// =============================================================
// TEMPLATE SPECIALIZATION — override the generic template for a specific type
// =============================================================

// Generic template: print any type
template<typename T>
void type_info_print(const T& val) {
    std::cout << "Value: " << val << " (generic type)\n";
}

// Full specialization for bool (different behavior)
template<>
void type_info_print<bool>(const bool& val) {
    std::cout << "Boolean: " << (val ? "TRUE" : "FALSE") << "\n";
}

// Full specialization for std::string
template<>
void type_info_print<std::string>(const std::string& val) {
    std::cout << "String: \"" << val << "\" (length: " << val.length() << ")\n";
}

// Class template specialization: special Stack<bool> that packs bits
// (simplified — just showing the concept)
template<>
class Stack<bool> {
private:
    std::vector<bool> elements;
public:
    void push(bool item) {
        elements.push_back(item);
        std::cout << "[BoolStack] pushed " << std::boolalpha << item << "\n";
    }
    bool pop() {
        bool top = elements.back();
        elements.pop_back();
        return top;
    }
    size_t size() const { return elements.size(); }
    void print() const {
        std::cout << "BoolStack: ";
        for (bool b : elements) std::cout << std::boolalpha << b << " ";
        std::cout << "\n";
    }
};

// =============================================================
// MAIN
// =============================================================
int main() {

    // Function templates
    std::cout << "=== FUNCTION TEMPLATES ===\n";

    // Explicit type: my_max<int>
    std::cout << "my_max<int>(3, 7)       = " << my_max<int>(3, 7)         << "\n";
    // Type deduction: compiler infers T = double from arguments
    std::cout << "my_max(3.14, 2.71)      = " << my_max(3.14, 2.71)        << "\n";
    std::cout << "my_max(\"apple\",\"banana\") = " << my_max(std::string("apple"), std::string("banana")) << "\n";

    print_pair(42, "hello");
    print_pair(3.14, true);

    std::vector<int> vi = {1, 2, 3, 4, 5};
    std::vector<std::string> vs = {"x", "y", "z"};
    print_container(vi, "ints");
    print_container(vs, "strings");

    auto sum = add(3, 4.5); // int + double -> double
    std::cout << "add(3, 4.5) = " << sum << "\n";

    int a = 10, b = 20;
    my_swap(a, b);
    std::cout << "After swap: a=" << a << ", b=" << b << "\n";

    // Class template: Stack
    std::cout << "\n=== CLASS TEMPLATE: Stack ===\n";
    Stack<int> int_stack;
    int_stack.push(1);
    int_stack.push(2);
    int_stack.push(3);
    int_stack.print();
    std::cout << "pop: " << int_stack.pop() << "\n";
    std::cout << "peek: " << int_stack.peek() << "\n";
    int_stack.print();

    Stack<std::string> str_stack;
    str_stack.push("first");
    str_stack.push("second");
    str_stack.push("third");
    str_stack.print();

    // Multiple type params: Pair
    std::cout << "\n=== CLASS TEMPLATE: Pair ===\n";
    Pair<int, std::string> p1(42, "forty-two");
    p1.print();
    Pair<double, double> p2(3.14, 2.71);
    p2.print();

    // Non-type parameter
    std::cout << "\n=== NON-TYPE TEMPLATE PARAMETER ===\n";
    FixedArray<int, 5> fa;
    for (int i = 0; i < fa.size(); i++) fa[i] = (i + 1) * 10;
    fa.print();

    FixedArray<double, 3> fb;
    fb.fill(0.5);
    fb.print();

    // Specialization
    std::cout << "\n=== TEMPLATE SPECIALIZATION ===\n";
    type_info_print(42);
    type_info_print(3.14);
    type_info_print(true);  // uses bool specialization
    type_info_print(std::string("hello")); // uses string specialization

    // Bool stack (specialized class)
    std::cout << "\n=== CLASS SPECIALIZATION: Stack<bool> ===\n";
    Stack<bool> bool_stack;
    bool_stack.push(true);
    bool_stack.push(false);
    bool_stack.push(true);
    bool_stack.print();
    std::cout << "pop: " << std::boolalpha << bool_stack.pop() << "\n";

    // Template exception handling
    std::cout << "\n=== EXCEPTION FROM TEMPLATE ===\n";
    Stack<int> empty_stack;
    try {
        empty_stack.pop();
    } catch (const std::underflow_error& e) {
        std::cout << "Caught: " << e.what() << "\n";
    }

    return 0;
}

// =============================================================
// TEMPLATE RULES
// =============================================================
// Templates are instantiated at compile time — one copy per type used.
// This means: faster at runtime, but larger binary and slower compile.
//
// Template code must be in header files (or in the same .cpp file)
// because the compiler needs the full definition at the point of use.
//
// Type T must support all operations used in the template body.
// If you call T::size() but T doesn't have it — compile error.
//
// (C++20 adds 'concepts' to express type requirements clearly — see Advanced.)
// =============================================================
