#pragma once

#include <memory>
#include <string>

#include "Employee.h"
#include "Truck.h"

class Driver : public Employee {
private:
    std::shared_ptr<Truck> assignedTruck;   // fleet owns it; Driver just holds a ref
    bool hasInternationalPermit;
    int remainingShiftHours;                // always resets to 9 at startNewShift()

    // --- Stats exposed to the Accountant for payroll calculations ---
    int daysWorked;
    int domesticKilometers;
    int internationalKilometers;

public:
    // role is hardcoded to "Driver" so callers cannot accidentally pass anything else.
    Driver(const std::string& name, double baseSalary, bool hasInternationalPermit);

    // --- Truck assignment (shared ownership with fleet) ---
    void assignTruck(std::shared_ptr<Truck> truck);

    // --- Shift logic ---

    // Returns true only if the driver has enough hours left AND holds the
    // right permit for international orders.
    bool canTakeOrder(int estHours, bool isIntl) const;

    // Logs a completed run: deducts hours, records km in the right bucket,
    // and forwards the distance to the truck's odometer.
    void executeRoute(int distance, int tripHours, bool isIntl);

    // Call at the start of each working day.
    void startNewShift();

    // --- Getters ---
    bool getHasInternationalPermit() const;
    int getRemainingShiftHours() const;
    int getDaysWorked() const;
    int getDomesticKilometers() const;
    int getInternationalKilometers() const;
    const std::shared_ptr<Truck>& getAssignedTruck() const;

    // --- Employee interface ---
    void performDuties() override;
    void printInfo() const;
};#pragma once
