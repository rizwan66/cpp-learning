// =============================================================
// TOPIC: Polymorphism
// =============================================================
// What you will learn:
//   - Compile-time polymorphism: function overloading, templates
//   - Runtime polymorphism: virtual functions and vtable
//   - Pure virtual functions and abstract classes
//   - Interfaces via abstract classes
//   - virtual vs non-virtual functions
//   - dynamic_cast and typeid for type identification
//   - Operator overloading
//
// Compile:  g++ -std=c++17 04_polymorphism.cpp -o poly
// Run:      ./poly
// =============================================================

#include <iostream>
#include <string>
#include <vector>
#include <memory>   // std::unique_ptr
#include <cmath>
#include <typeinfo> // typeid

// =============================================================
// ABSTRACT CLASS — defines an interface via pure virtual functions
// =============================================================
// A class with at least one pure virtual function (= 0) is abstract.
// You CANNOT create an instance of an abstract class.
// Every derived class must override all pure virtual functions.

class Animal {
protected:
    std::string name;

public:
    Animal(const std::string& name) : name(name) {}
    virtual ~Animal() = default;

    // Pure virtual function: no implementation here
    // Forces derived classes to provide their own implementation
    virtual std::string sound()  const = 0;
    virtual std::string type()   const = 0;
    virtual void move()          const = 0;

    // Non-pure virtual: has a default, can be overridden
    virtual void describe() const {
        std::cout << "[" << type() << "] " << name << " says: " << sound() << "\n";
        std::cout << "  Moving: ";
        move();
    }

    std::string get_name() const { return name; }
};

// Concrete classes must implement all pure virtual functions
class Dog : public Animal {
public:
    Dog(const std::string& name) : Animal(name) {}
    std::string sound() const override { return "Woof!"; }
    std::string type()  const override { return "Dog"; }
    void move()         const override { std::cout << "runs on 4 legs\n"; }
    void fetch() const { std::cout << name << " fetches the ball!\n"; }
};

class Cat : public Animal {
public:
    Cat(const std::string& name) : Animal(name) {}
    std::string sound() const override { return "Meow!"; }
    std::string type()  const override { return "Cat"; }
    void move()         const override { std::cout << "stalks silently\n"; }
    void purr() const { std::cout << name << " purrs...\n"; }
};

class Bird : public Animal {
public:
    Bird(const std::string& name) : Animal(name) {}
    std::string sound() const override { return "Tweet!"; }
    std::string type()  const override { return "Bird"; }
    void move()         const override { std::cout << "flies through the air\n"; }

    // Overrides describe() to add extra info
    void describe() const override {
        Animal::describe(); // call base version first
        std::cout << "  (can migrate long distances)\n";
    }
};

// =============================================================
// INTERFACE PATTERN — pure abstract class with no data
// =============================================================
class Drawable {
public:
    virtual void draw()   const = 0;
    virtual void resize(double factor) = 0;
    virtual ~Drawable() = default;
};

class Serializable {
public:
    virtual std::string serialize()         const = 0;
    virtual void deserialize(const std::string&) = 0;
    virtual ~Serializable() = default;
};

// A class can implement multiple interfaces
class Sprite : public Drawable, public Serializable {
private:
    int x, y;
    std::string image;
    double scale;

public:
    Sprite(int x, int y, const std::string& img)
        : x(x), y(y), image(img), scale(1.0) {}

    void draw() const override {
        std::cout << "Drawing " << image << " at (" << x << "," << y
                  << ") scale=" << scale << "\n";
    }

    void resize(double factor) override {
        scale *= factor;
        std::cout << image << " resized to scale " << scale << "\n";
    }

    std::string serialize() const override {
        return image + "@" + std::to_string(x) + "," + std::to_string(y);
    }

    void deserialize(const std::string& data) override {
        std::cout << "Deserializing: " << data << "\n";
    }
};

// =============================================================
// OPERATOR OVERLOADING
// =============================================================
class Vector2D {
public:
    double x, y;

    Vector2D(double x = 0, double y = 0) : x(x), y(y) {}

    // Unary operators
    Vector2D operator-() const { return {-x, -y}; }

    // Arithmetic operators (member functions)
    Vector2D operator+(const Vector2D& other) const {
        return {x + other.x, y + other.y};
    }
    Vector2D operator-(const Vector2D& other) const {
        return {x - other.x, y - other.y};
    }
    Vector2D operator*(double scalar) const {
        return {x * scalar, y * scalar};
    }

    // Compound assignment
    Vector2D& operator+=(const Vector2D& other) {
        x += other.x; y += other.y;
        return *this;
    }

    // Comparison
    bool operator==(const Vector2D& other) const {
        return x == other.x && y == other.y;
    }
    bool operator!=(const Vector2D& other) const { return !(*this == other); }

    // Subscript operator — v[0] returns x, v[1] returns y
    double operator[](int i) const { return (i == 0) ? x : y; }
    double& operator[](int i)      { return (i == 0) ? x : y; }

    double magnitude() const { return std::sqrt(x*x + y*y); }
    double dot(const Vector2D& other) const { return x*other.x + y*other.y; }
};

// Non-member operator: scalar * vector (so we can write 2.0 * v)
Vector2D operator*(double scalar, const Vector2D& v) {
    return v * scalar;
}

// Stream output operator (non-member)
std::ostream& operator<<(std::ostream& os, const Vector2D& v) {
    os << "(" << v.x << ", " << v.y << ")";
    return os;
}

// Stream input operator
std::istream& operator>>(std::istream& is, Vector2D& v) {
    is >> v.x >> v.y;
    return is;
}

// =============================================================
// VTABLE — HOW VIRTUAL DISPATCH WORKS
// =============================================================
// When a class has virtual functions, the compiler creates a vtable
// (virtual function table) — an array of function pointers.
// Each object has a hidden vptr pointing to its class's vtable.
// When you call a virtual function, the runtime looks up the vtable.
//
// This is why virtual functions have a small overhead (one pointer
// lookup), and why base class destructors must be virtual.

// =============================================================
// MAIN
// =============================================================
int main() {

    // Abstract class
    // Animal a("test");  // ERROR: cannot instantiate abstract class

    std::cout << "=== POLYMORPHISM WITH ANIMALS ===\n";
    std::vector<std::unique_ptr<Animal>> zoo;
    zoo.push_back(std::make_unique<Dog>("Rex"));
    zoo.push_back(std::make_unique<Cat>("Whiskers"));
    zoo.push_back(std::make_unique<Bird>("Tweety"));
    zoo.push_back(std::make_unique<Dog>("Buddy"));

    for (const auto& animal : zoo) {
        animal->describe(); // calls the CORRECT version for each type
        std::cout << "\n";
    }

    // dynamic_cast — downcast safely at runtime
    std::cout << "=== DYNAMIC_CAST ===\n";
    for (const auto& animal : zoo) {
        // Try to cast to Dog
        Dog* dog = dynamic_cast<Dog*>(animal.get());
        if (dog) {
            dog->fetch(); // only Dog has this
        }
        // Try to cast to Cat
        Cat* cat = dynamic_cast<Cat*>(animal.get());
        if (cat) {
            cat->purr();
        }
    }

    // typeid — get runtime type information
    std::cout << "\n=== TYPEID ===\n";
    for (const auto& animal : zoo) {
        std::cout << "Type: " << typeid(*animal).name() << "\n";
    }

    // Interfaces
    std::cout << "\n=== INTERFACES (DRAWABLE & SERIALIZABLE) ===\n";
    Sprite player(10, 20, "player.png");
    player.draw();
    player.resize(2.0);
    std::cout << "Serialized: " << player.serialize() << "\n";

    // Using interface pointers
    Drawable* d = &player;
    d->draw();
    Serializable* s = &player;
    std::cout << "Via interface: " << s->serialize() << "\n";

    // Operator overloading
    std::cout << "\n=== OPERATOR OVERLOADING: Vector2D ===\n";
    Vector2D v1(3.0, 4.0);
    Vector2D v2(1.0, 2.0);

    std::cout << "v1 = " << v1 << "\n";
    std::cout << "v2 = " << v2 << "\n";
    std::cout << "v1 + v2 = " << (v1 + v2) << "\n";
    std::cout << "v1 - v2 = " << (v1 - v2) << "\n";
    std::cout << "v1 * 3  = " << (v1 * 3.0) << "\n";
    std::cout << "2 * v1  = " << (2.0 * v1) << "\n";
    std::cout << "|v1|    = " << v1.magnitude() << "\n"; // 5.0
    std::cout << "v1 . v2 = " << v1.dot(v2) << "\n";    // 11.0

    v1 += v2;
    std::cout << "v1 after += v2: " << v1 << "\n";

    std::cout << "v1[0] = " << v1[0] << ", v1[1] = " << v1[1] << "\n";

    bool eq = (v1 == v2);
    std::cout << std::boolalpha << "v1 == v2: " << eq << "\n";

    return 0;
}

// =============================================================
// POLYMORPHISM SUMMARY
// =============================================================
// Compile-time (static dispatch):
//   - Function overloading: same name, different parameters
//   - Templates: type-generic code expanded at compile time
//
// Runtime (dynamic dispatch):
//   - virtual functions: correct function called based on actual type
//   - Requires pointer/reference to base class
//   - Slight overhead: vtable lookup per virtual call
//
// Pure virtual (= 0):
//   - Makes the class abstract — cannot instantiate directly
//   - Forces derived classes to implement the contract
//
// Use abstract classes to define interfaces (contracts).
// Favor interfaces (pure abstract classes) over concrete inheritance.
// =============================================================
