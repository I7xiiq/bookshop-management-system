#pragma once
#include <vector>
#include "models/book.h"

class Inventory {
private:
    vector<Book> books;

    int findIndex(string isbn) const
    {
        for (int i = 0; i < (int)books.size(); i++)
            if (books[i].getIsbn() == isbn)
                return i;
        return -1;
    }

    static string toLowerText(string text)
    {
        for (char &c : text)
            c = tolower(c);
        return text;
    }

public:
    void addBook(Book book)
    {
        if (findIndex(book.getIsbn()) != -1)
            throw invalid_argument("This ISBN already exists");
        books.push_back(book);
    }

    bool hasBook(string isbn) const { return findIndex(isbn) != -1; }

    Book getBook(string isbn) const
    {
        int i = findIndex(isbn);
        if (i == -1) throw runtime_error("Book not found");
        return books[i];
    }

    void updateBook(Book book)
    {
        int i = findIndex(book.getIsbn());
        if (i == -1) throw runtime_error("Book not found");
        books[i] = book;
    }

    void removeBook(string isbn)
    {
        int i = findIndex(isbn);
        if (i == -1) throw runtime_error("Book not found");
        books.erase(books.begin() + i);
    }

    void sellBook(string isbn, int q)
    {
        int i = findIndex(isbn);
        if (i == -1) throw runtime_error("Book not found");
        if (q <= 0) throw invalid_argument("Quantity must be positive");
        if (q > books[i].getQuantity()) throw runtime_error("Not enough stock");
        books[i].setQuantity(books[i].getQuantity() - q);
    }

    vector<Book> search(string text) const
    {
        vector<Book> result;
        text = toLowerText(text);
        for (Book b : books) {
            string all = b.getIsbn() + " " + b.getTitle() + " " + b.getAuthor() + " " + b.getCategory();
            if (toLowerText(all).find(text) != string::npos)
                result.push_back(b);
        }
        return result;
    }

    vector<Book> getBooks() const { return books; }
};
