#pragma once
#include "core/inventory.h"
#include "models/customer.h"
#include "models/order.h"

class StorageManager {
private:
    static vector<string> split(string line, int expected);
    static string where(string file, int lineNumber);
    static void replaceWithTemp(string path);

public:
    static void load(string dir, Inventory &inv, vector<Customer> &customers, vector<Order> &sales);
    static void save(string dir, const Inventory &inv, const vector<Customer> &customers, const vector<Order> &sales);
};
