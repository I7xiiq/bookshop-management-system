#pragma once
#include <stdexcept>
#include <string>
using namespace std;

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

    string getIsbn() const  { return isbn; }
    string getTitle() const { return title; }
    double getPrice() const { return price; }
    int getQuantity() const { return quantity; }
    double getTotal() const { return price * quantity; }

    void addQuantity(int q)
    {
        if (q <= 0) throw invalid_argument("Quantity must be positive");
        quantity += q;
    }
};
