#pragma once

#include <stdexcept>
#include <string>
#include <utility>

#include "models/isbn.h"
#include "models/money.h"

inline constexpr int LOW_STOCK_LIMIT = 3;

class Book {
public:
    Book(const std::string &isbn, std::string title, std::string author, std::string category,
         Cents price, int quantity)
        : isbn(normalizeIsbn(isbn)), title(std::move(title)), author(std::move(author)),
          category(std::move(category))
    {
        if (this->title.empty())
            throw std::invalid_argument("Title is empty");

        setPrice(price);
        setQuantity(quantity);
    }

    const std::string &getIsbn() const { return isbn; }
    const std::string &getTitle() const { return title; }
    const std::string &getAuthor() const { return author; }
    const std::string &getCategory() const { return category; }
    Cents getPrice() const { return price; }
    int getQuantity() const { return quantity; }
    bool isLowStock() const { return quantity <= LOW_STOCK_LIMIT; }

    void setPrice(Cents newPrice)
    {
        if (newPrice < 0)
            throw std::invalid_argument("Price cannot be negative");

        price = newPrice;
    }

    void setQuantity(int newQuantity)
    {
        if (newQuantity < 0)
            throw std::invalid_argument("Quantity cannot be negative");

        quantity = newQuantity;
    }

private:
    std::string isbn;
    std::string title;
    std::string author;
    std::string category;
    Cents price = 0;
    int quantity = 0;
};
