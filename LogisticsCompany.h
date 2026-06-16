#pragma once

#include <memory>
#include <random>
#include <string>
#include <vector>

// Full includes needed: Driver for collectDrivers() return type;
// the rest for the four shared_ptr vectors in the private section.
#include "Driver.h"
#include "Employee.h"
#include "Order.h"
#include "Trailer.h"
#include "Truck.h"

class LogisticsCompany {
private:
    std::string companyName;

    std::vector<std::shared_ptr<Employee>> staff;
    std::vector<std::shared_ptr<Truck>>    fleet;
    std::vector<std::shared_ptr<Trailer>>  storageTrailers;
    std::vector<std::shared_ptr<Order>>    masterOrdersList;

    int totalDaysElapsed;
    int nextOrderId;

    // Seeded once at construction; reused for all random generation so the
    // sequence is reproducible if the same seed is supplied.
    std::mt19937 rng;

    // Type-safe staff finder via RTTI. Defined in the header so the compiler
    // can instantiate it for each concrete type at the call site in the .cpp.
    template<typename T>
    T* findStaff() const {
        for (const auto& e : staff) {
            if (T* p = dynamic_cast<T*>(e.get())) return p;
        }
        return nullptr;
    }

    // Returns all Drivers as shared_ptr<Driver> (needed by processTopOrder).
    std::vector<std::shared_ptr<Driver>> collectDrivers() const;

public:
    explicit LogisticsCompany(const std::string& name);

    // Fleet and staff setup
    void hireEmployee(std::shared_ptr<Employee> emp);
    void buyTruck(std::shared_ptr<Truck> truck);
    void addTrailer(std::shared_ptr<Trailer> trailer);

    // Simulation
    void generateMarketOrders(int count);
    void advanceTime(int days);

    // Display
    void listFleet()     const;
    void listPersonnel() const;

    const std::string& getCompanyName() const;
};#pragma once
