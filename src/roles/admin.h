#pragma once

#include "roles/user.h"

class Admin : public User {
public:
    using User::User;

    std::string getRole() const override { return "Admin"; }
    bool canEditBooks() const override { return true; }
    bool canViewReports() const override { return true; }
};
