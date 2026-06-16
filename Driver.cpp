#include "Driver.h"
#include <iostream>

static constexpr int SHIFT_HOURS = 9;

Driver::Driver(const std::string& name, double baseSalary, bool hasInternationalPermit)
    : Employee(name, baseSalary, "Driver"),
    assignedTruck(nullptr),
    hasInternationalPermit(hasInternationalPermit),
    remainingShiftHours(SHIFT_HOURS),
    daysWorked(0),
    domesticKilometers(0),
    internationalKilometers(0) {
}

void Driver::assignTruck(std::shared_ptr<Truck> truck) {
    assignedTruck = std::move(truck);
}

bool Driver::canTakeOrder(int estHours, bool isIntl) const {
    if (remainingShiftHours < estHours) {
        return false;
    }
    if (isIntl && !hasInternationalPermit) {
        return false;
    }
    return true;
}

void Driver::executeRoute(int distance, int tripHours, bool isIntl) {
    // Deduct shift hours first so the driver's availability is updated
    // even if something else goes wrong below.
    remainingShiftHours -= tripHours;

    // Record km in the correct statistical bucket
    if (isIntl) {
        internationalKilometers += distance;
    }
    else {
        domesticKilometers += distance;
    }

    // Propagate distance to the truck's odometer.
    // Guard loudly: a driver executing a route without a truck is a data bug.
    if (assignedTruck) {
        assignedTruck->addMileage(distance);
    }
    else {
        std::cerr << "[Driver] WARNING: " << name
            << " executed a route but has no truck assigned. "
            << "Truck mileage was NOT updated.\n";
    }
}

void Driver::startNewShift() {
    remainingShiftHours = SHIFT_HOURS;
    ++daysWorked;
}

bool Driver::getHasInternationalPermit() const {
    return hasInternationalPermit;
}

int Driver::getRemainingShiftHours() const {
    return remainingShiftHours;
}

int Driver::getDaysWorked() const {
    return daysWorked;
}

int Driver::getDomesticKilometers() const {
    return domesticKilometers;
}

int Driver::getInternationalKilometers() const {
    return internationalKilometers;
}

const std::shared_ptr<Truck>& Driver::getAssignedTruck() const {
    return assignedTruck;
}

void Driver::performDuties() {
    std::cout << "[Driver] " << name << " is performing pre-trip inspection";
    if (assignedTruck) {
        std::cout << " on truck " << assignedTruck->getLicensePlate();
    }
    else {
        std::cout << " (no truck assigned yet)";
    }
    std::cout << ".\n";
}

void Driver::printInfo() const {
    std::cout << "[Driver] " << name
        << " | Salary: $" << baseSalary
        << " | Permit: " << (hasInternationalPermit ? "International" : "Domestic only")
        << " | Shift hours left: " << remainingShiftHours
        << " | Days worked: " << daysWorked
        << " | km (dom/int): " << domesticKilometers << "/" << internationalKilometers
        << " | Truck: ";
    if (assignedTruck) {
        std::cout << assignedTruck->getLicensePlate();
    }
    else {
        std::cout << "None";
    }
    std::cout << "\n";
}