#pragma once
#include <string>
using namespace std;

// Parent class (abstract)
class User {
protected:
    string name;

public:
    User(string n) { name = n; }
    virtual ~User() {}

    string getName() const { return name; }

    virtual string getRole() const = 0;
    virtual bool canEditBooks() const = 0;
    virtual bool canViewReports() const = 0;
};

// Admin can do everything
class Admin : public User {
public:
    Admin(string n) : User(n) {}

    string getRole() const override { return "Admin"; }
    bool canEditBooks() const override { return true; }
    bool canViewReports() const override { return true; }
};

// Cashier can only sell
class Cashier : public User {
public:
    Cashier(string n) : User(n) {}

    string getRole() const override { return "Cashier"; }
    bool canEditBooks() const override { return false; }
    bool canViewReports() const override { return false; }
};