#include "Mechanic.h"
#include <iostream>

// Trucks at or above this odometer reading are flagged as due for service.
static constexpr int SERVICE_THRESHOLD_KM = 150'000;

Mechanic::Mechanic(const std::string& name, double baseSalary)
    : Employee(name, baseSalary, "Mechanic"),
    repairedVehiclesCount(0) {
}

void Mechanic::inspectFleet(const std::vector<std::shared_ptr<Truck>>& fleet) const {
    std::cout << "[Mechanic] " << name
        << " inspecting fleet (" << fleet.size() << " truck(s)):\n";

    for (const auto& truck : fleet) {
        std::cout << "  ";
        truck->printInfo();

        if (truck->getMileage() >= SERVICE_THRESHOLD_KM) {
            std::cout << "  *** SERVICE DUE: mileage exceeds "
                << SERVICE_THRESHOLD_KM << " km ***\n";
        }
    }
}

void Mechanic::repairTruck(std::shared_ptr<Truck> truck) {
    if (!truck) {
        std::cerr << "[Mechanic] WARNING: repairTruck called with a null pointer.\n";
        return;
    }

    std::cout << "[Mechanic] " << name
        << " completed full service on truck " << truck->getLicensePlate()
        << " (mileage reset: " << truck->getMileage() << " km -> 0).\n";

    truck->resetMileage();
    ++repairedVehiclesCount;
}

int Mechanic::getRepairedVehiclesCount() const {
    return repairedVehiclesCount;
}

void Mechanic::performDuties() {
    std::cout << "[Mechanic] " << name
        << " is performing daily inspection checks."
        << " Vehicles serviced to date: " << repairedVehiclesCount << ".\n";
}