#pragma once
#include <vector>
#include "models/book.h"
#include "models/order-item.h"

class Cart {
private:
    vector<OrderItem> items;

    int findIndex(string isbn) const
    {
        for (int i = 0; i < (int)items.size(); i++)
            if (items[i].getIsbn() == isbn)
                return i;
        return -1;
    }

public:
    void add(Book book, int q)
    {
        int i = findIndex(book.getIsbn());
        int inCart = (i == -1) ? 0 : items[i].getQuantity();
        if (inCart + q > book.getQuantity()) throw runtime_error("Not enough stock");

        if (i == -1) items.push_back(OrderItem(book.getIsbn(), book.getTitle(), book.getPrice(), q));
        else items[i].addQuantity(q);
    }

    void remove(int index)
    {
        if (index < 0 || index >= (int)items.size()) throw runtime_error("Select an item first");
        items.erase(items.begin() + index);
    }

    void clear()   { items.clear(); }
    bool isEmpty() const { return items.empty(); }

    vector<OrderItem> getItems() const { return items; }

    double getTotal() const
    {
        double total = 0;
        for (OrderItem item : items)
            total += item.getTotal();
        return total;
    }
};
