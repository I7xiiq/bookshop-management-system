#pragma once
#include <cctype>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

// ---------- Book ----------
class Book {
private:
    string isbn, title, author, category;
    double price;
    int quantity;

public:
    Book(string i, string t, string a, string c, double p, int q)
    {
        int digits = 0;
        for (char ch : i) {
            if (isdigit(ch) || ch == 'X') digits++;
            else if (ch != '-') throw invalid_argument("Invalid ISBN");
        }
        if (digits != 10 && digits != 13) throw invalid_argument("Invalid ISBN");
        if (t.empty())       throw invalid_argument("Title is empty");
        isbn = i;
        title = t;
        author = a;
        category = c;
        setPrice(p);
        setQuantity(q);
    }

    string getIsbn() const     { return isbn; }
    string getTitle() const    { return title; }
    string getAuthor() const   { return author; }
    string getCategory() const { return category; }
    double getPrice() const    { return price; }
    int getQuantity() const    { return quantity; }

    void setPrice(double p)
    {
        if (p < 0) throw invalid_argument("Price cannot be negative");
        price = p;
    }

    void setQuantity(int q)
    {
        if (q < 0) throw invalid_argument("Quantity cannot be negative");
        quantity = q;
    }
};

// ---------- Customer ----------
class Customer {
private:
    int id;
    string name, phone;

public:
    Customer(int i, string n, string p)
    {
        if (n.empty()) throw invalid_argument("Name is empty");
        id = i;
        name = n;
        phone = p;
    }

    int getId() const       { return id; }
    string getName() const  { return name; }
    string getPhone() const { return phone; }
};

// ---------- OrderItem: one book in a sale ----------
class OrderItem {
private:
    string isbn, title;
    double price;
    int quantity;

public:
    OrderItem(string i, string t, double p, int q)
    {
        if (q <= 0) throw invalid_argument("Quantity must be positive");
        isbn = i;
        title = t;
        price = p;
        quantity = q;
    }

    string getIsbn() const   { return isbn; }
    string getTitle() const  { return title; }
    int getQuantity() const  { return quantity; }
    double getTotal() const  { return price * quantity; }
};

// ---------- Order: a full sale ----------
class Order {
private:
    int customerId;
    string date;
    vector<OrderItem> items;

public:
    Order(int id, string d)
    {
        customerId = id;
        date = d;
    }

    void addItem(OrderItem item) { items.push_back(item); }

    int getCustomerId() const          { return customerId; }
    string getDate() const             { return date; }
    vector<OrderItem> getItems() const { return items; }

    double getTotal() const
    {
        double total = 0;
        for (OrderItem item : items)
            total += item.getTotal();
        return total;
    }
};