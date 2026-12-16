#include "storage/storage-manager.h"
#include <filesystem>
#include <fstream>
#include <sstream>

vector<string> StorageManager::split(string line, int expected)
{
    vector<string> parts;
    string part;
    stringstream ss(line);
    while (getline(ss, part, '|'))
        parts.push_back(part);
    if ((int)parts.size() != expected) throw runtime_error("wrong number of fields");
    return parts;
}

string StorageManager::where(string file, int lineNumber)
{
    return file + " line " + to_string(lineNumber) + ": ";
}

void StorageManager::replaceWithTemp(string path)
{
    filesystem::rename(path + ".tmp", path);
}

void StorageManager::load(string dir, Inventory &inv, vector<Customer> &customers, vector<Order> &sales)
{
    string line;
    int lineNumber = 0;
    ifstream books(dir + "books.txt");
    while (getline(books, line)) {
        lineNumber++;
        if (line.empty()) continue;
        try {
            vector<string> p = split(line, 6);
            inv.addBook(Book(p[0], p[1], p[2], p[3], stod(p[4]), stoi(p[5])));
        }
        catch (const exception &e) { throw runtime_error(where("books.txt", lineNumber) + e.what()); }
    }

    lineNumber = 0;
    ifstream people(dir + "customers.txt");
    while (getline(people, line)) {
        lineNumber++;
        if (line.empty()) continue;
        try {
            vector<string> p = split(line, 3);
            customers.push_back(Customer(stoi(p[0]), p[1], p[2]));
        }
        catch (const exception &e) { throw runtime_error(where("customers.txt", lineNumber) + e.what()); }
    }

    lineNumber = 0;
    ifstream file(dir + "sales.txt");
    while (getline(file, line)) {
        lineNumber++;
        if (line.empty()) continue;
        try {
            vector<string> p = split(line, 7);
            int number = stoi(p[0]);
            if (sales.empty() || sales.back().getNumber() != number)
                sales.push_back(Order(number, stoi(p[1]), p[2]));
            sales.back().addItem(OrderItem(p[3], p[4], stod(p[5]), stoi(p[6])));
        }
        catch (const exception &e) { throw runtime_error(where("sales.txt", lineNumber) + e.what()); }
    }
}

// Each file is written to a .tmp copy first, then renamed over the real file,
// so a crash while saving never leaves a half-written file.
void StorageManager::save(string dir, const Inventory &inv, const vector<Customer> &customers, const vector<Order> &sales)
{
    ofstream books(dir + "books.txt.tmp");
    for (Book b : inv.getBooks())
        books << b.getIsbn() << '|' << b.getTitle() << '|' << b.getAuthor() << '|'
              << b.getCategory() << '|' << b.getPrice() << '|' << b.getQuantity() << '\n';
    books.close();
    replaceWithTemp(dir + "books.txt");

    ofstream people(dir + "customers.txt.tmp");
    for (Customer c : customers)
        people << c.getId() << '|' << c.getName() << '|' << c.getPhone() << '\n';
    people.close();
    replaceWithTemp(dir + "customers.txt");

    ofstream file(dir + "sales.txt.tmp");
    for (Order o : sales)
        for (OrderItem it : o.getItems())
            file << o.getNumber() << '|' << o.getCustomerId() << '|' << o.getDate() << '|'
                 << it.getIsbn() << '|' << it.getTitle() << '|' << it.getPrice() << '|'
                 << it.getQuantity() << '\n';
    file.close();
    replaceWithTemp(dir + "sales.txt");
}
