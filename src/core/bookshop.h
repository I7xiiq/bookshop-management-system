#pragma once

#include <string>
#include <vector>

#include "core/cart.h"
#include "core/inventory.h"
#include "core/reports.h"
#include "models/customer.h"
#include "models/order.h"

class Bookshop {
public:
    explicit Bookshop(std::string dataDir);

    const Inventory &getInventory() const { return inventory; }
    const std::vector<Customer> &getCustomers() const { return customers; }
    const std::vector<Order> &getSales() const { return sales; }
    const Cart &getCart() const { return cart; }

    void addBook(const Book &book);
    void updateBook(const Book &book);
    void removeBook(const std::string &isbn);

    void addCustomer(const std::string &name, const std::string &phone);
    void updateCustomer(const Customer &customer);
    void removeCustomer(int id);
    const Customer *findCustomer(int id) const;

    void addToCart(const std::string &isbn, int quantity);
    void removeFromCart(std::size_t index);
    void clearCart();
    const Order &checkout(int customerId, const std::string &date);

    std::vector<Order> salesOf(int customerId) const;
    std::vector<DailyTotal> dailyTotals() const;
    std::vector<BestSeller> bestSellers() const;
    int lowStockCount() const;

private:
    std::string dataDir;
    Inventory inventory;
    std::vector<Customer> customers;
    std::vector<Order> sales;
    Cart cart;

    int nextCustomerId() const;
    int nextOrderNumber() const;
    void save() const;
};
