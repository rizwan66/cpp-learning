// =============================================================
// TOPIC: Operators
// =============================================================
// What you will learn:
//   - Arithmetic operators: + - * / %
//   - Relational (comparison) operators: == != < > <= >=
//   - Logical operators: && || !
//   - Bitwise operators: & | ^ ~ << >>
//   - Assignment operators: = += -= *= /= %=
//   - Increment/decrement: ++ --
//   - Ternary operator: condition ? a : b
//   - Operator precedence
//
// Compile:  g++ -std=c++17 03_operators.cpp -o ops
// Run:      ./ops
// =============================================================

#include <iostream>

int main() {

    // ----------------------------------------------------------
    // 1. ARITHMETIC OPERATORS
    // ----------------------------------------------------------
    int a = 17, b = 5;

    std::cout << "=== ARITHMETIC ===\n";
    std::cout << a << " + " << b << " = " << (a + b) << "\n"; // 22
    std::cout << a << " - " << b << " = " << (a - b) << "\n"; // 12
    std::cout << a << " * " << b << " = " << (a * b) << "\n"; // 85
    std::cout << a << " / " << b << " = " << (a / b) << "\n"; // 3  (integer division: truncates)
    std::cout << a << " % " << b << " = " << (a % b) << "\n"; // 2  (modulo: remainder)

    // Integer division vs float division
    double x = 17.0, y = 5.0;
    std::cout << x << " / " << y << " = " << (x / y) << "\n"; // 3.4

    // ----------------------------------------------------------
    // 2. RELATIONAL (COMPARISON) OPERATORS — return bool
    // ----------------------------------------------------------
    std::cout << "\n=== RELATIONAL ===\n";
    std::cout << std::boolalpha; // print true/false instead of 1/0
    std::cout << "5 == 5: " << (5 == 5) << "\n"; // true
    std::cout << "5 != 3: " << (5 != 3) << "\n"; // true
    std::cout << "5 >  3: " << (5 >  3) << "\n"; // true
    std::cout << "5 <  3: " << (5 <  3) << "\n"; // false
    std::cout << "5 >= 5: " << (5 >= 5) << "\n"; // true
    std::cout << "5 <= 4: " << (5 <= 4) << "\n"; // false

    // COMMON MISTAKE: assignment vs comparison
    int n = 10;
    // if (n = 5)  ← assigns 5 to n, always true! Use == for comparison
    if (n == 10) std::cout << "n is 10 (correct comparison)\n";

    // ----------------------------------------------------------
    // 3. LOGICAL OPERATORS — combine boolean expressions
    // ----------------------------------------------------------
    bool raining = true;
    bool cloudy  = false;

    std::cout << "\n=== LOGICAL ===\n";
    // && (AND): true only if BOTH are true
    std::cout << "raining && cloudy: " << (raining && cloudy) << "\n"; // false
    // || (OR):  true if AT LEAST ONE is true
    std::cout << "raining || cloudy: " << (raining || cloudy) << "\n"; // true
    // ! (NOT):  flips the value
    std::cout << "!raining:          " << (!raining) << "\n";           // false

    // Short-circuit evaluation: && stops at first false, || stops at first true
    // This is important when the second condition has a side effect
    int count = 0;
    bool check = false && (++count > 0); // count is NOT incremented (short-circuit)
    std::cout << "count after short-circuit &&: " << count << " (stayed 0)\n";

    // ----------------------------------------------------------
    // 4. BITWISE OPERATORS — work on individual bits
    // ----------------------------------------------------------
    unsigned int p = 0b00001100; // binary literal (C++14): decimal 12
    unsigned int q = 0b00001010; // decimal 10

    std::cout << "\n=== BITWISE ===\n";
    std::cout << "p = 12 (0b00001100)\n";
    std::cout << "q = 10 (0b00001010)\n";
    std::cout << "p & q  = " << (p & q)  << "  (AND: both bits must be 1)\n"; // 8
    std::cout << "p | q  = " << (p | q)  << "  (OR:  at least one bit is 1)\n"; // 14
    std::cout << "p ^ q  = " << (p ^ q)  << "  (XOR: bits differ)\n";          // 6
    std::cout << "~p     = " << (~p)     << " (NOT: flip all bits)\n";
    std::cout << "p << 1 = " << (p << 1) << " (left shift = multiply by 2)\n"; // 24
    std::cout << "p >> 1 = " << (p >> 1) << "  (right shift = divide by 2)\n"; // 6

    // Common bitwise use: checking and setting flags
    unsigned int flags = 0;
    unsigned int READ_FLAG  = 1 << 0; // 0b001
    unsigned int WRITE_FLAG = 1 << 1; // 0b010
    unsigned int EXEC_FLAG  = 1 << 2; // 0b100

    flags |= READ_FLAG;  // set the READ bit
    flags |= EXEC_FLAG;  // set the EXEC bit

    std::cout << "\nFlags: " << flags << "\n";
    std::cout << "Can read?  " << ((flags & READ_FLAG)  != 0) << "\n"; // true
    std::cout << "Can write? " << ((flags & WRITE_FLAG) != 0) << "\n"; // false
    std::cout << "Can exec?  " << ((flags & EXEC_FLAG)  != 0) << "\n"; // true

    flags &= ~READ_FLAG; // clear the READ bit
    std::cout << "After clearing READ — can read? " << ((flags & READ_FLAG) != 0) << "\n";

    // ----------------------------------------------------------
    // 5. ASSIGNMENT OPERATORS
    // ----------------------------------------------------------
    int v = 10;
    std::cout << "\n=== ASSIGNMENT ===\n";
    std::cout << "v = " << v << "\n";
    v += 5;  std::cout << "v += 5  -> " << v << "\n"; // 15
    v -= 3;  std::cout << "v -= 3  -> " << v << "\n"; // 12
    v *= 2;  std::cout << "v *= 2  -> " << v << "\n"; // 24
    v /= 4;  std::cout << "v /= 4  -> " << v << "\n"; // 6
    v %= 4;  std::cout << "v %= 4  -> " << v << "\n"; // 2

    // ----------------------------------------------------------
    // 6. INCREMENT & DECREMENT
    // ----------------------------------------------------------
    int i = 5;
    std::cout << "\n=== INCREMENT/DECREMENT ===\n";

    // Prefix: increment THEN use the value
    std::cout << "++i = " << ++i << "\n"; // prints 6, i is now 6

    // Postfix: use the value THEN increment
    std::cout << "i++ = " << i++ << "\n"; // prints 6, i becomes 7
    std::cout << "i is now: " << i << "\n"; // 7

    // Same for decrement --
    std::cout << "--i = " << --i << "\n"; // 6
    std::cout << "i-- = " << i-- << "\n"; // 6, then i becomes 5
    std::cout << "i is now: " << i << "\n"; // 5

    // ----------------------------------------------------------
    // 7. TERNARY OPERATOR — compact if/else
    // ----------------------------------------------------------
    int temperature = 22;
    std::string weather = (temperature > 30) ? "Hot" : "Comfortable";
    std::cout << "\n=== TERNARY ===\n";
    std::cout << "Weather at " << temperature << "°C: " << weather << "\n";

    int bigger = (a > b) ? a : b;
    std::cout << "Max of " << a << " and " << b << ": " << bigger << "\n";

    // ----------------------------------------------------------
    // 8. OPERATOR PRECEDENCE — order of evaluation
    // ----------------------------------------------------------
    // Higher precedence = evaluated first, like math's * before +
    std::cout << "\n=== PRECEDENCE ===\n";
    int result1 = 2 + 3 * 4;        // 14  (not 20! * before +)
    int result2 = (2 + 3) * 4;      // 20  (parentheses override)
    int result3 = 10 - 2 - 1;       // 7   (left-to-right for same level)
    bool result4 = true || false && false; // true (&& has higher precedence than ||)

    std::cout << "2 + 3 * 4        = " << result1 << "\n";
    std::cout << "(2 + 3) * 4      = " << result2 << "\n";
    std::cout << "10 - 2 - 1       = " << result3 << "\n";
    std::cout << "true || false && false = " << result4 << "\n";

    // When in doubt, use parentheses for clarity!

    return 0;
}

// =============================================================
// PRECEDENCE TABLE (high to low, simplified)
// =============================================================
// ()  []  ->  .          (grouping, subscript, member access)
// ++  --  !  ~  (type)   (unary, prefix)
// *  /  %                (multiplication group)
// +  -                   (addition group)
// <<  >>                 (bitwise shift)
// <  <=  >  >=           (relational)
// ==  !=                 (equality)
// &                      (bitwise AND)
// ^                      (bitwise XOR)
// |                      (bitwise OR)
// &&                     (logical AND)
// ||                     (logical OR)
// ?:                     (ternary)
// =  +=  -=  ...         (assignment, right-to-left)
// =============================================================
