// =============================================================
// TOPIC: Move Semantics & Perfect Forwarding
// =============================================================
// What you will learn:
//   - lvalue vs rvalue — the fundamental distinction
//   - rvalue references (T&&)
//   - std::move — casting to rvalue reference
//   - Move constructor and move assignment operator
//   - Perfect forwarding with std::forward
//   - Return Value Optimization (RVO/NRVO)
//   - When to use std::move and when NOT to
//   - Forwarding references (universal references)
//
// Compile:  g++ -std=c++17 02_move_semantics.cpp -o move
// Run:      ./move
// =============================================================

#include <iostream>
#include <string>
#include <vector>
#include <utility>    // std::move, std::forward
#include <algorithm>  // std::swap

// =============================================================
// lvalue vs rvalue
// =============================================================
// lvalue: has a name, has an address, can appear on the LEFT of =
//   Example: int x = 5;  x is an lvalue.
//
// rvalue: a temporary, no name, no persistent address — RIGHT side only
//   Example: 5, "hello", x + y, std::string("temp")
//
// rvalue REFERENCE (T&&): binds to rvalues (temporaries)
// This allows us to "steal" resources from temporaries!

void demo_lvalue_rvalue() {
    std::cout << "=== lvalue vs rvalue ===\n";

    int x = 10;    // x is lvalue, 10 is rvalue
    int y = x;     // y is lvalue, x is lvalue (can copy from lvalues)

    // int& lref = 5;         // ERROR: lvalue ref cannot bind to rvalue
    int&& rref = 5;            // OK: rvalue ref binds to rvalue (temporary)
    std::cout << "rvalue ref: " << rref << "\n";

    // After binding, rref itself is an lvalue!
    // int& lref2 = rref;     // OK — rref has a name, so it's an lvalue now

    std::string tmp = "hello";
    std::string&& s_rref = std::move(tmp); // std::move casts tmp to rvalue ref
    // tmp is now in a "valid but unspecified" state
    std::cout << "s_rref: " << s_rref << "\n";
    (void)y;
}

// =============================================================
// THE PROBLEM MOVE SOLVES — copying is expensive
// =============================================================
class BigBuffer {
public:
    std::vector<int> data;
    std::string name;

    // Normal constructor
    BigBuffer(const std::string& n, size_t size) : name(n) {
        data.resize(size, 0);
        std::cout << "[BigBuffer] Constructed: " << name
                  << " (size=" << size << ")\n";
    }

    // COPY constructor — must allocate new memory and copy all data
    BigBuffer(const BigBuffer& other)
        : data(other.data), name(other.name + "_copy") {
        std::cout << "[BigBuffer] COPIED: " << name
                  << " (expensive! copied " << data.size() << " elements)\n";
    }

    // MOVE constructor — steals the resources, no allocation
    BigBuffer(BigBuffer&& other) noexcept
        : data(std::move(other.data)),   // steal the vector's buffer
          name(std::move(other.name)) {  // steal the string's buffer
        std::cout << "[BigBuffer] MOVED: (cheap! no allocation)\n";
        // other.data is now empty, other.name is now empty
    }

    // COPY assignment
    BigBuffer& operator=(const BigBuffer& other) {
        data = other.data;
        name = other.name + "_assigned";
        std::cout << "[BigBuffer] COPY ASSIGNED\n";
        return *this;
    }

    // MOVE assignment — steal resources
    BigBuffer& operator=(BigBuffer&& other) noexcept {
        data = std::move(other.data);
        name = std::move(other.name);
        std::cout << "[BigBuffer] MOVE ASSIGNED\n";
        return *this;
    }

    ~BigBuffer() {
        std::cout << "[BigBuffer] Destroyed: " << (name.empty() ? "(moved-from)" : name) << "\n";
    }

    void print() const {
        std::cout << "Buffer '" << name << "', size=" << data.size() << "\n";
    }
};

void demo_copy_vs_move() {
    std::cout << "\n=== COPY vs MOVE ===\n";

    BigBuffer original("original", 1000000);

    std::cout << "\n-- Copying --\n";
    BigBuffer copied = original;  // COPY constructor
    copied.print();
    original.print(); // original unchanged

    std::cout << "\n-- Moving --\n";
    BigBuffer moved = std::move(original); // MOVE constructor
    moved.print();
    // original is now in a valid but empty state
    std::cout << "original after move: ";
    original.print(); // name is empty, data is empty

    std::cout << "\n-- Move assignment --\n";
    BigBuffer target("target", 10);
    target = std::move(moved); // MOVE assignment
    target.print();
}

// =============================================================
// std::move — does NOT move, just casts to rvalue reference
// =============================================================
// It's a CAST. The actual move happens in the move constructor/assignment.
// After std::move(x), x is in a "valid but unspecified" state.
// Don't use x after std::move(x) unless you reinitialize it.

void demo_std_move() {
    std::cout << "\n=== std::move USAGE ===\n";

    std::string s = "expensive string content";
    std::cout << "Before: s = " << s << "\n";

    std::string s2 = std::move(s); // s's buffer stolen by s2
    std::cout << "After move: s  = '" << s  << "' (empty or unspecified)\n";
    std::cout << "After move: s2 = '" << s2 << "'\n";

    // You can reuse s after reinitializing it
    s = "new value";
    std::cout << "After reinit: s = " << s << "\n";

    // move into a vector is very efficient
    std::vector<std::string> vec;
    std::string big = "a very large string that would be expensive to copy";
    vec.push_back(std::move(big)); // no copy — buffer stolen
    std::cout << "big after push_back(move): '" << big << "'\n"; // empty
}

// =============================================================
// PERFECT FORWARDING
// =============================================================
// Problem: a wrapper function that calls another function
// must preserve the value category (lvalue or rvalue) of its args.
//
// T&& in a template is a FORWARDING REFERENCE (universal reference),
// not just an rvalue reference.

void process(int& x)  { std::cout << "process(int&)  " << x << "\n"; }  // lvalue overload
void process(int&& x) { std::cout << "process(int&&) " << x << "\n"; } // rvalue overload

// BAD wrapper — always calls lvalue version
template<typename T>
void bad_wrapper(T x) {
    process(x); // x has a name → always an lvalue here!
}

// GOOD wrapper — uses perfect forwarding
template<typename T>
void good_wrapper(T&& arg) {
    // std::forward<T>(arg) preserves the value category:
    // - if T is int&  (lvalue was passed), forward as lvalue
    // - if T is int   (rvalue was passed), forward as rvalue
    process(std::forward<T>(arg));
}

void demo_perfect_forwarding() {
    std::cout << "\n=== PERFECT FORWARDING ===\n";

    int x = 42;

    std::cout << "bad_wrapper(lvalue): ";
    bad_wrapper(x);      // passes lvalue — but calls lvalue version? No! copies!

    std::cout << "bad_wrapper(rvalue): ";
    bad_wrapper(42);     // 42 is rvalue — but bad_wrapper copies, always calls lvalue

    std::cout << "\ngood_wrapper(lvalue): ";
    good_wrapper(x);     // T deduced as int& → forward as lvalue

    std::cout << "good_wrapper(rvalue): ";
    good_wrapper(42);    // T deduced as int  → forward as rvalue
}

// =============================================================
// FORWARDING IN FACTORY FUNCTIONS — emplace_back is the real example
// =============================================================
template<typename T, typename... Args>
T create(Args&&... args) {
    // Forward all arguments to T's constructor
    return T(std::forward<Args>(args)...);
}

void demo_factory() {
    std::cout << "\n=== FACTORY WITH PERFECT FORWARDING ===\n";

    // create<BigBuffer> forwards arguments directly to BigBuffer constructor
    auto buf = create<BigBuffer>("factory_made", 5);
    buf.print();

    auto s = create<std::string>(5, 'x'); // string(5, 'x') = "xxxxx"
    std::cout << "Created string: " << s << "\n";
}

// =============================================================
// RETURN VALUE OPTIMIZATION (RVO / NRVO)
// =============================================================
// The compiler can construct the return value DIRECTLY in the
// caller's memory, eliminating copy/move entirely.
// This is guaranteed in C++17 for prvalues (RVO).
// NRVO (named) is allowed but not guaranteed.

BigBuffer make_buffer(const std::string& name, size_t size) {
    return BigBuffer(name, size); // RVO: compiler eliminates copy/move
}

BigBuffer make_named_buffer(bool large) {
    BigBuffer result(large ? "big" : "small", large ? 1000 : 10);
    return result; // NRVO: compiler may eliminate copy/move
}

void demo_rvo() {
    std::cout << "\n=== RVO / NRVO ===\n";
    std::cout << "-- RVO (guaranteed in C++17) --\n";
    BigBuffer b = make_buffer("rvo_test", 100); // no copy/move!
    b.print();

    std::cout << "-- NRVO (compiler optimization) --\n";
    BigBuffer b2 = make_named_buffer(false); // likely no copy/move
    b2.print();
}

// =============================================================
// MAIN
// =============================================================
int main() {
    demo_lvalue_rvalue();
    demo_copy_vs_move();
    demo_std_move();
    demo_perfect_forwarding();
    demo_factory();
    demo_rvo();

    return 0;
}

// =============================================================
// KEY TAKEAWAYS
// =============================================================
// Move semantics: instead of copying large resources (buffers, files),
// "steal" them from temporaries. HUGE performance improvement.
//
// std::move(x): cast x to rvalue ref. After this, don't use x without reinit.
//
// When to std::move:
//   - Into containers: vec.push_back(std::move(large_obj))
//   - In constructors/assignment accepting by value: member = std::move(param)
//   - Returning local variable (but RVO is often better, don't force)
//
// When NOT to std::move:
//   - On the return statement of a local variable (disables RVO!)
//   - On a const object (const T&& can't be stolen from)
//   - When you still need to use the variable
//
// Perfect forwarding: use T&& + std::forward<T> when writing wrappers/factories
// to preserve lvalue/rvalue-ness of the arguments passed in.
// =============================================================
