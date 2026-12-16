#include "core/bookshop.h"

#include <algorithm>
#include <map>
#include <stdexcept>
#include <utility>

#include "storage/storage-manager.h"

Bookshop::Bookshop(std::string dataDir) : dataDir(std::move(dataDir))
{
    StorageManager::load(this->dataDir, inventory, customers, sales);
}

void Bookshop::addBook(const Book &book)
{
    inventory.addBook(book);
    save();
}

void Bookshop::updateBook(const Book &book)
{
    inventory.updateBook(book);
    save();
}

void Bookshop::removeBook(const std::string &isbn)
{
    inventory.removeBook(isbn);
    save();
}

void Bookshop::addCustomer(const std::string &name, const std::string &phone)
{
    customers.emplace_back(nextCustomerId(), name, phone);
    save();
}

void Bookshop::updateCustomer(const Customer &customer)
{
    auto existing = std::find_if(customers.begin(), customers.end(),
                                 [&](const Customer &each) { return each.getId() == customer.getId(); });
    if (existing == customers.end())
        throw std::runtime_error("Customer not found");

    *existing = customer;
    save();
}

void Bookshop::removeCustomer(int id)
{
    auto removed = std::remove_if(customers.begin(), customers.end(),
                                  [&](const Customer &customer) { return customer.getId() == id; });
    if (removed == customers.end())
        throw std::runtime_error("Customer not found");

    customers.erase(removed, customers.end());
    save();
}

const Customer *Bookshop::findCustomer(int id) const
{
    for (const Customer &customer : customers)
        if (customer.getId() == id)
            return &customer;

    return nullptr;
}

void Bookshop::addToCart(const std::string &isbn, int quantity)
{
    cart.add(inventory.getBook(isbn), quantity);
}

void Bookshop::removeFromCart(std::size_t index) { cart.remove(index); }

void Bookshop::clearCart() { cart.clear(); }

const Order &Bookshop::checkout(int customerId, const std::string &date)
{
    if (cart.isEmpty())
        throw std::runtime_error("Add books to the sale first");
    if (findCustomer(customerId) == nullptr)
        throw std::runtime_error("Choose a customer first");

    Inventory updated = inventory;
    Order order(nextOrderNumber(), customerId, date);
    for (const OrderItem &item : cart.getItems()) {
        updated.sellBook(item.getIsbn(), item.getQuantity());
        order.addItem(item);
    }

    inventory = std::move(updated);
    sales.push_back(order);
    cart.clear();
    save();

    return sales.back();
}

std::vector<Order> Bookshop::salesOf(int customerId) const
{
    std::vector<Order> result;
    for (const Order &order : sales)
        if (order.getCustomerId() == customerId)
            result.push_back(order);

    return result;
}

std::vector<DailyTotal> Bookshop::dailyTotals() const
{
    std::map<std::string, Cents> totals;
    for (const Order &order : sales)
        totals[order.getDate()] += order.getTotal();

    std::vector<DailyTotal> result;
    for (const auto &[date, total] : totals)
        result.push_back({date, total});

    return result;
}

std::vector<BestSeller> Bookshop::bestSellers() const
{
    std::map<std::string, BestSeller> byIsbn;
    for (const Order &order : sales)
        for (const OrderItem &item : order.getItems()) {
            BestSeller &entry = byIsbn.try_emplace(item.getIsbn(), BestSeller{item.getIsbn(), item.getTitle(), 0})
                                    .first->second;
            entry.copies += item.getQuantity();
        }

    std::vector<BestSeller> result;
    for (auto &[isbn, entry] : byIsbn) {
        if (inventory.contains(isbn))
            entry.title = inventory.getBook(isbn).getTitle();
        result.push_back(entry);
    }

    std::stable_sort(result.begin(), result.end(),
                     [](const BestSeller &a, const BestSeller &b) { return a.copies > b.copies; });

    return result;
}

int Bookshop::lowStockCount() const
{
    const auto &books = inventory.getBooks();
    return static_cast<int>(
        std::count_if(books.begin(), books.end(), [](const Book &book) { return book.isLowStock(); }));
}

int Bookshop::nextCustomerId() const
{
    int highest = 0;
    for (const Customer &customer : customers)
        highest = std::max(highest, customer.getId());
    for (const Order &order : sales)
        highest = std::max(highest, order.getCustomerId());

    return highest + 1;
}

int Bookshop::nextOrderNumber() const
{
    int highest = 0;
    for (const Order &order : sales)
        highest = std::max(highest, order.getNumber());

    return highest + 1;
}

void Bookshop::save() const { StorageManager::save(dataDir, inventory, customers, sales); }
