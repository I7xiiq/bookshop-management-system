#pragma once
#include <fstream>
#include <sstream>
#include "Inventory.h"

// Saves and loads data. Each line is one record, fields separated by |
class StorageManager {
private:
    static vector<string> split(string line)
    {
        vector<string> parts;
        string part;
        stringstream ss(line);
        while (getline(ss, part, '|'))
            parts.push_back(part);
        parts.resize(7);
        return parts;
    }

public:
    static void load(string dir, Inventory &inv, vector<Customer> &customers, vector<Order> &sales)
    {
        string line;
        ifstream books(dir + "books.txt");
        while (getline(books, line)) {
            vector<string> p = split(line);
            try { inv.addBook(Book(p[0], p[1], p[2], p[3], stod(p[4]), stoi(p[5]))); }
            catch (const exception &) {}   // skip a bad line
        }

        ifstream people(dir + "customers.txt");
        while (getline(people, line)) {
            vector<string> p = split(line);
            try { customers.push_back(Customer(stoi(p[0]), p[1], p[2])); }
            catch (const exception &) {}
        }

        ifstream file(dir + "sales.txt");
        string lastNumber;
        while (getline(file, line)) {
            vector<string> p = split(line);
            try {
                OrderItem item(p[3], p[4], stod(p[5]), stoi(p[6]));
                if (p[0] != lastNumber) {
                    sales.push_back(Order(stoi(p[1]), p[2]));
                    lastNumber = p[0];
                }
                sales.back().addItem(item);
            }
            catch (const exception &) {}
        }
    }

    static void save(string dir, const Inventory &inv, const vector<Customer> &customers, const vector<Order> &sales)
    {
        ofstream books(dir + "books.txt");
        books.precision(10);
        for (Book b : inv.getBooks())
            books << b.getIsbn() << '|' << b.getTitle() << '|' << b.getAuthor() << '|'
                  << b.getCategory() << '|' << b.getPrice() << '|' << b.getQuantity() << '\n';

        ofstream people(dir + "customers.txt");
        for (Customer c : customers)
            people << c.getId() << '|' << c.getName() << '|' << c.getPhone() << '\n';

        ofstream file(dir + "sales.txt");
        file.precision(10);
        for (int i = 0; i < sales.size(); i++)
            for (OrderItem it : sales[i].getItems())
                file << i + 1 << '|' << sales[i].getCustomerId() << '|' << sales[i].getDate() << '|'
                     << it.getIsbn() << '|' << it.getTitle() << '|'
                     << it.getTotal() / it.getQuantity() << '|' << it.getQuantity() << '\n';
    }
};