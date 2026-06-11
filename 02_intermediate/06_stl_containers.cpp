// =============================================================
// TOPIC: STL Containers
// =============================================================
// What you will learn:
//   - vector  — dynamic array, O(1) random access
//   - list    — doubly-linked list, O(1) insert/erase anywhere
//   - deque   — double-ended queue
//   - map     — sorted key-value pairs (BST)
//   - unordered_map — hash map, O(1) average lookup
//   - set     — sorted unique values
//   - unordered_set — hash set, O(1) average lookup
//   - stack / queue / priority_queue — adapter containers
//   - STL algorithms with containers
//   - Choosing the right container
//
// Compile:  g++ -std=c++17 06_stl_containers.cpp -o stl
// Run:      ./stl
// =============================================================

#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <deque>
#include <map>
#include <unordered_map>
#include <set>
#include <unordered_set>
#include <stack>
#include <queue>
// priority_queue is in <queue>
#include <algorithm>     // sort, find, count, transform, etc.
#include <numeric>       // accumulate, iota
#include <functional>    // std::greater

// Helper to print any iterable
template<typename Container>
void print(const std::string& label, const Container& c) {
    std::cout << label << ": { ";
    for (const auto& e : c) std::cout << e << " ";
    std::cout << "}\n";
}

int main() {

    // ----------------------------------------------------------
    // 1. std::vector — USE MOST OFTEN
    // ----------------------------------------------------------
    // Contiguous memory, cache-friendly, random access O(1),
    // amortized O(1) push_back, O(n) insert/erase in middle.
    std::cout << "=== VECTOR ===\n";
    std::vector<int> v = {3, 1, 4, 1, 5, 9, 2, 6};

    // Size and capacity
    std::cout << "size=" << v.size() << ", capacity=" << v.capacity() << "\n";
    v.reserve(20); // pre-allocate to avoid reallocations
    std::cout << "after reserve: capacity=" << v.capacity() << "\n";

    // Insert/erase
    v.insert(v.begin() + 2, 99); // insert 99 at index 2
    v.erase(v.begin() + 2);      // erase it back

    // Algorithm: sort, unique, erase pattern to remove duplicates
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());
    print("sorted unique", v);

    // Accumulate (sum)
    int sum = std::accumulate(v.begin(), v.end(), 0);
    std::cout << "sum=" << sum << "\n";

    // Transform: square each element into a new vector
    std::vector<int> squares;
    std::transform(v.begin(), v.end(), std::back_inserter(squares),
                   [](int x) { return x * x; });
    print("squares", squares);

    // ----------------------------------------------------------
    // 2. std::list — doubly-linked list
    // ----------------------------------------------------------
    // O(1) insert/erase anywhere (if you have an iterator).
    // No random access (no []).  NOT cache-friendly.
    // Use when you frequently insert/erase in the middle.
    std::cout << "\n=== LIST ===\n";
    std::list<int> lst = {10, 20, 30, 40, 50};
    print("list", lst);

    auto it = std::find(lst.begin(), lst.end(), 30);
    lst.insert(it, 99); // O(1) insert before 30
    print("after insert 99 before 30", lst);

    lst.erase(it);       // erase the element at iterator (30)
    print("after erase 30", lst);

    lst.push_front(0);
    lst.push_back(60);
    print("push front/back", lst);

    // list has its own sort (can't use std::sort — no random access)
    lst.sort();
    print("sorted", lst);

    lst.remove(99);      // remove all elements equal to 99
    print("after remove(99)", lst);

    // ----------------------------------------------------------
    // 3. std::deque — double-ended queue
    // ----------------------------------------------------------
    // O(1) push/pop at both ends. O(1) random access (but slower than vector).
    // Use for queues where you push/pop from both ends.
    std::cout << "\n=== DEQUE ===\n";
    std::deque<int> dq = {3, 4, 5};
    dq.push_front(2);  // O(1)
    dq.push_front(1);  // O(1)
    dq.push_back(6);   // O(1)
    print("deque", dq);
    dq.pop_front();
    dq.pop_back();
    print("after pop front/back", dq);

    // ----------------------------------------------------------
    // 4. std::map — sorted key-value pairs
    // ----------------------------------------------------------
    // Keys are always sorted (uses BST internally).
    // O(log n) insert, erase, find.  Key must be comparable.
    std::cout << "\n=== MAP ===\n";
    std::map<std::string, int> word_count;

    // Insertion (operator[] creates key with default value if missing)
    std::string words[] = {"apple", "banana", "apple", "cherry", "banana", "apple"};
    for (const auto& w : words) word_count[w]++;

    // Iteration is always in sorted key order
    for (const auto& [word, count] : word_count) { // C++17 structured bindings
        std::cout << word << ": " << count << "\n";
    }

    // Safe lookup with .find() (doesn't create key if missing)
    auto found = word_count.find("banana");
    if (found != word_count.end()) {
        std::cout << "Found banana: " << found->second << "\n";
    }

    // at() throws std::out_of_range if key doesn't exist
    std::cout << "cherry count: " << word_count.at("cherry") << "\n";

    // Check existence
    std::cout << "has 'grape': " << std::boolalpha << (word_count.count("grape") > 0) << "\n";

    // ----------------------------------------------------------
    // 5. std::unordered_map — hash map
    // ----------------------------------------------------------
    // O(1) average insert/find (no ordering guarantee).
    // Prefer over map when you don't need sorted order and speed matters.
    std::cout << "\n=== UNORDERED_MAP ===\n";
    std::unordered_map<std::string, std::string> capitals;
    capitals["France"]  = "Paris";
    capitals["Germany"] = "Berlin";
    capitals["Japan"]   = "Tokyo";
    capitals["USA"]     = "Washington D.C.";

    std::cout << "Capital of Japan: " << capitals["Japan"] << "\n";

    // emplace: construct in-place (more efficient than insert)
    capitals.emplace("Italy", "Rome");

    std::cout << "All capitals (unordered):\n";
    for (const auto& [country, capital] : capitals) {
        std::cout << "  " << country << " -> " << capital << "\n";
    }

    // ----------------------------------------------------------
    // 6. std::set — sorted unique values
    // ----------------------------------------------------------
    // O(log n) insert/find/erase. Automatically sorted, no duplicates.
    std::cout << "\n=== SET ===\n";
    std::set<int> s = {5, 2, 8, 1, 9, 3, 2, 5}; // duplicates ignored
    print("set (sorted, unique)", s);

    s.insert(7);
    s.erase(3);
    print("after insert 7, erase 3", s);

    std::cout << "Contains 8: " << (s.count(8) > 0) << "\n"; // O(log n)
    std::cout << "Contains 4: " << (s.count(4) > 0) << "\n";

    // Set operations
    std::set<int> a = {1, 2, 3, 4, 5};
    std::set<int> b = {3, 4, 5, 6, 7};
    std::vector<int> intersection, union_set, diff;

    std::set_intersection(a.begin(), a.end(), b.begin(), b.end(),
                          std::back_inserter(intersection));
    std::set_union(a.begin(), a.end(), b.begin(), b.end(),
                   std::back_inserter(union_set));
    std::set_difference(a.begin(), a.end(), b.begin(), b.end(),
                        std::back_inserter(diff));

    print("A ∩ B", intersection);
    print("A ∪ B", union_set);
    print("A - B", diff);

    // ----------------------------------------------------------
    // 7. STACK — LIFO adapter
    // ----------------------------------------------------------
    std::cout << "\n=== STACK (LIFO) ===\n";
    std::stack<std::string> stk;
    stk.push("first");
    stk.push("second");
    stk.push("third");

    while (!stk.empty()) {
        std::cout << stk.top() << "\n"; // LIFO: third, second, first
        stk.pop();
    }

    // Classic use: balanced parentheses checker
    auto is_balanced = [](const std::string& expr) -> bool {
        std::stack<char> st;
        for (char c : expr) {
            if (c == '(' || c == '[' || c == '{') {
                st.push(c);
            } else if (c == ')' || c == ']' || c == '}') {
                if (st.empty()) return false;
                char top = st.top(); st.pop();
                if ((c == ')' && top != '(') ||
                    (c == ']' && top != '[') ||
                    (c == '}' && top != '{')) return false;
            }
        }
        return st.empty();
    };

    std::cout << "({[]}) balanced: " << std::boolalpha << is_balanced("({[]})") << "\n";
    std::cout << "([)]  balanced: " << is_balanced("([)]") << "\n";

    // ----------------------------------------------------------
    // 8. QUEUE — FIFO adapter
    // ----------------------------------------------------------
    std::cout << "\n=== QUEUE (FIFO) ===\n";
    std::queue<int> q;
    q.push(10);
    q.push(20);
    q.push(30);

    while (!q.empty()) {
        std::cout << q.front() << " "; // FIFO: 10, 20, 30
        q.pop();
    }
    std::cout << "\n";

    // ----------------------------------------------------------
    // 9. PRIORITY QUEUE — max-heap by default
    // ----------------------------------------------------------
    std::cout << "\n=== PRIORITY QUEUE (HEAP) ===\n";
    std::priority_queue<int> maxheap;
    maxheap.push(3);
    maxheap.push(1);
    maxheap.push(4);
    maxheap.push(1);
    maxheap.push(5);
    maxheap.push(9);

    std::cout << "Max-heap (always pops largest): ";
    while (!maxheap.empty()) {
        std::cout << maxheap.top() << " ";
        maxheap.pop();
    }
    std::cout << "\n";

    // Min-heap: use std::greater
    std::priority_queue<int, std::vector<int>, std::greater<int>> minheap;
    for (int x : {3, 1, 4, 1, 5, 9}) minheap.push(x);
    std::cout << "Min-heap: ";
    while (!minheap.empty()) {
        std::cout << minheap.top() << " ";
        minheap.pop();
    }
    std::cout << "\n";

    return 0;
}

// =============================================================
// CONTAINER SELECTION GUIDE
// =============================================================
// Need fast random access?                → vector
// Frequent insert/erase in the middle?    → list
// Push/pop at both ends?                  → deque
// Sorted key-value pairs, O(log n)?       → map
// Key-value, O(1) average, unsorted?      → unordered_map
// Unique sorted values?                   → set
// Unique values, O(1) average lookup?     → unordered_set
// LIFO (last-in, first-out)?              → stack
// FIFO (first-in, first-out)?             → queue
// Always need the largest/smallest next?  → priority_queue
//
// Default choice: vector. Switch when a specific need arises.
// =============================================================
