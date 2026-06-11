// =============================================================
// TOPIC: Smart Pointers
// =============================================================
// What you will learn:
//   - Why raw pointers are dangerous
//   - unique_ptr — exclusive ownership, zero overhead
//   - shared_ptr — shared ownership via reference counting
//   - weak_ptr   — non-owning observer, breaks cycles
//   - make_unique / make_shared (always prefer these)
//   - Custom deleters
//   - Passing smart pointers to functions
//   - Smart pointers and polymorphism
//
// Compile:  g++ -std=c++17 01_smart_pointers.cpp -o smartptrs
// Run:      ./smartptrs
// =============================================================

#include <iostream>
#include <memory>    // unique_ptr, shared_ptr, weak_ptr
#include <string>
#include <vector>

// =============================================================
// EXAMPLE CLASS
// =============================================================
class Resource {
public:
    std::string name;
    int id;
    static int count; // track how many exist

    Resource(const std::string& n, int id) : name(n), id(id) {
        ++count;
        std::cout << "[Resource] Created: " << name << " #" << id
                  << " (total: " << count << ")\n";
    }

    ~Resource() {
        --count;
        std::cout << "[Resource] Destroyed: " << name << " #" << id
                  << " (total: " << count << ")\n";
    }

    void use() const {
        std::cout << "Using resource: " << name << " #" << id << "\n";
    }
};

int Resource::count = 0;

// =============================================================
// 1. unique_ptr — ONE owner, exclusive ownership
// =============================================================
// When the unique_ptr goes out of scope, it deletes the object.
// Cannot be copied; can only be MOVED.
// Zero overhead compared to a raw pointer.

void demo_unique_ptr() {
    std::cout << "=== unique_ptr ===\n";

    // Always use make_unique<T>(args...) — never 'new' directly
    auto p1 = std::make_unique<Resource>("Alpha", 1);
    p1->use(); // access members with ->

    // Dereference like a raw pointer
    (*p1).use();

    // Check if null
    std::cout << "p1 is " << (p1 ? "valid" : "null") << "\n";

    // Release ownership: detach the raw pointer, p1 becomes null
    Resource* raw = p1.release();
    std::cout << "After release, p1 is " << (p1 ? "valid" : "null") << "\n";
    delete raw; // must manually delete since we released ownership

    // Reset: replace the managed object (or set to null)
    auto p2 = std::make_unique<Resource>("Beta", 2);
    p2.reset(new Resource("Gamma", 3)); // Beta is destroyed, Gamma takes over
    p2.reset();                         // Gamma is destroyed, p2 is null

    // Transfer ownership with std::move (cannot copy)
    auto p3 = std::make_unique<Resource>("Delta", 4);
    auto p4 = std::move(p3);  // p3 is now null, p4 owns the resource
    std::cout << "p3 is " << (p3 ? "valid" : "null") << "\n";
    std::cout << "p4 is " << (p4 ? "valid" : "null") << "\n";

    // p4 goes out of scope here → Delta is destroyed
}

// Returning unique_ptr from a function (factory pattern)
std::unique_ptr<Resource> create_resource(const std::string& name, int id) {
    return std::make_unique<Resource>(name, id); // efficient: move semantics
}

// Accepting unique_ptr in a function
void take_ownership(std::unique_ptr<Resource> p) {
    std::cout << "I own: ";
    p->use();
    // p is destroyed when this function returns
}

void borrow(const Resource& r) { // accept by ref — doesn't take ownership
    r.use();
}

// =============================================================
// 2. shared_ptr — SHARED ownership via reference counting
// =============================================================
// Multiple shared_ptrs can own the same object.
// The object is destroyed when the LAST shared_ptr owning it dies.
// Has overhead: reference count (atomic on most platforms).

void demo_shared_ptr() {
    std::cout << "\n=== shared_ptr ===\n";

    // Always use make_shared — one allocation for object + ref count
    auto sp1 = std::make_shared<Resource>("Shared", 10);
    std::cout << "use_count after make_shared: " << sp1.use_count() << "\n"; // 1

    {
        auto sp2 = sp1;  // copy → both own the same object
        std::cout << "use_count inside inner scope: " << sp1.use_count() << "\n"; // 2

        auto sp3 = sp1;
        std::cout << "use_count with 3 owners: " << sp1.use_count() << "\n"; // 3

        sp2->use();
        sp3->use();
        // sp2 and sp3 destroyed here → count decrements
    }

    std::cout << "use_count after inner scope: " << sp1.use_count() << "\n"; // 1
    // Object destroyed when sp1 goes out of scope below

    // Storing in a vector (shared ownership)
    std::vector<std::shared_ptr<Resource>> vec;
    auto shared = std::make_shared<Resource>("Pooled", 20);
    vec.push_back(shared);
    vec.push_back(shared);
    vec.push_back(shared);
    std::cout << "use_count in vector: " << shared.use_count() << "\n"; // 4 (vec has 3 + shared itself)
}

// =============================================================
// 3. weak_ptr — NON-OWNING observer, breaks reference cycles
// =============================================================
// weak_ptr observes a shared_ptr but does NOT increase the ref count.
// Must be converted to shared_ptr (lock()) before use.

struct Node {
    std::string name;
    std::shared_ptr<Node> next;         // strong reference (ownership)
    std::weak_ptr<Node>   parent;       // weak reference (no ownership, breaks cycle)

    Node(const std::string& n) : name(n) {
        std::cout << "[Node] Created: " << name << "\n";
    }
    ~Node() {
        std::cout << "[Node] Destroyed: " << name << "\n";
    }
};

void demo_weak_ptr() {
    std::cout << "\n=== weak_ptr (breaking cycles) ===\n";

    // Without weak_ptr, a cycle would be:
    // A->next = B;  B->parent = A (shared_ptr)
    // Neither would ever be destroyed! (reference count never reaches 0)

    auto a = std::make_shared<Node>("A");
    auto b = std::make_shared<Node>("B");

    a->next   = b;       // A owns B (shared_ptr)
    b->parent = a;       // B observes A (weak_ptr, no ownership)

    std::cout << "a use_count: " << a.use_count() << "\n"; // 1 (only 'a' variable)
    std::cout << "b use_count: " << b.use_count() << "\n"; // 2 (a->next + 'b' variable)

    // Use weak_ptr: must lock() to get a shared_ptr, check if valid
    if (auto locked = b->parent.lock()) { // lock() returns shared_ptr or null
        std::cout << "b's parent is: " << locked->name << "\n";
    }

    // When a and b go out of scope:
    // a's ref count drops to 0 → A destroyed → a->next released → b's ref count drops to 0 → B destroyed
    // No leak! (If b->parent were shared_ptr, count would stay at 1 — leak)
}

// =============================================================
// 4. CUSTOM DELETER
// =============================================================
// unique_ptr and shared_ptr can use custom cleanup logic.

void demo_custom_deleter() {
    std::cout << "\n=== CUSTOM DELETERS ===\n";

    // Custom deleter: lambda
    auto deleter = [](Resource* r) {
        std::cout << "[CustomDeleter] Cleaning up: " << r->name << "\n";
        delete r;
    };

    {
        std::unique_ptr<Resource, decltype(deleter)> p(new Resource("Custom", 99), deleter);
        p->use();
    } // custom deleter called here

    // Use case: managing FILE* with unique_ptr
    auto file_deleter = [](FILE* f) {
        if (f) { fclose(f); std::cout << "[FileDeleter] File closed\n"; }
    };
    {
        std::unique_ptr<FILE, decltype(file_deleter)>
            file(fopen("/tmp/smart_ptr_test.txt", "w"), file_deleter);
        if (file) fputs("Smart pointer managed file\n", file.get());
    } // file closed automatically

    // C-style malloc/free with unique_ptr
    auto free_deleter = [](int* p) { free(p); std::cout << "[FreeDeleter]\n"; };
    std::unique_ptr<int, decltype(free_deleter)>
        c_mem(static_cast<int*>(malloc(sizeof(int))), free_deleter);
    *c_mem = 42;
    std::cout << "malloc'd value: " << *c_mem << "\n";
}

// =============================================================
// 5. SMART POINTERS AND POLYMORPHISM
// =============================================================
class Animal {
public:
    virtual void speak() const = 0;
    virtual ~Animal() = default;
};

class Dog : public Animal {
public:
    void speak() const override { std::cout << "Woof!\n"; }
};

class Cat : public Animal {
public:
    void speak() const override { std::cout << "Meow!\n"; }
};

void demo_polymorphism() {
    std::cout << "\n=== SMART POINTERS + POLYMORPHISM ===\n";

    std::vector<std::unique_ptr<Animal>> animals;
    animals.push_back(std::make_unique<Dog>());
    animals.push_back(std::make_unique<Cat>());
    animals.push_back(std::make_unique<Dog>());

    for (const auto& a : animals) a->speak();

    // Shared polymorphic collection
    std::vector<std::shared_ptr<Animal>> shared_animals;
    auto sp_dog = std::make_shared<Dog>();
    shared_animals.push_back(sp_dog);
    shared_animals.push_back(sp_dog); // dog is shared in the collection

    for (const auto& a : shared_animals) a->speak();
    std::cout << "dog use_count: " << sp_dog.use_count() << "\n"; // 3
}

// =============================================================
// MAIN
// =============================================================
int main() {
    demo_unique_ptr();

    std::cout << "\n--- Factory and ownership transfer ---\n";
    auto r = create_resource("Factory", 50);
    borrow(*r);                  // pass raw ref (no ownership transfer)
    take_ownership(std::move(r)); // transfer — r is null after this

    demo_shared_ptr();
    demo_weak_ptr();
    demo_custom_deleter();
    demo_polymorphism();

    std::cout << "\nAll done. Resource count: " << Resource::count << "\n";
    return 0;
}

// =============================================================
// OWNERSHIP RULES
// =============================================================
// unique_ptr  → single owner. Use by default. Zero overhead.
// shared_ptr  → shared ownership. Use when multiple owners needed.
// weak_ptr    → non-owning. Use to break cycles or for observers.
//
// PASSING RULES:
// Function takes ownership?    → pass unique_ptr by value (std::move)
// Function just uses it?       → pass raw ptr/ref (get() or dereference)
// Function may store a copy?   → pass shared_ptr by value
// Function observes shared?    → pass weak_ptr or const shared_ptr&
//
// NEVER mix new/delete with smart pointers on the same object.
// ALWAYS use make_unique / make_shared — never call new directly.
// =============================================================
