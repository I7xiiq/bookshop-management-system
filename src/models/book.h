#pragma once
#include <cctype>
#include <stdexcept>
#include <string>
using namespace std;

const int LOW_STOCK_LIMIT = 3;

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
        if (t.empty()) throw invalid_argument("Title is empty");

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
    bool isLowStock() const    { return quantity <= LOW_STOCK_LIMIT; }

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
