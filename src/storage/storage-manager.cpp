#include "storage/storage-manager.h"

#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace {

constexpr char SEPARATOR = '|';

using Fields = std::vector<std::string>;

Fields split(const std::string &line, std::size_t expectedCount)
{
    Fields fields;
    std::string field;
    std::stringstream stream(line);
    while (std::getline(stream, field, SEPARATOR))
        fields.push_back(field);

    if (fields.size() != expectedCount)
        throw std::runtime_error("expected " + std::to_string(expectedCount) + " fields, found " +
                                 std::to_string(fields.size()));

    return fields;
}

int parseInt(const std::string &text)
{
    std::size_t used = 0;
    int value = std::stoi(text, &used);
    if (used != text.size())
        throw std::runtime_error("\"" + text + "\" is not a whole number");

    return value;
}

Cents parseCents(const std::string &text)
{
    std::size_t used = 0;
    double value = std::stod(text, &used);
    if (used != text.size())
        throw std::runtime_error("\"" + text + "\" is not a price");

    return toCents(value);
}

std::string formatCents(Cents cents)
{
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(2) << fromCents(cents);
    return stream.str();
}

void readLines(const std::string &path, const std::function<void(const std::string &)> &readLine)
{
    std::ifstream file(path);
    if (!file)
        throw std::runtime_error("Cannot open " + path);

    std::string line;
    int lineNumber = 0;
    while (std::getline(file, line)) {
        lineNumber++;
        if (line.empty())
            continue;

        try {
            readLine(line);
        } catch (const std::exception &error) {
            throw std::runtime_error(path + ", line " + std::to_string(lineNumber) + ": " + error.what());
        }
    }
}

void writeAtomically(const std::string &path, const std::function<void(std::ostream &)> &write)
{
    std::string temporaryPath = path + ".tmp";
    {
        std::ofstream file(temporaryPath, std::ios::trunc);
        if (!file)
            throw std::runtime_error("Cannot write " + temporaryPath);

        write(file);
        file.flush();
        if (!file)
            throw std::runtime_error("Failed while writing " + temporaryPath);
    }

    std::filesystem::rename(temporaryPath, path);
}

}

void StorageManager::load(const std::string &dir, Inventory &inventory,
                          std::vector<Customer> &customers, std::vector<Order> &sales)
{
    readLines(dir + "books.txt", [&](const std::string &line) {
        Fields f = split(line, 6);
        inventory.addBook(Book(f[0], f[1], f[2], f[3], parseCents(f[4]), parseInt(f[5])));
    });

    readLines(dir + "customers.txt", [&](const std::string &line) {
        Fields f = split(line, 3);
        customers.emplace_back(parseInt(f[0]), f[1], f[2]);
    });

    readLines(dir + "sales.txt", [&](const std::string &line) {
        Fields f = split(line, 7);
        int number = parseInt(f[0]);
        if (sales.empty() || sales.back().getNumber() != number)
            sales.emplace_back(number, parseInt(f[1]), f[2]);

        sales.back().addItem(OrderItem(f[3], f[4], parseCents(f[5]), parseInt(f[6])));
    });
}

void StorageManager::save(const std::string &dir, const Inventory &inventory,
                          const std::vector<Customer> &customers, const std::vector<Order> &sales)
{
    writeAtomically(dir + "books.txt", [&](std::ostream &out) {
        for (const Book &book : inventory.getBooks())
            out << book.getIsbn() << SEPARATOR << book.getTitle() << SEPARATOR << book.getAuthor()
                << SEPARATOR << book.getCategory() << SEPARATOR << formatCents(book.getPrice())
                << SEPARATOR << book.getQuantity() << '\n';
    });

    writeAtomically(dir + "customers.txt", [&](std::ostream &out) {
        for (const Customer &customer : customers)
            out << customer.getId() << SEPARATOR << customer.getName() << SEPARATOR
                << customer.getPhone() << '\n';
    });

    writeAtomically(dir + "sales.txt", [&](std::ostream &out) {
        for (const Order &order : sales)
            for (const OrderItem &item : order.getItems())
                out << order.getNumber() << SEPARATOR << order.getCustomerId() << SEPARATOR
                    << order.getDate() << SEPARATOR << item.getIsbn() << SEPARATOR
                    << item.getTitle() << SEPARATOR << formatCents(item.getPrice()) << SEPARATOR
                    << item.getQuantity() << '\n';
    });
}
