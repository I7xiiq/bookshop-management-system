#include "core/bookshop.h"
#include <algorithm>
#include <map>
#include "storage/storage-manager.h"

Bookshop::Bookshop(string dir)
{
    dataDir = dir;
    StorageManager::load(dataDir, inventory, customers, sales);
}

void Bookshop::save() const
{
    StorageManager::save(dataDir, inventory, customers, sales);
}

void Bookshop::addBook(Book book)
{
    inventory.addBook(book);
    save();
}

void Bookshop::updateBook(Book book)
{
    inventory.updateBook(book);
    save();
}

void Bookshop::removeBook(string isbn)
{
    inventory.removeBook(isbn);
    save();
}

int Bookshop::nextCustomerId() const
{
    int next = 1;
    for (Customer c : customers)
        if (c.getId() >= next) next = c.getId() + 1;
    for (Order o : sales)
        if (o.getCustomerId() >= next) next = o.getCustomerId() + 1;
    return next;
}

void Bookshop::addCustomer(string name, string phone)
{
    customers.push_back(Customer(nextCustomerId(), name, phone));
    save();
}

void Bookshop::updateCustomer(Customer customer)
{
    for (Customer &c : customers)
        if (c.getId() == customer.getId()) {
            c = customer;
            save();
            return;
        }
    throw runtime_error("Customer not found");
}

void Bookshop::removeCustomer(int id)
{
    for (int i = 0; i < (int)customers.size(); i++)
        if (customers[i].getId() == id) {
            customers.erase(customers.begin() + i);
            save();
            return;
        }
    throw runtime_error("Customer not found");
}

bool Bookshop::hasCustomer(int id) const
{
    for (Customer c : customers)
        if (c.getId() == id) return true;
    return false;
}

Customer Bookshop::getCustomer(int id) const
{
    for (Customer c : customers)
        if (c.getId() == id) return c;
    throw runtime_error("Customer not found");
}

void Bookshop::addToCart(string isbn, int quantity)
{
    cart.add(inventory.getBook(isbn), quantity);
}

void Bookshop::removeFromCart(int index) { cart.remove(index); }

void Bookshop::clearCart() { cart.clear(); }

Order Bookshop::checkout(int customerId, string date)
{
    if (cart.isEmpty()) throw runtime_error("Add books to the sale first");
    if (!hasCustomer(customerId)) throw runtime_error("Choose a customer first");

    Inventory copy = inventory;
    Order order(sales.size() + 1, customerId, date);
    for (OrderItem item : cart.getItems()) {
        copy.sellBook(item.getIsbn(), item.getQuantity());
        order.addItem(item);
    }

    inventory = copy;
    sales.push_back(order);
    cart.clear();
    save();
    return order;
}

vector<DailyTotal> Bookshop::dailyTotals() const
{
    map<string, double> totals;
    for (Order o : sales)
        totals[o.getDate()] += o.getTotal();

    vector<DailyTotal> result;
    for (auto day : totals)
        result.push_back({day.first, day.second});
    return result;
}

static bool moreCopies(BestSeller a, BestSeller b) { return a.copies > b.copies; }

vector<BestSeller> Bookshop::bestSellers() const
{
    map<string, int> copies;
    map<string, string> titles;
    for (Order o : sales)
        for (OrderItem it : o.getItems()) {
            copies[it.getIsbn()] += it.getQuantity();
            titles[it.getIsbn()] = it.getTitle();
        }

    vector<BestSeller> result;
    for (auto c : copies) {
        string isbn = c.first;
        string title = inventory.hasBook(isbn) ? inventory.getBook(isbn).getTitle() : titles[isbn];
        result.push_back({title, c.second});
    }
    sort(result.begin(), result.end(), moreCopies);
    return result;
}

int Bookshop::lowStockCount() const
{
    int count = 0;
    for (Book b : inventory.getBooks())
        if (b.isLowStock()) count++;
    return count;
}
