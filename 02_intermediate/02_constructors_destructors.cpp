// =============================================================
// TOPIC: Constructors, Destructors & Object Lifecycle
// =============================================================
// What you will learn:
//   - Default constructor
//   - Parameterized constructor
//   - Copy constructor
//   - Move constructor (C++11)
//   - Copy assignment operator
//   - Move assignment operator
//   - Destructor
//   - The Rule of Three / Five / Zero
//   - RAII — Resource Acquisition Is Initialization
//   - Delegating constructors
//   - explicit keyword
//
// Compile:  g++ -std=c++17 02_constructors_destructors.cpp -o lifecycle
// Run:      ./lifecycle
// =============================================================

#include <iostream>
#include <string>
#include <utility>  // std::move

// =============================================================
// EXAMPLE 1: SIMPLE OBJECT — default and parameterized constructors
// =============================================================
class Person {
public:
    std::string name;
    int age;

    // Default constructor: no arguments
    Person() : name("Unknown"), age(0) {
        std::cout << "[Person] Default constructed: " << name << "\n";
    }

    // Parameterized constructor
    Person(const std::string& name, int age) : name(name), age(age) {
        std::cout << "[Person] Constructed: " << name << ", age " << age << "\n";
    }

    // Destructor: called when the object goes out of scope or is deleted
    ~Person() {
        std::cout << "[Person] Destroyed: " << name << "\n";
    }

    void greet() const {
        std::cout << "Hi, I'm " << name << " (" << age << ")\n";
    }
};

// =============================================================
// EXAMPLE 2: RESOURCE-MANAGING CLASS — Rule of Five
// =============================================================
// When your class manages a resource (heap memory, file, socket),
// you need to explicitly define: copy ctor, copy assign, move ctor,
// move assign, and destructor. This is the RULE OF FIVE.
//
// If you need none of them, define none (RULE OF ZERO — use RAII types).

class DynamicArray {
private:
    int* data;
    size_t size;

public:
    // 1. Parameterized constructor — acquires the resource
    explicit DynamicArray(size_t n) : size(n) {
        data = new int[n]();  // allocate and zero-initialize
        std::cout << "[DynArr] Constructed, size=" << size << "\n";
    }

    // 2. Destructor — releases the resource
    ~DynamicArray() {
        delete[] data;
        std::cout << "[DynArr] Destroyed, size=" << size << "\n";
    }

    // 3. Copy constructor — deep copy (each object gets its own data)
    DynamicArray(const DynamicArray& other) : size(other.size) {
        data = new int[size];
        for (size_t i = 0; i < size; i++) data[i] = other.data[i];
        std::cout << "[DynArr] Copy constructed, size=" << size << "\n";
    }

    // 4. Copy assignment operator
    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) return *this; // self-assignment check
        delete[] data;                    // release old resource
        size = other.size;
        data = new int[size];             // acquire new resource
        for (size_t i = 0; i < size; i++) data[i] = other.data[i];
        std::cout << "[DynArr] Copy assigned, size=" << size << "\n";
        return *this;
    }

    // 5. Move constructor — steal the resource (no allocation!)
    DynamicArray(DynamicArray&& other) noexcept
        : data(other.data), size(other.size) {
        other.data = nullptr; // leave the source in a valid but empty state
        other.size = 0;
        std::cout << "[DynArr] Move constructed, size=" << size << "\n";
    }

    // 6. Move assignment operator
    DynamicArray& operator=(DynamicArray&& other) noexcept {
        if (this == &other) return *this;
        delete[] data;           // release old resource
        data = other.data;       // steal
        size = other.size;
        other.data = nullptr;    // leave source empty
        other.size = 0;
        std::cout << "[DynArr] Move assigned, size=" << size << "\n";
        return *this;
    }

    // Utility
    void set(size_t i, int val) { if (i < size) data[i] = val; }
    int get(size_t i) const     { return (i < size) ? data[i] : -1; }
    size_t get_size() const     { return size; }

    void print() const {
        std::cout << "[";
        for (size_t i = 0; i < size; i++) {
            std::cout << data[i];
            if (i + 1 < size) std::cout << ", ";
        }
        std::cout << "]\n";
    }
};

// =============================================================
// EXAMPLE 3: RAII — Resource Acquisition Is Initialization
// =============================================================
// RAII: tie a resource's lifetime to an object's lifetime.
// When the object dies, the resource is automatically released.
// This makes resource management exception-safe.

class FileGuard {
public:
    std::FILE* file;
    std::string path;

    FileGuard(const std::string& path, const char* mode)
        : path(path) {
        file = std::fopen(path.c_str(), mode);
        if (file) std::cout << "[FileGuard] Opened: " << path << "\n";
        else       std::cout << "[FileGuard] Could not open: " << path << "\n";
    }

    ~FileGuard() {
        if (file) {
            std::fclose(file);
            std::cout << "[FileGuard] Closed: " << path << "\n";
        }
    }

    bool is_open() const { return file != nullptr; }

    // Non-copyable — a file handle should not be duplicated
    FileGuard(const FileGuard&) = delete;
    FileGuard& operator=(const FileGuard&) = delete;
};

// =============================================================
// EXAMPLE 4: DELEGATING CONSTRUCTORS (C++11)
// =============================================================
class Config {
public:
    std::string host;
    int port;
    bool debug;

    // Primary constructor with full parameters
    Config(const std::string& host, int port, bool debug)
        : host(host), port(port), debug(debug) {
        std::cout << "[Config] " << host << ":" << port
                  << (debug ? " [debug]" : "") << "\n";
    }

    // Delegating constructors — call the primary one with defaults
    Config() : Config("localhost", 8080, false) {}
    Config(const std::string& host) : Config(host, 8080, false) {}
    Config(const std::string& host, int port) : Config(host, port, false) {}
};

// =============================================================
// EXAMPLE 5: explicit keyword — prevents unintended implicit conversions
// =============================================================
class Meter {
public:
    double value;
    explicit Meter(double v) : value(v) {}
};

// Without 'explicit':
class MeterImplicit {
public:
    double value;
    MeterImplicit(double v) : value(v) {}
};

void print_meter(MeterImplicit m) { std::cout << m.value << "m\n"; }

// =============================================================
// MAIN
// =============================================================
int main() {

    // Person lifecycle
    std::cout << "=== PERSON LIFECYCLE ===\n";
    {   // inner scope
        Person p1;               // default constructor
        Person p2("Alice", 30);  // parameterized
        p1 = p2;                 // copy assignment (compiler-generated here)
        p1.greet();
    }   // both destructors called as scope ends
    std::cout << "(back in outer scope)\n";

    // DynamicArray — Rule of Five
    std::cout << "\n=== DYNAMIC ARRAY (RULE OF FIVE) ===\n";
    {
        DynamicArray a(3);
        a.set(0, 10); a.set(1, 20); a.set(2, 30);
        a.print(); // [10, 20, 30]

        // Copy constructor
        DynamicArray b = a;    // calls copy ctor — deep copy
        b.set(0, 99);
        a.print(); // [10, 20, 30] — unchanged (deep copy)
        b.print(); // [99, 20, 30]

        // Move constructor — transfers ownership, no allocation
        DynamicArray c = std::move(a); // a is now empty
        c.print(); // [10, 20, 30]
        std::cout << "a after move: size=" << a.get_size() << "\n"; // 0

        // Copy assignment
        DynamicArray d(2);
        d = b;  // copy assignment
        d.print(); // [99, 20]

        // Move assignment
        DynamicArray e(1);
        e = std::move(b); // b is now empty
        e.print();
    } // all destructors called here

    // RAII file guard
    std::cout << "\n=== RAII FILE GUARD ===\n";
    {
        FileGuard fg("/tmp/test_cpp_learning.txt", "w");
        if (fg.is_open()) {
            std::fputs("Hello from RAII!\n", fg.file);
            std::cout << "Wrote to file.\n";
        }
        // File is automatically closed when fg goes out of scope
    }

    // Delegating constructors
    std::cout << "\n=== DELEGATING CONSTRUCTORS ===\n";
    Config c1;                           // default
    Config c2("example.com");            // host only
    Config c3("prod.server.com", 443);   // host + port
    Config c4("debug.server.com", 9090, true); // full

    // explicit keyword demo
    std::cout << "\n=== EXPLICIT ===\n";
    // print_meter(5.0);  // would work if we used MeterImplicit implicitly
    // Meter m = 5.0;     // ERROR: explicit prevents this implicit conversion
    Meter m(5.0);          // OK: direct construction
    std::cout << "Meter: " << m.value << "\n";

    // With implicit (no 'explicit')
    print_meter(5.0);      // implicit conversion: double -> MeterImplicit
    // This can be surprising — 'explicit' prevents such accidents

    return 0;
}

// =============================================================
// RULE SUMMARY
// =============================================================
// Rule of Zero:  if your class uses only RAII types (string, vector,
//                unique_ptr) — define NO special members. Let the
//                compiler generate correct ones.
//
// Rule of Three: if you define destructor, copy ctor, or copy assign —
//                define ALL three.
//
// Rule of Five:  if you also want move semantics (performance) —
//                define all five: dtor, copy ctor, copy assign,
//                move ctor, move assign.
//
// RAII:          constructor acquires → destructor releases.
//                Makes code exception-safe and leak-free.
// =============================================================
