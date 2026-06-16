#pragma once

#include <string>

class Order {
private:
    int orderID;
    std::string departure;
    std::string destination;
    double shippingCost;          // critical field for the priority-queue logic
    std::string requiredTrailerType;
    bool isInternational;
    std::string status;           // "Expected", "In Transit", "Delivered"

public:
    // departure defaults to "Lviv" since that's the main hub for nearly every order.
    // status always starts as "Expected" and is changed later via setStatus().
    Order(int orderID, const std::string& destination, double shippingCost,
        const std::string& requiredTrailerType, bool isInternational,
        const std::string& departure = "Lviv");

    // Getters
    int getOrderID() const;
    const std::string& getDeparture() const;
    const std::string& getDestination() const;
    double getShippingCost() const;
    const std::string& getRequiredTrailerType() const;
    bool isInternationalOrder() const;
    const std::string& getStatus() const;

    // Setter
    void setStatus(const std::string& newStatus);

    // Prints a one-line summary, e.g.:
    // [Order #1024] Lviv -> Berlin (International) | Type: Tanker | Price: $4200 | Status: Expected
    void printOrderInfo() const;
};#pragma once
