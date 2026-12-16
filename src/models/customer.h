#pragma once

#include <stdexcept>
#include <string>
#include <utility>

#include "models/isbn.h"

class Customer {
public:
    Customer(int id, std::string name, std::string phone)
        : id(id), name(std::move(name)), phone(std::move(phone))
    {
        if (this->name.empty())
            throw std::invalid_argument("Name is empty");

        for (char ch : this->phone)
            if (!isDigit(ch) && ch != '+')
                throw std::invalid_argument("Phone can only contain digits");
    }

    int getId() const { return id; }
    const std::string &getName() const { return name; }
    const std::string &getPhone() const { return phone; }

private:
    int id;
    std::string name;
    std::string phone;
};
