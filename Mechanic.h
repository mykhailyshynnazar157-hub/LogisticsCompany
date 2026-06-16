#pragma once

#include <memory>
#include <vector>
#include "Employee.h"
#include "Truck.h"

class Mechanic : public Employee {
private:
    int repairedVehiclesCount;

public:
    Mechanic(const std::string& name, double baseSalary);

    // Prints the status of every truck in the fleet. Flags any truck whose
    // mileage has crossed the service threshold.
    void inspectFleet(const std::vector<std::shared_ptr<Truck>>& fleet) const;

    // Performs a full service on the given truck: resets its odometer to 0
    // and increments the mechanic's lifetime repair counter.
    void repairTruck(std::shared_ptr<Truck> truck);

    int getRepairedVehiclesCount() const;

    void performDuties() override;
};#pragma once
