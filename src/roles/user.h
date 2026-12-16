#pragma once

#include <string>
#include <utility>

class User {
public:
    explicit User(std::string name) : name(std::move(name)) {}
    virtual ~User() = default;

    const std::string &getName() const { return name; }

    virtual std::string getRole() const = 0;
    virtual bool canEditBooks() const = 0;
    virtual bool canViewReports() const = 0;

private:
    std::string name;
};
