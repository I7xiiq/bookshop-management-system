#pragma once
#include "roles/user.h"

class Cashier : public User {
public:
    Cashier(string n) : User(n) {}

    string getRole() const override { return "Cashier"; }
    bool canEditBooks() const override { return false; }
    bool canViewReports() const override { return false; }
};
