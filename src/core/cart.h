#pragma once

#include <algorithm>
#include <stdexcept>
#include <vector>

#include "models/book.h"
#include "models/order-item.h"

class Cart {
public:
    void add(const Book &book, int quantity)
    {
        if (quantity <= 0)
            throw std::invalid_argument("Quantity must be positive");
        if (quantityOf(book.getIsbn()) + quantity > book.getQuantity())
            throw std::runtime_error("Not enough stock");

        auto existing = std::find_if(items.begin(), items.end(), [&](const OrderItem &item) {
            return item.getIsbn() == book.getIsbn();
        });
        if (existing != items.end()) {
            existing->addQuantity(quantity);
            return;
        }

        items.emplace_back(book.getIsbn(), book.getTitle(), book.getPrice(), quantity);
    }

    void remove(std::size_t index)
    {
        if (index >= items.size())
            throw std::out_of_range("No such item in the sale");

        items.erase(items.begin() + static_cast<long>(index));
    }

    void clear() { items.clear(); }

    bool isEmpty() const { return items.empty(); }
    const std::vector<OrderItem> &getItems() const { return items; }

    Cents getTotal() const
    {
        Cents total = 0;
        for (const OrderItem &item : items)
            total += item.getTotal();

        return total;
    }

private:
    std::vector<OrderItem> items;

    int quantityOf(const std::string &isbn) const
    {
        int quantity = 0;
        for (const OrderItem &item : items)
            if (item.getIsbn() == isbn)
                quantity += item.getQuantity();

        return quantity;
    }
};
