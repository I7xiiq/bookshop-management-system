#pragma once

#include <cctype>
#include <stdexcept>
#include <string>

inline bool isDigit(char ch) { return std::isdigit(static_cast<unsigned char>(ch)) != 0; }

inline bool isIsbn10(const std::string &isbn)
{
    if (isbn.size() != 10)
        return false;

    int sum = 0;
    for (int i = 0; i < 10; i++) {
        bool isCheckDigit = i == 9;
        if (isCheckDigit && isbn[i] == 'X') {
            sum += 10;
            continue;
        }
        if (!isDigit(isbn[i]))
            return false;
        sum += (isbn[i] - '0') * (10 - i);
    }

    return sum % 11 == 0;
}

inline bool isIsbn13(const std::string &isbn)
{
    if (isbn.size() != 13)
        return false;

    int sum = 0;
    for (int i = 0; i < 13; i++) {
        if (!isDigit(isbn[i]))
            return false;
        sum += (isbn[i] - '0') * (i % 2 == 0 ? 1 : 3);
    }

    return sum % 10 == 0;
}

inline std::string normalizeIsbn(const std::string &raw)
{
    std::string isbn;
    for (char ch : raw)
        if (ch != '-' && ch != ' ')
            isbn += static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));

    if (!isIsbn10(isbn) && !isIsbn13(isbn))
        throw std::invalid_argument("Invalid ISBN");

    return isbn;
}
