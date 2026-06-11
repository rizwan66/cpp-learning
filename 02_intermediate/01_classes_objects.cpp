// =============================================================
// TOPIC: Classes & Objects — Object-Oriented Programming
// =============================================================
// What you will learn:
//   - What a class is: data + behavior bundled together
//   - Access modifiers: public, private, protected
//   - Member variables (fields) and member functions (methods)
//   - Encapsulation: hiding data, exposing an interface
//   - Getters and setters
//   - The 'this' pointer
//   - Static members: shared across all instances
//   - Structs vs classes
//
// Compile:  g++ -std=c++17 01_classes_objects.cpp -o classes
// Run:      ./classes
// =============================================================

#include <iostream>
#include <string>
#include <vector>

// =============================================================
// CLASS DEFINITION
// =============================================================
// A class is a blueprint. Objects are instances of that blueprint.

class BankAccount {
// private: accessible only within this class (DEFAULT for class)
private:
    std::string owner;   // member variable (field)
    double balance;
    int account_number;
    static int next_account_number; // shared across ALL instances

// public: accessible from anywhere
public:
    // Constructor — called when an object is created
    BankAccount(const std::string& owner_name, double initial_balance) {
        owner = owner_name;
        balance = initial_balance;
        account_number = next_account_number++; // assign unique account number
        std::cout << "Account #" << account_number << " created for " << owner << "\n";
    }

    // Member functions (methods)
    void deposit(double amount) {
        if (amount <= 0) {
            std::cout << "Deposit amount must be positive.\n";
            return;
        }
        balance += amount;
        std::cout << "Deposited $" << amount << ". New balance: $" << balance << "\n";
    }

    bool withdraw(double amount) {
        if (amount <= 0) {
            std::cout << "Withdrawal amount must be positive.\n";
            return false;
        }
        if (amount > balance) {
            std::cout << "Insufficient funds. Balance: $" << balance << "\n";
            return false;
        }
        balance -= amount;
        std::cout << "Withdrew $" << amount << ". New balance: $" << balance << "\n";
        return true;
    }

    // Getters — controlled read access to private data
    double get_balance() const { return balance; }          // 'const' = doesn't modify the object
    std::string get_owner() const { return owner; }
    int get_account_number() const { return account_number; }

    // Setter — controlled write access with validation
    void set_owner(const std::string& new_owner) {
        if (new_owner.empty()) {
            std::cout << "Owner name cannot be empty.\n";
            return;
        }
        owner = new_owner;
    }

    // The 'this' pointer — explicit reference to the current object
    // Useful when parameter names shadow member names
    void set_balance_explicit(double balance) {
        this->balance = balance; // 'this->balance' is the member, 'balance' is the param
    }

    // Display account info
    void print() const {
        std::cout << "Account #" << account_number
                  << " | Owner: " << owner
                  << " | Balance: $" << balance << "\n";
    }

    // Static function — belongs to the class, not any instance
    static int get_total_accounts() {
        return next_account_number - 1000; // how many accounts exist
    }
};

// Static member must be defined outside the class
int BankAccount::next_account_number = 1000;

// =============================================================
// STRUCT — same as class but members are PUBLIC by default
// Use struct for simple data containers with no behavior
// =============================================================
struct Point {
    double x;
    double y;

    // Structs can also have methods
    double distance_to(const Point& other) const {
        double dx = x - other.x;
        double dy = y - other.y;
        return std::sqrt(dx*dx + dy*dy);
    }

    void print() const {
        std::cout << "(" << x << ", " << y << ")";
    }
};

// =============================================================
// A MORE COMPLEX EXAMPLE — Library Book
// =============================================================
class Book {
private:
    std::string title;
    std::string author;
    int year;
    bool checked_out;
    std::string checked_out_by;

public:
    // Constructor
    Book(const std::string& title, const std::string& author, int year)
        : title(title), author(author), year(year), checked_out(false)
    {}
    // ^ Member initializer list: preferred over assignment in constructor body

    bool checkout(const std::string& person) {
        if (checked_out) {
            std::cout << "\"" << title << "\" is already checked out by " << checked_out_by << "\n";
            return false;
        }
        checked_out = true;
        checked_out_by = person;
        std::cout << "\"" << title << "\" checked out by " << person << "\n";
        return true;
    }

    bool return_book() {
        if (!checked_out) {
            std::cout << "\"" << title << "\" is not checked out.\n";
            return false;
        }
        std::cout << "\"" << title << "\" returned by " << checked_out_by << "\n";
        checked_out = false;
        checked_out_by = "";
        return true;
    }

    bool is_available() const { return !checked_out; }
    std::string get_title() const { return title; }
    std::string get_author() const { return author; }
    int get_year() const { return year; }

    void print() const {
        std::cout << "\"" << title << "\" by " << author
                  << " (" << year << ") — "
                  << (checked_out ? "Checked out by " + checked_out_by : "Available")
                  << "\n";
    }
};

// =============================================================
// MAIN
// =============================================================
int main() {

    // Creating objects (instances of BankAccount)
    std::cout << "=== BANK ACCOUNT ===\n";
    BankAccount alice("Alice", 1000.0);
    BankAccount bob("Bob", 500.0);

    alice.deposit(250.0);
    alice.withdraw(100.0);
    bob.withdraw(600.0);   // should fail
    bob.deposit(200.0);

    alice.print();
    bob.print();

    // Accessing public methods
    std::cout << "Alice's balance: $" << alice.get_balance() << "\n";
    // alice.balance = 999;  // ERROR: balance is private

    // Static member access
    std::cout << "Total accounts: " << BankAccount::get_total_accounts() << "\n";

    // Struct
    std::cout << "\n=== POINT STRUCT ===\n";
    Point p1 = {3.0, 4.0}; // aggregate initialization
    Point p2 = {0.0, 0.0};

    p1.print(); std::cout << " -> "; p2.print();
    std::cout << "\nDistance: " << p1.distance_to(p2) << "\n"; // 5.0

    // Array/vector of objects
    std::cout << "\n=== LIBRARY BOOKS ===\n";
    std::vector<Book> library = {
        {"The C++ Programming Language", "Bjarne Stroustrup", 2013},
        {"Effective Modern C++",          "Scott Meyers",      2014},
        {"Clean Code",                    "Robert Martin",     2008}
    };

    for (Book& book : library) book.print();

    std::cout << "\n";
    library[0].checkout("Alice");
    library[0].checkout("Bob");   // fails — already checked out
    library[1].checkout("Bob");
    library[0].return_book();

    std::cout << "\n--- Available books: ---\n";
    for (const Book& book : library) {
        if (book.is_available()) book.print();
    }

    return 0;
}

// =============================================================
// KEY CONCEPTS
// =============================================================
// Encapsulation: keep data private, expose only what's necessary.
// This prevents external code from putting objects in invalid states.
//
// const methods: a method marked const promises not to modify the object.
// Call const methods on const objects.
//
// Member initializer list (: field(val), ...):
// - Runs BEFORE the constructor body
// - Required for const members and references
// - More efficient than assignment in the body
//
// Static members:
// - Exist once for the entire class, not per-object
// - Accessed via ClassName::member
// =============================================================
