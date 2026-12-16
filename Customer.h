#pragma once
#include <stdexcept>
#include <string>
using namespace std;

class Customer {
private:
    int id;
    string name, phone;

public:
    Customer(int i, string n, string p)
    {
        if (n.empty()) throw invalid_argument("Name is empty");
        id = i;
        name = n;
        phone = p;
    }

    int getId() const       { return id; }
    string getName() const  { return name; }
    string getPhone() const { return phone; }
};
