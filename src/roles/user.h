#pragma once
#include <string>
using namespace std;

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
