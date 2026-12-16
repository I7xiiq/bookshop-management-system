#pragma once

#include <string>
#include <vector>

#include "core/inventory.h"
#include "models/customer.h"
#include "models/order.h"

class StorageManager {
public:
    static void load(const std::string &dir, Inventory &inventory, std::vector<Customer> &customers,
                     std::vector<Order> &sales);

    static void save(const std::string &dir, const Inventory &inventory,
                     const std::vector<Customer> &customers, const std::vector<Order> &sales);
};
