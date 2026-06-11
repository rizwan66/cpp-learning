// =============================================================
// TOPIC: Concurrency — Threads, Mutexes, Futures
// =============================================================
// What you will learn:
//   - std::thread — creating and joining threads
//   - std::mutex and std::lock_guard — protecting shared data
//   - std::unique_lock — flexible locking
//   - std::condition_variable — signaling between threads
//   - std::atomic — lock-free atomic operations
//   - std::async, std::future — asynchronous tasks
//   - std::promise — set a future value from another thread
//   - Thread-safe patterns: producer/consumer queue
//
// Compile:  g++ -std=c++17 -pthread 05_concurrency.cpp -o concur
//           (Linux needs -pthread; macOS usually doesn't but it's harmless)
// Run:      ./concur
// =============================================================

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <future>
#include <vector>
#include <queue>
#include <string>
#include <chrono>
#include <numeric>
#include <functional>

// Shorthand for sleeping
void sleep_ms(int ms) {
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

// =============================================================
// 1. CREATING AND JOINING THREADS
// =============================================================
void simple_task(int id, const std::string& msg) {
    std::cout << "[Thread " << id << "] " << msg << "\n";
    sleep_ms(10 * id); // stagger output
}

void demo_basic_threads() {
    std::cout << "=== BASIC THREADS ===\n";

    // Create threads — pass function and its arguments
    std::thread t1(simple_task, 1, "Hello from thread 1");
    std::thread t2(simple_task, 2, "Hello from thread 2");
    std::thread t3(simple_task, 3, "Hello from thread 3");

    // join() — wait for the thread to finish before continuing
    // MUST join (or detach) before thread object is destroyed
    t1.join();
    t2.join();
    t3.join();

    // Lambda thread
    std::thread t4([](int x) { std::cout << "[Lambda thread] x = " << x << "\n"; }, 42);
    t4.join();

    // Thread with a captured variable (by ref — be careful!)
    int shared = 0;
    std::thread t5([&shared]() {
        shared = 100; // accessing shared state — fine here because we join before using it
    });
    t5.join();
    std::cout << "shared after t5: " << shared << "\n";

    std::cout << "Hardware threads available: " << std::thread::hardware_concurrency() << "\n";
}

// =============================================================
// 2. DATA RACES AND MUTEXES
// =============================================================
// A data race: two threads access the same variable, at least one writes.
// Undefined behavior — produces garbage results.

std::mutex cout_mutex; // protect std::cout (which is not thread-safe)

void safe_print(const std::string& msg) {
    std::lock_guard<std::mutex> lock(cout_mutex); // acquires lock, releases on destruction
    std::cout << msg;
}

class BankAccount {
    double balance;
    mutable std::mutex mtx; // mutable: can be locked in const methods

public:
    BankAccount(double initial) : balance(initial) {}

    void deposit(double amount) {
        std::lock_guard<std::mutex> lock(mtx); // RAII lock
        balance += amount;
    }

    bool withdraw(double amount) {
        std::lock_guard<std::mutex> lock(mtx);
        if (amount > balance) return false;
        balance -= amount;
        return true;
    }

    double get_balance() const {
        std::lock_guard<std::mutex> lock(mtx);
        return balance;
    }
};

void demo_mutex() {
    std::cout << "\n=== MUTEX & LOCK_GUARD ===\n";

    BankAccount account(1000.0);
    std::vector<std::thread> threads;

    // 10 threads each do 10 deposits of $10
    for (int t = 0; t < 10; t++) {
        threads.emplace_back([&account, t]() {
            for (int i = 0; i < 10; i++) {
                account.deposit(10.0);
                sleep_ms(1);
            }
            safe_print("[Thread " + std::to_string(t) + "] done depositing\n");
        });
    }

    for (auto& t : threads) t.join();
    std::cout << "Final balance: $" << account.get_balance() << " (expected: $2000)\n";
}

// =============================================================
// 3. std::unique_lock — more flexible than lock_guard
// =============================================================
// Allows: deferred locking, manual unlock, try_lock, timed lock

std::mutex data_mutex;
int shared_data = 0;

void demo_unique_lock() {
    std::cout << "\n=== UNIQUE_LOCK ===\n";

    std::unique_lock<std::mutex> lock(data_mutex);   // acquired immediately
    shared_data = 42;
    lock.unlock();   // manually release before the scope ends

    // Do non-critical work
    sleep_ms(1);

    lock.lock();     // re-acquire
    std::cout << "shared_data = " << shared_data << "\n";
    // Released at end of scope

    // Try to lock (non-blocking)
    std::unique_lock<std::mutex> try_lock(data_mutex, std::try_to_lock);
    if (try_lock.owns_lock()) {
        std::cout << "Got the lock immediately\n";
    } else {
        std::cout << "Lock was busy\n";
    }

    // Deferred lock (don't acquire yet)
    std::unique_lock<std::mutex> deferred(data_mutex, std::defer_lock);
    // ... do some setup ...
    deferred.lock(); // acquire when ready
    std::cout << "Deferred lock acquired\n";
}

// =============================================================
// 4. CONDITION VARIABLE — producer/consumer
// =============================================================
class ThreadSafeQueue {
    std::queue<int> q;
    std::mutex mtx;
    std::condition_variable cv;
    bool done = false;

public:
    void push(int val) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            q.push(val);
        }
        cv.notify_one(); // wake up one waiting consumer
    }

    // Returns false if queue is done and empty
    bool pop(int& out) {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [this] { return !q.empty() || done; }); // wait until condition
        if (q.empty()) return false;
        out = q.front();
        q.pop();
        return true;
    }

    void set_done() {
        {
            std::lock_guard<std::mutex> lock(mtx);
            done = true;
        }
        cv.notify_all(); // wake up all waiting consumers
    }
};

void demo_condition_variable() {
    std::cout << "\n=== CONDITION VARIABLE (producer-consumer) ===\n";

    ThreadSafeQueue queue;

    // Producer thread
    std::thread producer([&queue]() {
        for (int i = 1; i <= 5; i++) {
            safe_print("[Producer] pushed " + std::to_string(i) + "\n");
            queue.push(i);
            sleep_ms(20);
        }
        queue.set_done();
        safe_print("[Producer] done\n");
    });

    // Consumer thread
    std::thread consumer([&queue]() {
        int val;
        while (queue.pop(val)) {
            safe_print("[Consumer] consumed " + std::to_string(val) + "\n");
        }
        safe_print("[Consumer] done\n");
    });

    producer.join();
    consumer.join();
}

// =============================================================
// 5. ATOMIC — lock-free atomic operations
// =============================================================
void demo_atomic() {
    std::cout << "\n=== ATOMIC ===\n";

    // std::atomic<T>: operations are guaranteed to be atomic
    // (no data race, no mutex needed for simple operations)
    std::atomic<int> counter(0);

    std::vector<std::thread> threads;
    for (int i = 0; i < 10; i++) {
        threads.emplace_back([&counter]() {
            for (int j = 0; j < 1000; j++) {
                counter++; // atomic increment — no race
            }
        });
    }
    for (auto& t : threads) t.join();
    std::cout << "Atomic counter: " << counter << " (expected: 10000)\n";

    // Atomic flag — simplest: only true/false
    std::atomic<bool> ready(false);
    std::thread setter([&ready]() {
        sleep_ms(10);
        ready.store(true);
    });
    while (!ready.load()) { /* spin-wait — just for demo */ }
    std::cout << "Flag is now ready\n";
    setter.join();

    // Compare-and-swap (CAS) — the foundation of lock-free algorithms
    std::atomic<int> val(10);
    int expected = 10;
    bool success = val.compare_exchange_strong(expected, 20);
    std::cout << "CAS (10 -> 20): " << std::boolalpha << success << ", val=" << val << "\n";
}

// =============================================================
// 6. std::async AND std::future
// =============================================================
long long fibonacci(int n) {
    if (n <= 1) return n;
    return fibonacci(n-1) + fibonacci(n-2);
}

void demo_async() {
    std::cout << "\n=== ASYNC & FUTURE ===\n";

    // std::async launches a task asynchronously (may use a thread pool)
    // Returns a std::future that holds the result

    auto f1 = std::async(std::launch::async, fibonacci, 35);
    auto f2 = std::async(std::launch::async, fibonacci, 36);

    std::cout << "Computing fibonacci(35) and fibonacci(36) in parallel...\n";

    // Do other work while tasks run...
    std::cout << "Doing other work...\n";

    // .get() blocks until result is ready
    long long r1 = f1.get();
    long long r2 = f2.get();
    std::cout << "fib(35) = " << r1 << "\n";
    std::cout << "fib(36) = " << r2 << "\n";

    // launch::deferred — run lazily in the calling thread when .get() is called
    auto deferred = std::async(std::launch::deferred, []() {
        std::cout << "Deferred task running\n";
        return 42;
    });
    std::cout << "Deferred task hasn't run yet\n";
    std::cout << "Result: " << deferred.get() << "\n"; // runs now
}

// =============================================================
// 7. std::promise — set a value from another thread
// =============================================================
void demo_promise() {
    std::cout << "\n=== PROMISE & FUTURE ===\n";

    std::promise<int> prom;
    std::future<int>  fut = prom.get_future(); // get the future from the promise

    std::thread worker([&prom]() {
        sleep_ms(30);
        std::cout << "[Worker] Computing...\n";
        prom.set_value(42); // satisfy the promise — unblocks future.get()
    });

    std::cout << "[Main] Waiting for worker result...\n";
    int result = fut.get(); // blocks until prom.set_value() is called
    std::cout << "[Main] Got result: " << result << "\n";

    worker.join();

    // Promise for exception propagation
    std::promise<int> err_prom;
    std::future<int>  err_fut = err_prom.get_future();
    std::thread err_worker([&err_prom]() {
        try {
            throw std::runtime_error("something went wrong");
        } catch (...) {
            err_prom.set_exception(std::current_exception()); // send exception to future
        }
    });
    try {
        err_fut.get(); // rethrows the exception
    } catch (const std::runtime_error& e) {
        std::cout << "Caught from future: " << e.what() << "\n";
    }
    err_worker.join();
}

// =============================================================
// MAIN
// =============================================================
int main() {
    demo_basic_threads();
    demo_mutex();
    demo_unique_lock();
    demo_condition_variable();
    demo_atomic();
    demo_async();
    demo_promise();

    std::cout << "\nAll concurrency demos completed.\n";
    return 0;
}

// =============================================================
// CONCURRENCY CHEAT SHEET
// =============================================================
// std::thread          → launch a function in a new thread
// t.join()             → wait for thread to finish
// std::mutex           → mutual exclusion lock
// std::lock_guard      → RAII mutex lock (preferred for simple locking)
// std::unique_lock     → flexible lock (deferred, try, timed)
// std::condition_variable → wait/notify between threads
// std::atomic<T>       → lock-free atomic variable (int, bool, ptr)
// std::async           → launch a task, get a future
// std::future<T>       → get result from async task
// std::promise<T>      → set a result for a future from another thread
//
// RULES:
// Never access shared data without synchronization.
// Prefer std::atomic for counters/flags.
// Prefer std::async over raw threads for parallelism.
// Always join or detach every thread.
// =============================================================
