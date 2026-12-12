// Library Management System - OOP + STL + Exceptions + File I/O (CSV)
#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <memory>
#include <string>
#include <vector>
#include <stdexcept>
#include <limits>

// ---------- Custom exceptions ----------
class LibraryError : public std::runtime_error {
public:
    explicit LibraryError(const std::string& m) : std::runtime_error(m) {}
};
class BookNotFound : public LibraryError {
public:
    explicit BookNotFound(int id) : LibraryError("Item ID " + std::to_string(id) + " not found!") {}
};
class AlreadyIssued : public LibraryError {
public:
    AlreadyIssued() : LibraryError("Item is already issued!") {}
};
class NotIssued : public LibraryError {
public:
    NotIssued() : LibraryError("Item was not issued, cannot return!") {}
};

// ---------- Abstract base class (polymorphism) ----------
class Item {
    int id;
    std::string title, author;
    bool issued;
public:
    Item(int i, std::string t, std::string a, bool iss = false)
        : id(i), title(std::move(t)), author(std::move(a)), issued(iss) {}
    virtual ~Item() = default;

    int getId() const { return id; }
    const std::string& getTitle() const { return title; }
    const std::string& getAuthor() const { return author; }
    bool isIssued() const { return issued; }
    void issue()  { if (issued) throw AlreadyIssued(); issued = true; }
    void giveBack() { if (!issued) throw NotIssued(); issued = false; }

    virtual std::string type() const = 0;          // "Book" / "Magazine"
    virtual int loanDays() const = 0;              // polymorphic behaviour
    void display() const {
        std::cout << "[" << type() << "] ID: " << id << " | " << title << " | " << author
                  << " | " << (issued ? "Issued" : "Available")
                  << " | Loan: " << loanDays() << " days\n";
    }
};
class Book : public Item {
public:
    using Item::Item;
    std::string type() const override { return "Book"; }
    int loanDays() const override { return 14; }
};
class Magazine : public Item {
public:
    using Item::Item;
    std::string type() const override { return "Magazine"; }
    int loanDays() const override { return 7; }
};

// ---------- Library: manages items with std::map ----------
class Library {
    std::map<int, std::unique_ptr<Item>> items;
    std::string filename;

    Item& find(int id) {
        auto it = items.find(id);
        if (it == items.end()) throw BookNotFound(id);
        return *it->second;
    }
public:
    explicit Library(std::string file) : filename(std::move(file)) { load(); }

    void add(const std::string& type, int id, const std::string& title, const std::string& author) {
        if (id <= 0) throw LibraryError("ID must be a positive number!");
        if (title.empty() || author.empty()) throw LibraryError("Title and author cannot be empty!");
        if (title.find(',') != std::string::npos || author.find(',') != std::string::npos)
            throw LibraryError("Commas are not allowed in title/author (CSV format)!");
        if (items.count(id)) throw LibraryError("Duplicate ID " + std::to_string(id) + "!");
        if (type == "Magazine") items[id] = std::make_unique<Magazine>(id, title, author);
        else                    items[id] = std::make_unique<Book>(id, title, author);
        save();
    }
    void issue(int id)    { find(id).issue();    save(); }
    void giveBack(int id) { find(id).giveBack(); save(); }

    void list() const {
        std::cout << "\n--- Library Catalog (" << items.size() << " items) ---\n";
        for (const auto& p : items) p.second->display();
    }
    void search(const std::string& key) const {
        bool found = false;
        for (const auto& p : items)
            if (p.second->getTitle().find(key) != std::string::npos ||
                p.second->getAuthor().find(key) != std::string::npos) { p.second->display(); found = true; }
        if (!found) std::cout << "No items match '" << key << "'.\n";
    }

    // CSV format: type,id,title,author,issued(0/1)
    void save() const {
        std::ofstream out(filename);
        if (!out) throw LibraryError("Cannot open file for writing: " + filename);
        for (const auto& p : items) {
            const Item& i = *p.second;
            out << i.type() << "," << i.getId() << "," << i.getTitle() << "," << i.getAuthor() << "," << i.isIssued() << "\n";
        }
        if (!out) throw LibraryError("Write failed: " + filename);
    }
    void load() {
        std::ifstream in(filename);
        if (!in) return;  // first run: no file yet
        std::string line; int lineNo = 0;
        while (std::getline(in, line)) {
            ++lineNo;
            std::stringstream ss(line);
            std::string type, id, title, author, issued;
            if (!(std::getline(ss, type, ',') && std::getline(ss, id, ',') && std::getline(ss, title, ',') &&
                  std::getline(ss, author, ',') && std::getline(ss, issued, ','))) {
                std::cerr << "Skipping malformed line " << lineNo << "\n"; continue;
            }
            try {
                int n = std::stoi(id);
                items[n] = (type == "Magazine") ? std::unique_ptr<Item>(new Magazine(n, title, author, issued == "1"))
                                                : std::unique_ptr<Item>(new Book(n, title, author, issued == "1"));
            } catch (const std::exception&) { std::cerr << "Skipping bad ID on line " << lineNo << "\n"; }
        }
    }
};

// ---------- Console menu ----------
static int readInt(const std::string& prompt) {
    std::cout << prompt;
    int v;
    if (!(std::cin >> v)) { std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); return -1; }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return v;
}
static std::string readLine(const std::string& prompt) {
    std::cout << prompt; std::string s; std::getline(std::cin, s); return s;
}

int main() {
    Library lib("library_books.csv");
    while (true) {
        std::cout << "\n===== LIBRARY MENU =====\n1.Add Book  2.Add Magazine  3.List  4.Search\n"
                     "5.Issue  6.Return  0.Exit\n";
        int ch = readInt("Choice: ");
        try {
            if (ch == 0) { std::cout << "Goodbye! Data saved.\n"; break; }
            else if (ch == 1 || ch == 2) {
                int id = readInt("ID: ");
                std::string t = readLine("Title: "), a = readLine("Author: ");
                lib.add(ch == 1 ? "Book" : "Magazine", id, t, a);
                std::cout << "Added successfully.\n";
            }
            else if (ch == 3) lib.list();
            else if (ch == 4) lib.search(readLine("Search keyword: "));
            else if (ch == 5) { lib.issue(readInt("Item ID to issue: ")); std::cout << "Issued successfully.\n"; }
            else if (ch == 6) { lib.giveBack(readInt("Item ID to return: ")); std::cout << "Returned successfully.\n"; }
            else std::cout << "Invalid choice!\n";
        } catch (const LibraryError& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
    return 0;
}
