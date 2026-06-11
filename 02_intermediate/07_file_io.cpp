// =============================================================
// TOPIC: File I/O
// =============================================================
// What you will learn:
//   - Writing to files (ofstream)
//   - Reading from files (ifstream)
//   - Reading/writing simultaneously (fstream)
//   - Text files vs binary files
//   - Reading line by line
//   - Reading word by word
//   - Reading structured data (CSV parsing)
//   - File positions: seekg, seekp, tellg
//   - String streams (istringstream, ostringstream)
//   - RAII file handling — files close automatically
//
// Compile:  g++ -std=c++17 07_file_io.cpp -o fileio
// Run:      ./fileio
// =============================================================

#include <iostream>
#include <fstream>      // ifstream, ofstream, fstream
#include <sstream>      // istringstream, ostringstream
#include <string>
#include <vector>
#include <stdexcept>

// =============================================================
// HELPER STRUCT
// =============================================================
struct Student {
    std::string name;
    int age;
    double gpa;

    void print() const {
        std::cout << "  Name: " << name << ", Age: " << age
                  << ", GPA: " << gpa << "\n";
    }
};

// =============================================================
// 1. WRITING A TEXT FILE
// =============================================================
void demo_write_text() {
    std::cout << "=== WRITING TEXT FILE ===\n";

    // ofstream: output file stream
    // std::ios::out    = write mode (default)
    // std::ios::app    = append mode (don't overwrite)
    // std::ios::trunc  = truncate (overwrite, default with out)
    std::ofstream file("/tmp/demo.txt");

    if (!file.is_open()) {
        std::cerr << "ERROR: Could not open file for writing\n";
        return;
    }

    file << "Line 1: Hello, File!\n";
    file << "Line 2: Writing numbers: " << 42 << " and " << 3.14 << "\n";
    file << "Line 3: The quick brown fox.\n";
    file << "Line 4: C++ file I/O is straightforward.\n";

    // File closes automatically when 'file' goes out of scope (RAII)
    std::cout << "Written to /tmp/demo.txt\n";
}

// =============================================================
// 2. READING A TEXT FILE — line by line
// =============================================================
void demo_read_lines() {
    std::cout << "\n=== READING LINES ===\n";

    std::ifstream file("/tmp/demo.txt");

    if (!file.is_open()) {
        std::cerr << "ERROR: Could not open /tmp/demo.txt\n";
        return;
    }

    std::string line;
    int line_num = 1;
    while (std::getline(file, line)) {  // reads one line at a time (strips '\n')
        std::cout << "[" << line_num++ << "] " << line << "\n";
    }
}

// =============================================================
// 3. READING WORD BY WORD
// =============================================================
void demo_read_words() {
    std::cout << "\n=== READING WORDS ===\n";

    std::ifstream file("/tmp/demo.txt");
    if (!file.is_open()) return;

    std::string word;
    int count = 0;
    while (file >> word) {  // >> skips whitespace, reads until next whitespace
        count++;
    }
    std::cout << "Word count: " << count << "\n";
}

// =============================================================
// 4. WRITING / READING STRUCTURED DATA (CSV)
// =============================================================
void demo_csv_write() {
    std::cout << "\n=== WRITING CSV ===\n";
    std::ofstream file("/tmp/students.csv");
    if (!file.is_open()) return;

    // Header row
    file << "name,age,gpa\n";

    std::vector<Student> students = {
        {"Alice", 20, 3.8},
        {"Bob",   22, 3.2},
        {"Carol", 21, 3.9},
        {"Dave",  23, 2.7},
    };

    for (const auto& s : students) {
        file << s.name << "," << s.age << "," << s.gpa << "\n";
    }
    std::cout << "Written " << students.size() << " students to /tmp/students.csv\n";
}

void demo_csv_read() {
    std::cout << "\n=== READING CSV ===\n";
    std::ifstream file("/tmp/students.csv");
    if (!file.is_open()) return;

    std::string line;
    std::getline(file, line); // skip header row

    std::vector<Student> students;
    while (std::getline(file, line)) {
        // Parse CSV line using istringstream
        std::istringstream ss(line);
        Student s;
        std::string token;

        std::getline(ss, s.name, ',');  // read until ','
        std::getline(ss, token, ',');
        s.age = std::stoi(token);
        std::getline(ss, token, ',');
        s.gpa = std::stod(token);

        students.push_back(s);
    }

    std::cout << "Read " << students.size() << " students:\n";
    for (const auto& s : students) s.print();
}

// =============================================================
// 5. APPEND TO FILE
// =============================================================
void demo_append() {
    std::cout << "\n=== APPEND TO FILE ===\n";
    // std::ios::app — open for appending, never truncates
    std::ofstream file("/tmp/demo.txt", std::ios::app);
    if (!file.is_open()) return;

    file << "Line 5: Appended after the fact.\n";
    std::cout << "Appended a new line.\n";
}

// =============================================================
// 6. BINARY FILES
// =============================================================
void demo_binary() {
    std::cout << "\n=== BINARY FILE ===\n";

    // Write raw integers as binary (no text conversion)
    std::ofstream out("/tmp/numbers.bin", std::ios::binary);
    if (!out.is_open()) return;

    int data[] = {10, 20, 30, 40, 50};
    // write(pointer to data, number of BYTES)
    out.write(reinterpret_cast<const char*>(data), sizeof(data));
    out.close();

    // Read them back
    std::ifstream in("/tmp/numbers.bin", std::ios::binary);
    if (!in.is_open()) return;

    int read_back[5];
    in.read(reinterpret_cast<char*>(read_back), sizeof(read_back));

    std::cout << "Binary read: ";
    for (int x : read_back) std::cout << x << " ";
    std::cout << "\n";
}

// =============================================================
// 7. FILE POSITION — seekg, tellg
// =============================================================
void demo_seek() {
    std::cout << "\n=== FILE POSITION (SEEK) ===\n";
    std::ifstream file("/tmp/demo.txt");
    if (!file.is_open()) return;

    // Get file size using seek
    file.seekg(0, std::ios::end);  // seek to end
    std::streampos size = file.tellg(); // get position (= file size)
    std::cout << "File size: " << size << " bytes\n";

    // Seek back to the beginning
    file.seekg(0, std::ios::beg);
    std::string first_line;
    std::getline(file, first_line);
    std::cout << "First line: " << first_line << "\n";

    // Read the entire file into a string
    file.seekg(0, std::ios::beg);
    std::string content((std::istreambuf_iterator<char>(file)),
                         std::istreambuf_iterator<char>());
    std::cout << "Total chars read: " << content.length() << "\n";
}

// =============================================================
// 8. STRING STREAMS — in-memory I/O
// =============================================================
void demo_stringstream() {
    std::cout << "\n=== STRING STREAMS ===\n";

    // ostringstream: build a string like cout builds output
    std::ostringstream oss;
    oss << "Value: " << 42 << ", Pi: " << 3.14159 << ", Flag: " << true;
    std::string result = oss.str();
    std::cout << "Built string: " << result << "\n";

    // istringstream: parse a string like you'd read a file
    std::string data = "Alice 25 3.85 computer_science";
    std::istringstream iss(data);

    std::string name, major;
    int age;
    double gpa;
    iss >> name >> age >> gpa >> major;

    std::cout << "Parsed: " << name << ", " << age << ", " << gpa << ", " << major << "\n";

    // Useful for splitting a string by delimiter
    std::cout << "Split by comma: ";
    std::string csv_line = "one,two,three,four";
    std::istringstream csv_stream(csv_line);
    std::string token;
    while (std::getline(csv_stream, token, ',')) {
        std::cout << "[" << token << "] ";
    }
    std::cout << "\n";

    // Converting types
    std::string num_str = "3.14159";
    std::istringstream convert(num_str);
    double pi;
    convert >> pi;
    std::cout << "Parsed double: " << pi << "\n";
}

// =============================================================
// 9. ERROR HANDLING WITH FILES
// =============================================================
void demo_error_handling() {
    std::cout << "\n=== ERROR HANDLING ===\n";

    std::ifstream file("/tmp/nonexistent_file.txt");

    if (!file) { // same as !file.is_open()
        std::cerr << "File does not exist — handled gracefully\n";
        return;
    }

    // Check state bits
    // file.good()  — no errors, no EOF
    // file.eof()   — end of file reached
    // file.fail()  — logical error (e.g., wrong format)
    // file.bad()   — hardware/OS level error

    // Enable exceptions (throws instead of silent failure)
    std::ifstream file2;
    file2.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    try {
        file2.open("/tmp/nonexistent.txt");
    } catch (const std::ios_base::failure& e) {
        std::cout << "Caught file exception: " << e.what() << "\n";
    }
}

// =============================================================
// MAIN
// =============================================================
int main() {
    demo_write_text();
    demo_read_lines();
    demo_read_words();
    demo_csv_write();
    demo_csv_read();
    demo_append();
    demo_read_lines(); // read again to see the appended line
    demo_binary();
    demo_seek();
    demo_stringstream();
    demo_error_handling();

    std::cout << "\nDone. Files created in /tmp/\n";
    return 0;
}

// =============================================================
// SUMMARY
// =============================================================
// ofstream       → write to file
// ifstream       → read from file
// fstream        → read and write
// std::ios::app  → append mode
// std::ios::binary → binary mode (no text conversion)
// getline()      → read a full line
// >>             → read whitespace-delimited tokens
// seekg/seekp    → move read/write position
// tellg/tellp    → get current position
// ostringstream  → build strings with stream operators
// istringstream  → parse strings with stream operators
// =============================================================
