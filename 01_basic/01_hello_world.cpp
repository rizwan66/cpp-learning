// =============================================================
// TOPIC: Hello World — Your First C++ Program
// =============================================================
// What you will learn:
//   - How a C++ program is structured
//   - What #include does
//   - The main() function — every program starts here
//   - std::cout for printing output
//   - How to compile and run
//
// Compile:  g++ -std=c++17 01_hello_world.cpp -o hello
// Run:      ./hello
// =============================================================

#include <iostream>   // Includes the Input/Output Stream library
                      // Without this, std::cout doesn't exist

// main() is the entry point — execution always begins here.
// It returns int: 0 means success, non-zero means error.
int main() {
    // std::cout  = standard character output (the terminal)
    // <<         = stream insertion operator (sends data to the stream)
    // std::endl  = end-of-line + flush the buffer (or use '\n' which is faster)
    std::cout << "Hello, World!" << std::endl;

    // You can chain multiple << together
    std::cout << "Welcome to " << "C++ Learning!" << '\n';

    // Printing numbers works the same way
    std::cout << "The answer is: " << 42 << '\n';

    // The 'using namespace std;' shortcut (you'll see this often)
    // avoids writing std:: everywhere. We avoid it here intentionally
    // because it can cause name conflicts in large programs.

    return 0; // Signal to the OS that the program finished successfully
}

// =============================================================
// KEY CONCEPTS
// =============================================================
// #include <header>   — pastes the contents of a standard library header
// int main()          — mandatory entry point, returns int
// std::cout           — writes to standard output
// <<                  — feeds a value into the output stream
// std::endl / '\n'    — newline character ('\n' preferred for performance)
// return 0            — exit code 0 = success
// =============================================================
