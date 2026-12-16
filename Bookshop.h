#pragma once
#include "Cart.h"
#include "Customer.h"
#include "Inventory.h"
#include "Order.h"

struct DailyTotal {
    string date;
    double total;
};

struct BestSeller {
    string title;
    int copies;
};

class Bookshop {
private:
    string dataDir;
    Inventory inventory;
    vector<Customer> customers;
    vector<Order> sales;
    Cart cart;

    int nextCustomerId() const;
    void save() const;

public:
    Bookshop(string dir);

    Inventory getInventory() const        { return inventory; }
    vector<Customer> getCustomers() const { return customers; }
    vector<Order> getSales() const        { return sales; }
    Cart getCart() const                  { return cart; }

    void addBook(Book book);
    void updateBook(Book book);
    void removeBook(string isbn);

    void addCustomer(string name, string phone);
    void updateCustomer(Customer customer);
    void removeCustomer(int id);
    bool hasCustomer(int id) const;
    Customer getCustomer(int id) const;

    void addToCart(string isbn, int quantity);
    void removeFromCart(int index);
    void clearCart();
    Order checkout(int customerId, string date);

    vector<DailyTotal> dailyTotals() const;
    vector<BestSeller> bestSellers() const;
    int lowStockCount() const;
};
