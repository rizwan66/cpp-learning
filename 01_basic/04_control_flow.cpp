// =============================================================
// TOPIC: Control Flow
// =============================================================
// What you will learn:
//   - if / else if / else
//   - switch / case
//   - for loop
//   - while loop
//   - do-while loop
//   - Range-based for (C++11)
//   - break, continue, goto (and why to avoid goto)
//   - Nested loops and loop patterns
//
// Compile:  g++ -std=c++17 04_control_flow.cpp -o flow
// Run:      ./flow
// =============================================================

#include <iostream>
#include <string>
#include <vector>

int main() {

    // ----------------------------------------------------------
    // 1. IF / ELSE IF / ELSE
    // ----------------------------------------------------------
    std::cout << "=== IF / ELSE ===\n";

    int score = 75;

    if (score >= 90) {
        std::cout << "Grade: A\n";
    } else if (score >= 80) {
        std::cout << "Grade: B\n";
    } else if (score >= 70) {
        std::cout << "Grade: C\n";
    } else if (score >= 60) {
        std::cout << "Grade: D\n";
    } else {
        std::cout << "Grade: F\n";
    }
    // Output: Grade: C

    // Single-statement if (no braces needed, but braces are safer)
    int x = 10;
    if (x > 0) std::cout << "x is positive\n";

    // Nested if
    bool has_ticket = true;
    int age = 17;
    if (has_ticket) {
        if (age >= 18) {
            std::cout << "Entry: allowed\n";
        } else {
            std::cout << "Entry: denied (underage)\n";
        }
    }

    // ----------------------------------------------------------
    // 2. SWITCH / CASE
    // ----------------------------------------------------------
    // Better than chained if/else when comparing one variable to many constants
    std::cout << "\n=== SWITCH ===\n";

    int day = 3;
    switch (day) {
        case 1:
            std::cout << "Monday\n";
            break;    // break exits the switch — ALWAYS include unless fallthrough is intentional
        case 2:
            std::cout << "Tuesday\n";
            break;
        case 3:
            std::cout << "Wednesday\n";
            break;
        case 4:
            std::cout << "Thursday\n";
            break;
        case 5:
            std::cout << "Friday\n";
            break;
        case 6:
        case 7:
            // Intentional fallthrough: both 6 and 7 hit this
            std::cout << "Weekend!\n";
            break;
        default:
            std::cout << "Invalid day\n";
    }

    // switch works with int, char, and enums — NOT with strings
    char grade_char = 'B';
    switch (grade_char) {
        case 'A': std::cout << "Excellent\n"; break;
        case 'B': std::cout << "Good\n";      break;
        case 'C': std::cout << "Average\n";   break;
        default:  std::cout << "Below average\n";
    }

    // ----------------------------------------------------------
    // 3. FOR LOOP — use when you know the number of iterations
    // ----------------------------------------------------------
    std::cout << "\n=== FOR LOOP ===\n";

    // Syntax: for (init; condition; update)
    for (int i = 0; i < 5; i++) {
        std::cout << i << " ";
    }
    std::cout << "\n"; // 0 1 2 3 4

    // Count down
    for (int i = 5; i > 0; i--) {
        std::cout << i << " ";
    }
    std::cout << "\n"; // 5 4 3 2 1

    // Step by 2
    for (int i = 0; i <= 10; i += 2) {
        std::cout << i << " ";
    }
    std::cout << "\n"; // 0 2 4 6 8 10

    // Nested for — building a multiplication table
    std::cout << "Multiplication table (3x3):\n";
    for (int row = 1; row <= 3; row++) {
        for (int col = 1; col <= 3; col++) {
            std::cout << row * col << "\t";
        }
        std::cout << "\n";
    }

    // ----------------------------------------------------------
    // 4. WHILE LOOP — use when the stop condition isn't known upfront
    // ----------------------------------------------------------
    std::cout << "\n=== WHILE LOOP ===\n";

    int countdown = 5;
    while (countdown > 0) {
        std::cout << countdown << " ";
        countdown--;
    }
    std::cout << "Liftoff!\n";

    // Reading until a sentinel value (common pattern)
    // (simulated here with a counter instead of actual input)
    int sum = 0;
    int numbers[] = {3, 7, -1, 5, -1}; // -1 is the sentinel
    int idx = 0;
    while (numbers[idx] != -1) {
        sum += numbers[idx];
        idx++;
    }
    std::cout << "Sum (until -1): " << sum << "\n"; // 10

    // ----------------------------------------------------------
    // 5. DO-WHILE LOOP — executes the body at least once
    // ----------------------------------------------------------
    std::cout << "\n=== DO-WHILE LOOP ===\n";

    // The body runs first, then checks the condition
    int attempt = 1;
    do {
        std::cout << "Attempt #" << attempt << "\n";
        attempt++;
    } while (attempt <= 3);
    // Even if attempt started at 10, it would still print once

    // ----------------------------------------------------------
    // 6. RANGE-BASED FOR (C++11) — clean iteration over collections
    // ----------------------------------------------------------
    std::cout << "\n=== RANGE-BASED FOR ===\n";

    int arr[] = {10, 20, 30, 40, 50};

    // Read-only: 'element' is a copy
    for (int element : arr) {
        std::cout << element << " ";
    }
    std::cout << "\n";

    // Use 'const auto&' for efficiency (no copy) and safety (no modification)
    std::vector<std::string> fruits = {"apple", "banana", "cherry"};
    for (const auto& fruit : fruits) {
        std::cout << fruit << " ";
    }
    std::cout << "\n";

    // Use 'auto&' (without const) to modify elements in place
    std::vector<int> nums = {1, 2, 3, 4, 5};
    for (auto& n : nums) {
        n *= 2; // doubles each element
    }
    for (const auto& n : nums) {
        std::cout << n << " "; // 2 4 6 8 10
    }
    std::cout << "\n";

    // ----------------------------------------------------------
    // 7. BREAK AND CONTINUE
    // ----------------------------------------------------------
    std::cout << "\n=== BREAK & CONTINUE ===\n";

    // break: exits the loop immediately
    for (int i = 0; i < 10; i++) {
        if (i == 5) break; // stops when i reaches 5
        std::cout << i << " ";
    }
    std::cout << "(stopped at 5)\n"; // 0 1 2 3 4

    // continue: skips the rest of this iteration, goes to next
    for (int i = 0; i < 10; i++) {
        if (i % 2 == 0) continue; // skip even numbers
        std::cout << i << " ";
    }
    std::cout << "(odd numbers only)\n"; // 1 3 5 7 9

    // break inside nested loops only exits the INNERMOST loop
    std::cout << "Nested break demo:\n";
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (j == 1) break; // exits inner loop, outer continues
            std::cout << "(" << i << "," << j << ") ";
        }
    }
    std::cout << "\n";

    // ----------------------------------------------------------
    // 8. LOOP PATTERNS — practical examples
    // ----------------------------------------------------------
    std::cout << "\n=== PATTERNS ===\n";

    // Pattern: print a triangle
    for (int row = 1; row <= 4; row++) {
        for (int star = 0; star < row; star++) {
            std::cout << "* ";
        }
        std::cout << "\n";
    }

    // Pattern: find first element matching condition
    std::vector<int> data = {4, 7, 2, 9, 1, 5};
    int target = 9;
    bool found = false;
    int found_at = -1;
    for (int i = 0; i < static_cast<int>(data.size()); i++) {
        if (data[i] == target) {
            found = true;
            found_at = i;
            break;
        }
    }
    if (found) std::cout << "Found " << target << " at index " << found_at << "\n";
    else        std::cout << target << " not found\n";

    // Pattern: accumulate
    int total = 0;
    for (const auto& val : data) total += val;
    std::cout << "Sum of data: " << total << "\n";

    return 0;
}

// =============================================================
// CHOOSING THE RIGHT LOOP
// =============================================================
// for           → you know the count upfront (iterate 0..n-1)
// while         → you check a condition before each iteration
// do-while      → must run at least once (e.g., menu-driven programs)
// range-for     → iterate all elements of a collection (cleanest)
//
// CHOOSING if vs switch
// if/else if    → complex conditions, ranges, non-integer types
// switch        → one variable vs many constant integer/char values
// =============================================================
