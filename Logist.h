#pragma once

#include <memory>
#include <queue>
#include <vector>

#include "Driver.h"
#include "Employee.h"
#include "Order.h"

class Logist : public Employee {
private:
    struct OrderByCostDesc {
        bool operator()(const Order& lhs, const Order& rhs) const {
            return lhs.getShippingCost() < rhs.getShippingCost();
        }
    };

    std::priority_queue<Order, std::vector<Order>, OrderByCostDesc> orderQueue;

public:
    Logist(const std::string& name, double baseSalary);

    void addOrder(const Order& order);

    // Queue inspection — caller must check hasOrders() before peekTopOrder().
    bool hasOrders() const;
    const Order& peekTopOrder() const;

    // Returns true when an order was successfully dispatched to a driver,
    // false when re-queued (no eligible driver) or the queue was empty.
    bool processTopOrder(std::vector<std::shared_ptr<Driver>>& availableDrivers);

    void performDuties() override;
};#pragma once
