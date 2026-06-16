#pragma once

#include <memory>
#include <vector>
#include "Employee.h"

// Driver.h is intentionally NOT included here: Driver appears nowhere in
// Accountant's public interface. The downcast lives entirely in the .cpp.

class Accountant : public Employee {
private:
    double domesticRate;        // bonus per domestic km driven by a Driver
    double internationalRate;   // bonus per international km driven by a Driver
    double totalRevenue;        // accumulated from recordTrip()
    double totalTripExpenses;   // accumulated from recordTrip()
    double totalPayroll;        // accumulated from calculatePayroll()
    double taxRate;             // flat rate applied to positive operating profit

public:
    // Rate and tax defaults match the spec; override per-company if needed.
    Accountant(const std::string& name, double baseSalary,
        double domesticRate = 3.0, double internationalRate = 5.0,
        double taxRate = 0.18);

    // Call once per completed order to log its revenue and costs.
    void recordTrip(double price, double expenses);

    // Calculates and accumulates payroll for every employee in staff:
    //   Driver  -> baseSalary * daysWorked + domKm * domesticRate + intlKm * internationalRate
    //   Others  -> baseSalary (flat)
    // Intended to be called once at month-end alongside generateMonthlyReport().
    void calculatePayroll(const std::vector<std::shared_ptr<Employee>>& staff);

    // Prints the full P&L statement, then resets all three accumulators to 0
    // so the next period starts clean.
    void generateMonthlyReport();

    void performDuties() override;
};#pragma once
