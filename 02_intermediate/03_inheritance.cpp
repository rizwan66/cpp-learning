// =============================================================
// TOPIC: Inheritance
// =============================================================
// What you will learn:
//   - Base (parent) and derived (child) classes
//   - public / protected / private inheritance
//   - Calling base class constructors with initializer lists
//   - Overriding base class methods
//   - The protected access specifier
//   - Multi-level and multiple inheritance
//   - The diamond problem and virtual inheritance
//
// Compile:  g++ -std=c++17 03_inheritance.cpp -o inherit
// Run:      ./inherit
// =============================================================

#include <iostream>
#include <string>
#include <vector>
#include <cmath>

// =============================================================
// BASE CLASS
// =============================================================
class Shape {
protected:          // accessible to this class AND derived classes
    std::string color;
    std::string name;

public:
    Shape(const std::string& name, const std::string& color)
        : name(name), color(color) {
        std::cout << "[Shape] Created: " << name << " (" << color << ")\n";
    }

    virtual ~Shape() {    // virtual destructor — REQUIRED for polymorphism
        std::cout << "[Shape] Destroyed: " << name << "\n";
    }

    // Non-virtual: derived classes can override but won't be called polymorphically
    void describe() const {
        std::cout << color << " " << name;
    }

    // Getters
    std::string get_color() const { return color; }
    std::string get_name()  const { return name;  }

    // Virtual functions — designed to be overridden
    virtual double area()      const { return 0.0; }
    virtual double perimeter() const { return 0.0; }

    virtual void print() const {
        describe();
        std::cout << " | area=" << area() << " | perimeter=" << perimeter() << "\n";
    }
};

// =============================================================
// DERIVED CLASS 1: Circle
// =============================================================
class Circle : public Shape {  // 'public' inheritance: public Shape members stay public
private:
    double radius;

public:
    // Constructor: pass shape data to base class constructor
    Circle(double radius, const std::string& color = "red")
        : Shape("Circle", color), radius(radius) {
        std::cout << "[Circle] Created with radius=" << radius << "\n";
    }

    ~Circle() override {
        std::cout << "[Circle] Destroyed\n";
    }

    // Override base class virtual functions
    double area() const override {
        return 3.14159265358979 * radius * radius;
    }

    double perimeter() const override {
        return 2.0 * 3.14159265358979 * radius;
    }

    double get_radius() const { return radius; }
};

// =============================================================
// DERIVED CLASS 2: Rectangle
// =============================================================
class Rectangle : public Shape {
protected:          // accessible to classes derived from Rectangle
    double width;
    double height;

public:
    Rectangle(double w, double h, const std::string& color = "blue")
        : Shape("Rectangle", color), width(w), height(h) {
        std::cout << "[Rect] Created " << w << "x" << h << "\n";
    }

    double area()      const override { return width * height; }
    double perimeter() const override { return 2 * (width + height); }

    double get_width()  const { return width; }
    double get_height() const { return height; }
};

// =============================================================
// DERIVED CLASS 3: Square (inherits from Rectangle)
// Multi-level inheritance
// =============================================================
class Square : public Rectangle {
public:
    // A square is a rectangle where width == height
    Square(double side, const std::string& color = "green")
        : Rectangle(side, side, color) {
        // Override the name set by Shape
        name = "Square";  // can access 'name' because it's 'protected' in Shape
        std::cout << "[Square] Created with side=" << side << "\n";
    }

    double get_side() const { return width; } // width == height
};

// =============================================================
// DERIVED CLASS 4: Triangle
// =============================================================
class Triangle : public Shape {
private:
    double a, b, c; // sides

public:
    Triangle(double a, double b, double c, const std::string& color = "yellow")
        : Shape("Triangle", color), a(a), b(b), c(c) {}

    double perimeter() const override { return a + b + c; }

    double area() const override {
        double s = perimeter() / 2.0; // semi-perimeter
        return std::sqrt(s * (s-a) * (s-b) * (s-c)); // Heron's formula
    }
};

// =============================================================
// MULTIPLE INHERITANCE — a class inheriting from multiple bases
// =============================================================
class Flyable {
public:
    virtual void fly() const { std::cout << "Flying!\n"; }
    virtual ~Flyable() = default;
};

class Swimmable {
public:
    virtual void swim() const { std::cout << "Swimming!\n"; }
    virtual ~Swimmable() = default;
};

class Duck : public Flyable, public Swimmable {
public:
    std::string name;
    Duck(const std::string& n) : name(n) {}

    void fly()  const override { std::cout << name << " is flying!\n";  }
    void swim() const override { std::cout << name << " is swimming!\n"; }
    void quack() const { std::cout << name << " says: Quack!\n"; }
};

// =============================================================
// DIAMOND PROBLEM — virtual inheritance solves it
// =============================================================
//       Animal
//      /      \
//   Dog       Cat     (without virtual: Dog and Cat each have their own Animal copy)
//      \      /
//      DogCat          (has TWO copies of Animal — ambiguous!)
//
// With 'virtual' in Dog and Cat: only ONE Animal copy exists.

class Animal {
public:
    std::string species;
    Animal(const std::string& s) : species(s) {
        std::cout << "[Animal] " << s << "\n";
    }
};

class Dog : virtual public Animal {
public:
    Dog() : Animal("Dog") { std::cout << "[Dog]\n"; }
    virtual void bark() { std::cout << "Woof!\n"; }
};

class Cat : virtual public Animal {
public:
    Cat() : Animal("Cat") { std::cout << "[Cat]\n"; }
    virtual void meow() { std::cout << "Meow!\n"; }
};

// Only ONE Animal subobject (virtual inheritance)
class DogCat : public Dog, public Cat {
public:
    DogCat() : Animal("DogCat"), Dog(), Cat() {
        std::cout << "[DogCat]\n";
    }
    void speak() {
        bark();
        meow();
        std::cout << "Species: " << species << "\n"; // unambiguous with virtual
    }
};

// =============================================================
// INHERITANCE ACCESS LEVELS
// =============================================================
// public inheritance:    public → public, protected → protected
// protected inheritance: public → protected, protected → protected
// private inheritance:   public → private, protected → private
//
// Almost always use 'public'. The others are rare.

// =============================================================
// MAIN
// =============================================================
int main() {

    // Basic derived class usage
    std::cout << "=== SHAPES ===\n";
    Circle c(5.0, "red");
    Rectangle r(4.0, 6.0, "blue");
    Square s(3.0, "green");
    Triangle t(3.0, 4.0, 5.0, "yellow");

    c.print();
    r.print();
    s.print();
    t.print();

    // Derived class has both its own and inherited members
    std::cout << "\nc.get_radius() = " << c.get_radius() << "\n";
    std::cout << "c.get_color()  = " << c.get_color() << "\n"; // inherited

    // Upcast: a derived object IS a base object
    Shape* shape_ptr = &c;
    shape_ptr->print(); // calls Circle::print() (via virtual dispatch)

    // Collection of shapes via base-class pointers
    std::cout << "\n=== POLYMORPHIC SHAPES ===\n";
    std::vector<Shape*> shapes;
    shapes.push_back(new Circle(3.0));
    shapes.push_back(new Rectangle(5.0, 2.0));
    shapes.push_back(new Square(4.0));
    shapes.push_back(new Triangle(3.0, 4.0, 5.0));

    double total_area = 0;
    for (const Shape* shape : shapes) {
        shape->print();
        total_area += shape->area();
    }
    std::cout << "Total area: " << total_area << "\n";

    for (Shape* shape : shapes) delete shape; // virtual destructor ensures correct cleanup

    // Multi-level
    std::cout << "\n=== MULTI-LEVEL (Square is a Rectangle is a Shape) ===\n";
    Square sq(7.0, "purple");
    std::cout << "area: " << sq.area() << ", side: " << sq.get_side() << "\n";

    // Multiple inheritance
    std::cout << "\n=== MULTIPLE INHERITANCE ===\n";
    Duck donald("Donald");
    donald.fly();
    donald.swim();
    donald.quack();

    // Duck can be used as Flyable or Swimmable
    Flyable* flyer = &donald;
    flyer->fly();
    Swimmable* swimmer = &donald;
    swimmer->swim();

    // Diamond problem
    std::cout << "\n=== DIAMOND PROBLEM (virtual inheritance) ===\n";
    DogCat hybrid;
    hybrid.speak();

    return 0;
}

// =============================================================
// KEY RULES
// =============================================================
// Always make base class destructors virtual — without it, deleting
// a derived object through a base pointer won't call the derived dtor.
//
// Use 'override' keyword — it catches typos in overrides at compile time.
//
// IS-A relationship: use public inheritance only when the derived
// class truly IS a type of the base class (Circle IS a Shape).
//
// Prefer composition over inheritance for HAS-A relationships.
// =============================================================
