#pragma once
#include <vector>
#include "models/order-item.h"

class Order {
private:
    int number, customerId;
    string date;
    vector<OrderItem> items;

public:
    Order(int n, int id, string d)
    {
        number = n;
        customerId = id;
        date = d;
    }

    void addItem(OrderItem item) { items.push_back(item); }

    int getNumber() const              { return number; }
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
