#pragma once

#include <string>
#include <utility>
#include <vector>

#include "models/order-item.h"

class Order {
public:
    Order(int number, int customerId, std::string date)
        : number(number), customerId(customerId), date(std::move(date))
    {
    }

    void addItem(const OrderItem &item) { items.push_back(item); }

    int getNumber() const { return number; }
    int getCustomerId() const { return customerId; }
    const std::string &getDate() const { return date; }
    const std::vector<OrderItem> &getItems() const { return items; }

    Cents getTotal() const
    {
        Cents total = 0;
        for (const OrderItem &item : items)
            total += item.getTotal();

        return total;
    }

private:
    int number;
    int customerId;
    std::string date;
    std::vector<OrderItem> items;
};
