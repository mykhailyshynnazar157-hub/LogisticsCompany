#include "Logist.h"
#include <iostream>

static constexpr int DUMMY_DISTANCE_KM = 500;
static constexpr int DUMMY_TRIP_HOURS = 8;

Logist::Logist(const std::string& name, double baseSalary)
    : Employee(name, baseSalary, "Logist") {
}

void Logist::addOrder(const Order& order) {
    orderQueue.push(order);
}

bool Logist::hasOrders() const {
    return !orderQueue.empty();
}

const Order& Logist::peekTopOrder() const {
    // Precondition: hasOrders() must be true. Mirrors std::priority_queue::top().
    return orderQueue.top();
}

bool Logist::processTopOrder(std::vector<std::shared_ptr<Driver>>& availableDrivers) {
    if (orderQueue.empty()) {
        std::cout << "[Logist] " << name << ": order queue is empty, nothing to dispatch.\n";
        return false;
    }

    Order order = orderQueue.top();
    orderQueue.pop();

    const bool isIntl = order.isInternationalOrder();

    for (auto& driver : availableDrivers) {
        if (driver->canTakeOrder(DUMMY_TRIP_HOURS, isIntl)) {
            std::cout << "[Logist] Assigned order #" << order.getOrderID()
                << " (" << order.getDeparture() << " -> " << order.getDestination()
                << ", $" << order.getShippingCost() << ")"
                << " to driver " << driver->getName() << ".\n";

            driver->executeRoute(DUMMY_DISTANCE_KM, DUMMY_TRIP_HOURS, isIntl);
            return true;
        }
    }

    std::cerr << "[Logist] WARNING: No available driver for order #" << order.getOrderID()
        << " ($" << order.getShippingCost() << "). Order re-queued.\n";
    orderQueue.push(order);
    return false;
}

void Logist::performDuties() {
    std::cout << "[Logist] " << name << " is managing the dispatch queue. "
        << "Orders currently waiting: " << orderQueue.size() << ".\n";
}