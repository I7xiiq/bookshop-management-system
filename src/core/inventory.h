#pragma once

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <string>
#include <vector>

#include "models/book.h"

class Inventory {
public:
    void addBook(const Book &book)
    {
        if (find(book.getIsbn()) != books.end())
            throw std::invalid_argument("This ISBN already exists");

        books.push_back(book);
    }

    const Book &getBook(const std::string &isbn) const { return *require(isbn); }

    void updateBook(const Book &book) { *require(book.getIsbn()) = book; }

    void removeBook(const std::string &isbn) { books.erase(require(isbn)); }

    void sellBook(const std::string &isbn, int quantity)
    {
        auto book = require(isbn);
        if (quantity <= 0)
            throw std::invalid_argument("Quantity must be positive");
        if (quantity > book->getQuantity())
            throw std::runtime_error("Not enough stock for " + book->getTitle());

        book->setQuantity(book->getQuantity() - quantity);
    }

    bool contains(const std::string &isbn) const { return find(isbn) != books.end(); }

    std::vector<Book> search(const std::string &text) const
    {
        std::string query = toLower(text);
        std::vector<Book> matches;
        for (const Book &book : books) {
            std::string searchable = book.getIsbn() + " " + book.getTitle() + " " +
                                     book.getAuthor() + " " + book.getCategory();
            if (toLower(searchable).find(query) != std::string::npos)
                matches.push_back(book);
        }

        return matches;
    }

    const std::vector<Book> &getBooks() const { return books; }

private:
    std::vector<Book> books;

    static std::string toLower(std::string text)
    {
        for (char &ch : text)
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));

        return text;
    }

    std::vector<Book>::const_iterator find(const std::string &isbn) const
    {
        return std::find_if(books.begin(), books.end(),
                            [&](const Book &book) { return book.getIsbn() == isbn; });
    }

    std::vector<Book>::iterator require(const std::string &isbn)
    {
        auto book = std::find_if(books.begin(), books.end(),
                                 [&](const Book &each) { return each.getIsbn() == isbn; });
        if (book == books.end())
            throw std::runtime_error("Book not found");

        return book;
    }

    std::vector<Book>::const_iterator require(const std::string &isbn) const
    {
        auto book = find(isbn);
        if (book == books.end())
            throw std::runtime_error("Book not found");

        return book;
    }
};
