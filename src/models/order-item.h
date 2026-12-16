#pragma once

#include <stdexcept>
#include <string>
#include <utility>

#include "models/money.h"

class OrderItem {
public:
    OrderItem(std::string isbn, std::string title, Cents price, int quantity)
        : isbn(std::move(isbn)), title(std::move(title)), price(price)
    {
        addQuantity(quantity);
    }

    const std::string &getIsbn() const { return isbn; }
    const std::string &getTitle() const { return title; }
    Cents getPrice() const { return price; }
    int getQuantity() const { return quantity; }
    Cents getTotal() const { return price * quantity; }

    void addQuantity(int extra)
    {
        if (extra <= 0)
            throw std::invalid_argument("Quantity must be positive");

        quantity += extra;
    }

private:
    std::string isbn;
    std::string title;
    Cents price;
    int quantity = 0;
};
