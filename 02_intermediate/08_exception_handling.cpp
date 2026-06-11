// =============================================================
// TOPIC: Exception Handling
// =============================================================
// What you will learn:
//   - try / catch / throw
//   - Standard exception hierarchy (std::exception)
//   - Throwing by value, catching by reference
//   - Creating custom exception classes
//   - noexcept — marking functions that never throw
//   - RAII and exceptions — why destructors must not throw
//   - Exception safety guarantees
//   - Re-throwing exceptions
//   - Function try blocks
//
// Compile:  g++ -std=c++17 08_exception_handling.cpp -o except
// Run:      ./except
// =============================================================

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>    // standard exceptions
#include <limits>
#include <fstream>

// =============================================================
// STANDARD EXCEPTION HIERARCHY
// =============================================================
// std::exception
// ├── std::logic_error      (programming errors detectable at compile-time analysis)
// │   ├── std::invalid_argument
// │   ├── std::domain_error
// │   ├── std::length_error
// │   └── std::out_of_range
// └── std::runtime_error    (errors only detectable at runtime)
//     ├── std::range_error
//     ├── std::overflow_error
//     ├── std::underflow_error
//     └── std::system_error

// =============================================================
// BASIC TRY / CATCH
// =============================================================
void demo_basic() {
    std::cout << "=== BASIC TRY/CATCH ===\n";

    // A try block wraps code that might throw
    try {
        std::cout << "Trying division...\n";
        int divisor = 0;
        if (divisor == 0) {
            throw std::invalid_argument("Division by zero");
        }
        int result = 10 / divisor;
        std::cout << "Result: " << result << "\n"; // never reached
    }
    catch (const std::invalid_argument& e) {
        // Catch by const reference — never catch by value (slices the object)
        std::cout << "Caught invalid_argument: " << e.what() << "\n";
    }

    std::cout << "Execution continues after the try-catch block.\n";
}

// =============================================================
// MULTIPLE CATCH BLOCKS — most specific first
// =============================================================
void demo_multiple_catches(int n) {
    try {
        if (n == 0) throw std::invalid_argument("zero not allowed");
        if (n < 0)  throw std::range_error("negative number");
        if (n > 100) throw std::overflow_error("too large");

        std::cout << "n=" << n << " is valid\n";
    }
    catch (const std::invalid_argument& e) {
        std::cout << "[invalid_argument] " << e.what() << "\n";
    }
    catch (const std::range_error& e) {
        std::cout << "[range_error] " << e.what() << "\n";
    }
    catch (const std::overflow_error& e) {
        std::cout << "[overflow_error] " << e.what() << "\n";
    }
    catch (const std::exception& e) {
        // Catch-all for any std::exception — catches base class
        std::cout << "[std::exception] " << e.what() << "\n";
    }
    catch (...) {
        // Catch anything (even non-exception throws)
        std::cout << "[unknown exception]\n";
    }
}

// =============================================================
// CUSTOM EXCEPTION CLASSES
// =============================================================
// Derive from std::exception or one of its subclasses.

class DatabaseException : public std::runtime_error {
public:
    int error_code;

    DatabaseException(const std::string& msg, int code)
        : std::runtime_error(msg), error_code(code) {}
};

class ConnectionException : public DatabaseException {
public:
    std::string host;

    ConnectionException(const std::string& host, int code)
        : DatabaseException("Cannot connect to " + host, code), host(host) {}
};

class QueryException : public DatabaseException {
public:
    std::string query;

    QueryException(const std::string& q, int code)
        : DatabaseException("Query failed: " + q, code), query(q) {}
};

void simulate_db_operation(int mode) {
    if (mode == 1) throw ConnectionException("db.example.com", 503);
    if (mode == 2) throw QueryException("SELECT * FROM nonexistent", 1045);
    if (mode == 3) throw DatabaseException("Unknown DB error", 500);
    std::cout << "DB operation succeeded (mode=" << mode << ")\n";
}

void demo_custom_exceptions() {
    std::cout << "\n=== CUSTOM EXCEPTIONS ===\n";
    for (int mode = 0; mode <= 3; mode++) {
        try {
            simulate_db_operation(mode);
        }
        catch (const ConnectionException& e) {
            std::cout << "Connection error [code " << e.error_code << "]: "
                      << e.what() << " (host: " << e.host << ")\n";
        }
        catch (const QueryException& e) {
            std::cout << "Query error [code " << e.error_code << "]: "
                      << e.what() << "\n";
        }
        catch (const DatabaseException& e) {
            // Catches DatabaseException and any subclass not already caught
            std::cout << "DB error [code " << e.error_code << "]: "
                      << e.what() << "\n";
        }
    }
}

// =============================================================
// RETHROWING EXCEPTIONS
// =============================================================
void demo_rethrow() {
    std::cout << "\n=== RETHROWING ===\n";

    auto process = [](int x) {
        try {
            if (x < 0) throw std::invalid_argument("negative x");
            std::cout << "Processing " << x << "\n";
        }
        catch (const std::exception& e) {
            std::cout << "Logging: caught '" << e.what() << "', rethrowing\n";
            throw; // rethrow the SAME exception (keeps original type)
        }
    };

    try {
        process(5);  // ok
        process(-1); // throws
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Outer catch: " << e.what() << "\n";
    }
}

// =============================================================
// RAII + EXCEPTIONS — resource cleanup is automatic
// =============================================================
class FileWrapper {
public:
    std::string name;
    std::ofstream file;

    FileWrapper(const std::string& path) : name(path), file(path) {
        if (!file.is_open()) throw std::runtime_error("Cannot open: " + path);
        std::cout << "[FileWrapper] Opened: " << path << "\n";
    }

    ~FileWrapper() {
        if (file.is_open()) {
            file.close();
            std::cout << "[FileWrapper] Closed: " << name << "\n";
        }
    }

    void write(const std::string& data) { file << data; }
};

void demo_raii_with_exceptions() {
    std::cout << "\n=== RAII WITH EXCEPTIONS ===\n";

    try {
        FileWrapper fw("/tmp/raii_test.txt");
        fw.write("RAII ensures cleanup.\n");
        throw std::runtime_error("Simulated error mid-operation");
        // Even though we throw here, ~FileWrapper() WILL be called
        // The file is closed automatically — no leak!
    }
    catch (const std::runtime_error& e) {
        std::cout << "Caught: " << e.what() << "\n";
        std::cout << "File was already closed by ~FileWrapper\n";
    }
}

// =============================================================
// noexcept — tells the compiler this function never throws
// =============================================================
// Benefits: allows compiler optimizations; helps in move operations.
// If a noexcept function DOES throw, std::terminate() is called.

int safe_divide(int a, int b) noexcept(false) { // may throw
    if (b == 0) throw std::invalid_argument("divide by zero");
    return a / b;
}

void swap_noexcept(int& a, int& b) noexcept { // guaranteed not to throw
    int tmp = a;
    a = b;
    b = tmp;
}

// Check if an expression is noexcept at compile time
void demo_noexcept() {
    std::cout << "\n=== NOEXCEPT ===\n";
    std::cout << "safe_divide is noexcept: "
              << std::boolalpha << noexcept(safe_divide(1,2)) << "\n";
    std::cout << "swap_noexcept is noexcept: "
              << noexcept(swap_noexcept(*(int*)0, *(int*)0)) << "\n";

    try {
        int r = safe_divide(10, 2);
        std::cout << "10/2 = " << r << "\n";
        safe_divide(10, 0); // throws
    }
    catch (const std::exception& e) {
        std::cout << "Caught: " << e.what() << "\n";
    }
}

// =============================================================
// EXCEPTION SAFETY GUARANTEES
// =============================================================
// No-throw guarantee:    operation never throws (noexcept)
// Strong guarantee:      if it throws, state is unchanged (rollback)
// Basic guarantee:       if it throws, no resource leaks, valid state
//                        (but state may have changed)
// No guarantee:          may throw and leave things in an invalid state

// Example: strong guarantee via copy-and-swap
class SafeContainer {
    std::vector<int> data;
public:
    void set_data(std::vector<int> new_data) {
        // If the assignment throws, 'data' is unchanged (strong guarantee)
        data = std::move(new_data); // move is noexcept for vector
        // Because we take new_data by value, the copy happens at call site.
        // If that copy throws, 'data' was never touched.
    }

    void print() const {
        for (int x : data) std::cout << x << " ";
        std::cout << "\n";
    }
};

// =============================================================
// MAIN
// =============================================================
int main() {
    demo_basic();

    std::cout << "\n=== MULTIPLE CATCHES ===\n";
    demo_multiple_catches(5);
    demo_multiple_catches(0);
    demo_multiple_catches(-5);
    demo_multiple_catches(200);

    demo_custom_exceptions();
    demo_rethrow();
    demo_raii_with_exceptions();
    demo_noexcept();

    // std::vector::at() throws std::out_of_range
    std::cout << "\n=== STL EXCEPTIONS ===\n";
    std::vector<int> v = {1, 2, 3};
    try {
        std::cout << v.at(10) << "\n"; // throws
    }
    catch (const std::out_of_range& e) {
        std::cout << "out_of_range: " << e.what() << "\n";
    }

    // std::stoi throws std::invalid_argument
    try {
        int x = std::stoi("not_a_number");
        (void)x;
    }
    catch (const std::invalid_argument& e) {
        std::cout << "stoi failed: " << e.what() << "\n";
    }

    return 0;
}

// =============================================================
// RULES
// =============================================================
// Throw by VALUE,        catch by CONST REFERENCE.
// Catch most-specific exceptions FIRST.
// Never throw from a destructor (use noexcept on dtors).
// Use RAII — objects clean up in destructors, even when throwing.
// Prefer standard exception types; subclass them for domain errors.
// Use noexcept on functions you know won't throw (enables optimizations,
//   especially for move operations and swap).
// =============================================================
