#include "Order.h"
#include <iostream>

Order::Order(int orderID, const std::string& destination, double shippingCost,
    const std::string& requiredTrailerType, bool isInternational,
    const std::string& departure)
    : orderID(orderID),
    departure(departure),
    destination(destination),
    shippingCost(shippingCost),
    requiredTrailerType(requiredTrailerType),
    isInternational(isInternational),
    status("Expected") {
}

int Order::getOrderID() const {
    return orderID;
}

const std::string& Order::getDeparture() const {
    return departure;
}

const std::string& Order::getDestination() const {
    return destination;
}

double Order::getShippingCost() const {
    return shippingCost;
}

const std::string& Order::getRequiredTrailerType() const {
    return requiredTrailerType;
}

bool Order::isInternationalOrder() const {
    return isInternational;
}

const std::string& Order::getStatus() const {
    return status;
}

void Order::setStatus(const std::string& newStatus) {
    status = newStatus;
}

void Order::printOrderInfo() const {
    std::cout << "[Order #" << orderID << "] "
        << departure << " -> " << destination
        << " (" << (isInternational ? "International" : "Domestic") << ") "
        << "| Type: " << requiredTrailerType
        << " | Price: $" << shippingCost
        << " | Status: " << status
        << "\n";
}