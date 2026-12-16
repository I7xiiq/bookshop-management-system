#pragma once
#include "roles/user.h"

class Admin : public User {
public:
    Admin(string n) : User(n) {}

    string getRole() const override { return "Admin"; }
    bool canEditBooks() const override { return true; }
    bool canViewReports() const override { return true; }
};
