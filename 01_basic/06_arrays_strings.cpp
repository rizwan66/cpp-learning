// =============================================================
// TOPIC: Arrays & Strings
// =============================================================
// What you will learn:
//   - C-style arrays (fixed-size, stack-allocated)
//   - std::array (safer fixed-size array)
//   - std::vector (dynamic array — most commonly used)
//   - Multidimensional arrays
//   - C-style strings (char arrays)
//   - std::string — the modern way to handle text
//   - Common string operations
//
// Compile:  g++ -std=c++17 06_arrays_strings.cpp -o arrays
// Run:      ./arrays
// =============================================================

#include <iostream>
#include <string>
#include <array>    // std::array
#include <vector>   // std::vector
#include <algorithm> // std::sort, std::reverse, std::find
#include <sstream>  // std::stringstream

int main() {

    // ----------------------------------------------------------
    // 1. C-STYLE ARRAYS
    // ----------------------------------------------------------
    // Fixed size, allocated on the stack
    // Size MUST be a compile-time constant
    std::cout << "=== C-STYLE ARRAYS ===\n";

    int scores[5] = {95, 87, 72, 88, 91}; // size 5, fully initialized

    // Accessing elements: 0-indexed
    std::cout << "First:  " << scores[0] << "\n"; // 95
    std::cout << "Last:   " << scores[4] << "\n"; // 91

    // Partial initialization: remaining elements become 0
    int zeros[5] = {1, 2}; // {1, 2, 0, 0, 0}
    int all_zero[5] = {};   // {0, 0, 0, 0, 0}

    // Iterating
    int sum = 0;
    for (int i = 0; i < 5; i++) {
        sum += scores[i];
    }
    std::cout << "Sum: " << sum << ", Avg: " << sum / 5.0 << "\n";

    // Danger: no bounds checking! scores[10] is undefined behavior.

    // Size of a C array (only works in the same scope it was declared)
    int len = sizeof(scores) / sizeof(scores[0]);
    std::cout << "Length: " << len << "\n";

    // ----------------------------------------------------------
    // 2. std::array — SAFER FIXED ARRAY (C++11)
    // ----------------------------------------------------------
    std::cout << "\n=== std::array ===\n";

    std::array<int, 5> arr = {10, 20, 30, 40, 50};

    std::cout << "Size: " << arr.size() << "\n";      // always available
    std::cout << "Front: " << arr.front() << "\n";    // first element
    std::cout << "Back: "  << arr.back()  << "\n";    // last element

    // at() does bounds checking (throws std::out_of_range on bad index)
    std::cout << "arr.at(2) = " << arr.at(2) << "\n"; // safe access

    // Range-based for
    for (const auto& val : arr) std::cout << val << " ";
    std::cout << "\n";

    // Sort
    std::array<int, 5> unsorted = {5, 2, 8, 1, 9};
    std::sort(unsorted.begin(), unsorted.end());
    for (int v : unsorted) std::cout << v << " ";
    std::cout << "(sorted)\n";

    // ----------------------------------------------------------
    // 3. std::vector — DYNAMIC ARRAY (most commonly used)
    // ----------------------------------------------------------
    std::cout << "\n=== std::vector ===\n";

    // Grows as needed — no fixed size required
    std::vector<int> nums;

    // Adding elements
    nums.push_back(10);
    nums.push_back(20);
    nums.push_back(30);
    nums.push_back(40);
    std::cout << "Size: " << nums.size() << "\n"; // 4

    // Removing last element
    nums.pop_back();
    std::cout << "After pop_back: size = " << nums.size() << "\n"; // 3

    // Initialize with values
    std::vector<int> primes = {2, 3, 5, 7, 11, 13};

    // Insert at a position
    primes.insert(primes.begin() + 2, 999); // insert 999 at index 2
    for (int v : primes) std::cout << v << " ";
    std::cout << "\n";

    // Erase by position
    primes.erase(primes.begin() + 2); // removes the 999
    for (int v : primes) std::cout << v << " ";
    std::cout << "(restored)\n";

    // Check if empty
    std::vector<int> empty_vec;
    std::cout << "empty_vec is empty: " << std::boolalpha << empty_vec.empty() << "\n";

    // Find element
    auto it = std::find(primes.begin(), primes.end(), 7);
    if (it != primes.end()) {
        std::cout << "Found 7 at index: " << (it - primes.begin()) << "\n";
    }

    // Sort and reverse
    std::vector<int> v = {5, 3, 8, 1, 9, 2};
    std::sort(v.begin(), v.end());          // ascending
    for (int x : v) std::cout << x << " ";
    std::cout << "(sorted)\n";

    std::reverse(v.begin(), v.end());       // reverse to descending
    for (int x : v) std::cout << x << " ";
    std::cout << "(reversed)\n";

    // ----------------------------------------------------------
    // 4. MULTIDIMENSIONAL ARRAYS
    // ----------------------------------------------------------
    std::cout << "\n=== 2D ARRAYS ===\n";

    // C-style 2D array
    int matrix[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    std::cout << "Matrix:\n";
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            std::cout << matrix[row][col] << " ";
        }
        std::cout << "\n";
    }

    // vector of vectors (dynamic 2D)
    std::vector<std::vector<int>> dyn_matrix = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    // Access element at row 1, col 2
    std::cout << "dyn_matrix[1][2] = " << dyn_matrix[1][2] << "\n"; // 6

    // ----------------------------------------------------------
    // 5. C-STYLE STRINGS (char arrays) — know them, avoid them
    // ----------------------------------------------------------
    std::cout << "\n=== C-STYLE STRINGS (char[]) ===\n";

    char greeting[] = "Hello"; // null-terminated: {'H','e','l','l','o','\0'}
    std::cout << greeting << "\n";
    std::cout << "Length: " << strlen(greeting) << "\n"; // 5 (excludes null terminator)

    // Dangerous: no bounds checking, manual memory management
    // Prefer std::string in modern C++. Know char[] to read legacy code.

    // ----------------------------------------------------------
    // 6. std::string — THE MODERN WAY
    // ----------------------------------------------------------
    std::cout << "\n=== std::string ===\n";

    std::string s1 = "Hello";
    std::string s2 = "World";

    // Concatenation
    std::string s3 = s1 + ", " + s2 + "!";
    std::cout << s3 << "\n"; // Hello, World!

    // Length / size
    std::cout << "Length: " << s3.length() << "\n"; // same as .size()

    // Access characters
    std::cout << "First: " << s3[0] << "\n";    // H
    std::cout << "Last:  " << s3.back() << "\n"; // !

    // Substring: substr(start_index, length)
    std::cout << "Substr(0,5): " << s3.substr(0, 5) << "\n"; // Hello

    // Find: returns index, or std::string::npos if not found
    size_t pos = s3.find("World");
    if (pos != std::string::npos) {
        std::cout << "'World' found at index: " << pos << "\n"; // 7
    }

    // Replace
    std::string s4 = s3;
    s4.replace(s4.find("World"), 5, "C++");
    std::cout << "After replace: " << s4 << "\n"; // Hello, C++!

    // Erase
    std::string s5 = "Hello, World!";
    s5.erase(5, 7); // erase 7 chars starting at index 5
    std::cout << "After erase: " << s5 << "\n"; // Hello!

    // Insert
    s5.insert(5, " there");
    std::cout << "After insert: " << s5 << "\n"; // Hello there!

    // Compare: returns 0 if equal
    std::cout << "s1 == s2: " << std::boolalpha << (s1 == s2) << "\n";
    std::cout << "s1 == \"Hello\": " << (s1 == "Hello") << "\n";

    // Uppercase / lowercase (manual — or use transform)
    std::string lower = "hello world";
    for (char& c : lower) c = toupper(c);
    std::cout << "Uppercase: " << lower << "\n";

    // String to number and number to string
    std::string num_str = "42";
    int num = std::stoi(num_str);     // string to int
    double fnum = std::stod("3.14"); // string to double
    std::string back = std::to_string(num);
    std::cout << "stoi: " << num << ", stod: " << fnum << ", to_string: " << back << "\n";

    // Split a string (using stringstream)
    std::cout << "\nSplit by space: ";
    std::string sentence = "one two three four";
    std::stringstream ss(sentence);
    std::string word;
    while (ss >> word) {
        std::cout << "[" << word << "] ";
    }
    std::cout << "\n";

    // Check if string starts/ends with a substring (C++20, or manual)
    std::string filename = "report.csv";
    bool is_csv = (filename.size() >= 4 &&
                   filename.substr(filename.size() - 4) == ".csv");
    std::cout << filename << " is CSV: " << is_csv << "\n";

    return 0;
}

// =============================================================
// WHEN TO USE WHICH
// =============================================================
// C-style char[]    → reading legacy code, interop with C APIs
// C-style int[]     → avoid; prefer std::array or std::vector
// std::array<T,N>   → fixed size known at compile time, stack allocated
// std::vector<T>    → dynamic size, most general-purpose container
// std::string       → all text manipulation (never char[] for new code)
// =============================================================
