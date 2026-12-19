// Single-user catalogue. Run from the folder where books.txt should live.
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>

namespace fs = std::filesystem;
using std::string;

struct Book {
    string title;
    string author;
};
using Catalogue = std::map<int, Book>;
const fs::path database = "books.txt";
const fs::path temporary = "books.txt.tmp";

string trim(const string& text) {
    const auto start = text.find_first_not_of(" \t\r\n");
    if (start == string::npos) return {};
    return text.substr(start, text.find_last_not_of(" \t\r\n") - start + 1);
}

string lower(string text) {
    for (char& ch : text)
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    return text;
}

bool valid(const string& value) {
    return !trim(value).empty() && value.size() <= 160 &&
           value.find_first_of("\r\n\t") == string::npos;
}

struct EndOfInput {};

string prompt(const string& label) {
    std::cout << label;
    string value;
    if (!std::getline(std::cin, value)) throw EndOfInput{};
    return trim(value);
}

int number(const string& label, int minimum, int maximum) {
    while (true) {
        std::istringstream input(prompt(label));
        int result;
        char extra;
        if ((input >> result) && !(input >> extra) &&
            result >= minimum && result <= maximum) return result;
        std::cout << "Enter a whole number from " << minimum << " to " << maximum << ".\n";
    }
}

string field(const string& label, const string& previous = "") {
    while (true) {
        string value = prompt(label);
        if (value.empty() && !previous.empty()) return previous;
        if (valid(value)) return value;
        std::cout << "Use 1-160 bytes of text without tabs.\n";
    }
}

// Each line stores an ID and two quoted strings. Quotes and slashes are escaped.
Catalogue load() {
    Catalogue books;
    if (!fs::exists(database)) return books;
    if (!fs::is_regular_file(database)) throw std::runtime_error("Expected a books.txt file.");
    std::ifstream file(database);
    if (!file) throw std::runtime_error("Cannot open books.txt.");
    string line;
    int row = 0;
    while (std::getline(file, line)) {
        ++row;
        std::istringstream in(line);
        int id;
        Book book;
        char extra;
        if (!(in >> id >> std::ws) || in.peek() != '"' ||
            !(in >> std::quoted(book.title) >> std::ws) || in.peek() != '"' ||
            !(in >> std::quoted(book.author)) || (in >> extra) ||
            id < 1 || id > 999999 || !valid(book.title) || !valid(book.author) ||
            books.count(id)) {
            throw std::runtime_error("Invalid or duplicate record on line " + std::to_string(row));
        }
        books.emplace(id, book);
    }
    if (file.bad()) throw std::runtime_error("Read failure.");
    return books;
}

// Write a complete replacement before touching the previous catalogue.
void save(const Catalogue& books) {
    std::ofstream out(temporary);
    if (!out) throw std::runtime_error("Cannot create temporary file.");
    for (const auto& [id, book] : books)
        out << id << ' ' << std::quoted(book.title) << ' ' << std::quoted(book.author) << '\n';
    out.close();
    if (!out) throw std::runtime_error("Write failed. Check disk space.");
    fs::rename(temporary, database);
}

void show(const Catalogue& books, const string& query = "") {
    bool found = false;
    const string key = lower(query);
    for (const auto& [id, book] : books) {
        if (key.empty() || std::to_string(id) == key ||
            lower(book.title).find(key) != string::npos ||
            lower(book.author).find(key) != string::npos) {
            std::cout << id << " | " << book.title << " | " << book.author << '\n';
            found = true;
        }
    }
    if (!found) std::cout << (books.empty() ? "Catalogue empty.\n" : "No matches.\n");
}

int main() {
    try {
        auto books = load();
        while (true) {
            std::cout << "\nLIBRARY\n1 Add   2 List   3 Search   4 Update   5 Delete   0 Exit\n";
            int choice = number("Choice: ", 0, 5);
            if (choice == 0) break;
            if (choice == 2) {
                show(books);
                continue;
            }
            if (choice == 3) {
                show(books, field("ID, title or author: "));
                continue;
            }
            int id = number("Book ID: ", 1, 999999);
            auto it = books.find(id);
            if (choice == 1) {
                if (it != books.end()) {
                    std::cout << "ID already exists.\n";
                    continue;
                }
                Book book{field("Title: "), field("Author: ")};
                books.emplace(id, book);
            } else {
                if (it == books.end()) {
                    std::cout << "Book not found.\n";
                    continue;
                }
                Book& book = it->second;
                std::cout << book.title << " | " << book.author << '\n';
                if (choice == 4) {
                    book.title = field("Title (Enter keeps current): ", book.title);
                    book.author = field("Author (Enter keeps current): ", book.author);
                } else {
                    if (lower(prompt("Delete this book? [y/N] ")) != "y") {
                        std::cout << "Cancelled.\n";
                        continue;
                    }
                    books.erase(it);
                }
            }
            save(books);
            std::cout << "Saved.\n";
        }
    } catch (const EndOfInput&) {
        std::cout << "\nInput ended. Last unfinished action discarded.\n";
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\nStopped without replacing saved records.\n";
        return 1;
    }
}
