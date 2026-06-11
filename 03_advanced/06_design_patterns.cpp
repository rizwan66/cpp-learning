// =============================================================
// TOPIC: Design Patterns in C++
// =============================================================
// What you will learn:
//   - Creational: Singleton, Factory Method, Builder
//   - Structural: Adapter, Decorator, Composite
//   - Behavioral: Observer, Strategy, Command
//
// Compile:  g++ -std=c++17 06_design_patterns.cpp -o patterns
// Run:      ./patterns
// =============================================================

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <unordered_map>
#include <algorithm>

// =============================================================
// CREATIONAL PATTERNS
// =============================================================

// ----- 1. SINGLETON — only one instance of a class -----
// Thread-safe in C++11+ (static local variable initialization is thread-safe)

class Logger {
private:
    std::vector<std::string> log_entries;
    int log_count = 0;
    Logger() { std::cout << "[Logger] Instance created\n"; }

public:
    static Logger& instance() {
        static Logger inst; // created once, on first call
        return inst;
    }

    // Non-copyable, non-movable
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    void log(const std::string& msg) {
        log_entries.push_back("[" + std::to_string(++log_count) + "] " + msg);
        std::cout << "[LOG] " << msg << "\n";
    }

    void dump() const {
        std::cout << "=== Log dump (" << log_entries.size() << " entries) ===\n";
        for (const auto& e : log_entries) std::cout << e << "\n";
    }
};

void demo_singleton() {
    std::cout << "=== SINGLETON ===\n";
    Logger::instance().log("App started");
    Logger::instance().log("User logged in");
    // Same instance, same logs
    Logger::instance().dump();
}

// ----- 2. FACTORY METHOD — delegate instantiation to subclasses -----

class Button {
public:
    virtual void render() const = 0;
    virtual void click()  const = 0;
    virtual ~Button() = default;
};

class WindowsButton : public Button {
public:
    void render() const override { std::cout << "[Windows] Rendering a Win32 button\n"; }
    void click()  const override { std::cout << "[Windows] Click!\n"; }
};

class MacButton : public Button {
public:
    void render() const override { std::cout << "[Mac] Rendering a Cocoa button\n"; }
    void click()  const override { std::cout << "[Mac] Click!\n"; }
};

class LinuxButton : public Button {
public:
    void render() const override { std::cout << "[Linux] Rendering a GTK button\n"; }
    void click()  const override { std::cout << "[Linux] Click!\n"; }
};

// Factory: creates the right button for the current platform
class ButtonFactory {
public:
    static std::unique_ptr<Button> create(const std::string& platform) {
        if (platform == "windows") return std::make_unique<WindowsButton>();
        if (platform == "mac")     return std::make_unique<MacButton>();
        if (platform == "linux")   return std::make_unique<LinuxButton>();
        throw std::invalid_argument("Unknown platform: " + platform);
    }
};

void demo_factory() {
    std::cout << "\n=== FACTORY METHOD ===\n";
    for (const auto& platform : {"windows", "mac", "linux"}) {
        auto btn = ButtonFactory::create(platform);
        btn->render();
        btn->click();
    }
}

// ----- 3. BUILDER — construct complex objects step by step -----

class Pizza {
public:
    std::string size;
    std::string crust;
    std::vector<std::string> toppings;
    bool extra_cheese = false;

    void print() const {
        std::cout << "Pizza: " << size << " | crust: " << crust;
        if (extra_cheese) std::cout << " | EXTRA CHEESE";
        if (!toppings.empty()) {
            std::cout << " | toppings: ";
            for (const auto& t : toppings) std::cout << t << " ";
        }
        std::cout << "\n";
    }
};

class PizzaBuilder {
    Pizza pizza;
public:
    PizzaBuilder& size(const std::string& s)    { pizza.size = s; return *this; }
    PizzaBuilder& crust(const std::string& c)   { pizza.crust = c; return *this; }
    PizzaBuilder& topping(const std::string& t) { pizza.toppings.push_back(t); return *this; }
    PizzaBuilder& extra_cheese()                { pizza.extra_cheese = true; return *this; }
    Pizza build() { return std::move(pizza); }
};

void demo_builder() {
    std::cout << "\n=== BUILDER ===\n";
    Pizza p1 = PizzaBuilder()
        .size("large")
        .crust("thin")
        .topping("pepperoni")
        .topping("mushrooms")
        .extra_cheese()
        .build();
    p1.print();

    Pizza p2 = PizzaBuilder()
        .size("small")
        .crust("thick")
        .topping("cheese")
        .build();
    p2.print();
}

// =============================================================
// STRUCTURAL PATTERNS
// =============================================================

// ----- 4. ADAPTER — make incompatible interfaces work together -----

// Legacy code we can't modify
class LegacyJsonParser {
public:
    std::string parse_json(const std::string& json) {
        return "Parsed JSON: " + json;
    }
};

// New interface our system expects
class DataParser {
public:
    virtual std::string parse(const std::string& data) = 0;
    virtual ~DataParser() = default;
};

// Adapter: wraps LegacyJsonParser to implement DataParser
class JsonParserAdapter : public DataParser {
    LegacyJsonParser legacy;
public:
    std::string parse(const std::string& data) override {
        return legacy.parse_json(data); // delegate to the legacy implementation
    }
};

void demo_adapter() {
    std::cout << "\n=== ADAPTER ===\n";
    std::unique_ptr<DataParser> parser = std::make_unique<JsonParserAdapter>();
    std::cout << parser->parse("{\"name\": \"Alice\"}") << "\n";
}

// ----- 5. DECORATOR — add behavior without modifying the class -----

class Coffee {
public:
    virtual std::string description() const { return "Plain coffee"; }
    virtual double cost() const { return 1.00; }
    virtual ~Coffee() = default;
};

// Base decorator
class CoffeeDecorator : public Coffee {
protected:
    std::unique_ptr<Coffee> wrapped;
public:
    CoffeeDecorator(std::unique_ptr<Coffee> c) : wrapped(std::move(c)) {}
};

class MilkDecorator : public CoffeeDecorator {
public:
    using CoffeeDecorator::CoffeeDecorator;
    std::string description() const override {
        return wrapped->description() + " + milk";
    }
    double cost() const override { return wrapped->cost() + 0.30; }
};

class SugarDecorator : public CoffeeDecorator {
public:
    using CoffeeDecorator::CoffeeDecorator;
    std::string description() const override {
        return wrapped->description() + " + sugar";
    }
    double cost() const override { return wrapped->cost() + 0.10; }
};

class VanillaDecorator : public CoffeeDecorator {
public:
    using CoffeeDecorator::CoffeeDecorator;
    std::string description() const override {
        return wrapped->description() + " + vanilla";
    }
    double cost() const override { return wrapped->cost() + 0.50; }
};

void demo_decorator() {
    std::cout << "\n=== DECORATOR ===\n";
    auto coffee = std::make_unique<Coffee>();
    std::cout << coffee->description() << " -> $" << coffee->cost() << "\n";

    auto with_milk = std::make_unique<MilkDecorator>(std::move(coffee));
    auto with_sugar = std::make_unique<SugarDecorator>(std::move(with_milk));
    auto fancy = std::make_unique<VanillaDecorator>(std::move(with_sugar));

    std::cout << fancy->description() << " -> $" << fancy->cost() << "\n";
}

// =============================================================
// BEHAVIORAL PATTERNS
// =============================================================

// ----- 6. OBSERVER — notify multiple objects of state changes -----

class EventEmitter {
    std::unordered_map<std::string, std::vector<std::function<void(const std::string&)>>> listeners;
public:
    void on(const std::string& event, std::function<void(const std::string&)> handler) {
        listeners[event].push_back(handler);
    }

    void emit(const std::string& event, const std::string& data = "") {
        auto it = listeners.find(event);
        if (it != listeners.end()) {
            for (auto& handler : it->second) handler(data);
        }
    }
};

void demo_observer() {
    std::cout << "\n=== OBSERVER (Event Emitter) ===\n";
    EventEmitter button;

    // Subscribe multiple handlers to the same event
    button.on("click", [](const std::string& data) {
        std::cout << "[Handler 1] Button clicked: " << data << "\n";
    });
    button.on("click", [](const std::string& data) {
        std::cout << "[Handler 2] Logging click: " << data << "\n";
    });
    button.on("hover", [](const std::string& data) {
        std::cout << "[Hover] Mouse at: " << data << "\n";
    });

    button.emit("click", "left mouse");
    button.emit("hover", "(100, 200)");
    button.emit("click", "right mouse");
}

// ----- 7. STRATEGY — swap algorithm at runtime -----

class Sorter {
    std::function<void(std::vector<int>&)> strategy;
public:
    void set_strategy(std::function<void(std::vector<int>&)> s) {
        strategy = s;
    }
    void sort(std::vector<int>& v) {
        if (strategy) strategy(v);
        else std::cout << "No strategy set!\n";
    }
};

void bubble_sort(std::vector<int>& v) {
    std::cout << "[BubbleSort] sorting...\n";
    for (size_t i = 0; i < v.size(); i++)
        for (size_t j = 0; j + 1 < v.size() - i; j++)
            if (v[j] > v[j+1]) std::swap(v[j], v[j+1]);
}

void demo_strategy() {
    std::cout << "\n=== STRATEGY ===\n";
    Sorter sorter;
    std::vector<int> data = {5, 2, 8, 1, 9};

    sorter.set_strategy(bubble_sort);
    sorter.sort(data);
    for (int x : data) std::cout << x << " ";
    std::cout << "\n";

    data = {5, 2, 8, 1, 9};
    sorter.set_strategy([](std::vector<int>& v) {
        std::cout << "[std::sort] sorting...\n";
        std::sort(v.begin(), v.end(), std::greater<int>()); // descending
    });
    sorter.sort(data);
    for (int x : data) std::cout << x << " ";
    std::cout << "\n";
}

// ----- 8. COMMAND — encapsulate a request as an object -----

class Command {
public:
    virtual void execute() = 0;
    virtual void undo()    = 0;
    virtual ~Command() = default;
};

class TextEditor {
    std::string text;
public:
    void append(const std::string& s) { text += s; }
    void remove_last(size_t n) {
        if (n <= text.size()) text.resize(text.size() - n);
    }
    const std::string& get_text() const { return text; }
    void print() const { std::cout << "Text: \"" << text << "\"\n"; }
};

class AppendCommand : public Command {
    TextEditor& editor;
    std::string text;
public:
    AppendCommand(TextEditor& e, std::string t) : editor(e), text(std::move(t)) {}
    void execute() override { editor.append(text); }
    void undo()    override { editor.remove_last(text.size()); }
};

class CommandHistory {
    std::vector<std::unique_ptr<Command>> history;
public:
    void execute(std::unique_ptr<Command> cmd) {
        cmd->execute();
        history.push_back(std::move(cmd));
    }
    void undo() {
        if (!history.empty()) {
            history.back()->undo();
            history.pop_back();
        }
    }
};

void demo_command() {
    std::cout << "\n=== COMMAND ===\n";
    TextEditor editor;
    CommandHistory history;

    history.execute(std::make_unique<AppendCommand>(editor, "Hello"));
    editor.print();
    history.execute(std::make_unique<AppendCommand>(editor, ", World"));
    editor.print();
    history.execute(std::make_unique<AppendCommand>(editor, "!"));
    editor.print();

    history.undo();
    editor.print();
    history.undo();
    editor.print();
}

// =============================================================
// MAIN
// =============================================================
int main() {
    demo_singleton();
    demo_factory();
    demo_builder();
    demo_adapter();
    demo_decorator();
    demo_observer();
    demo_strategy();
    demo_command();
    return 0;
}
