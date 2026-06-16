#include "Accountant.h"
#include "Driver.h"   // full definition required for the dynamic_cast downcast
#include <iomanip>
#include <iostream>

Accountant::Accountant(const std::string& name, double baseSalary,
    double domesticRate, double internationalRate, double taxRate)
    : Employee(name, baseSalary, "Accountant"),
    domesticRate(domesticRate),
    internationalRate(internationalRate),
    totalRevenue(0.0),
    totalTripExpenses(0.0),
    totalPayroll(0.0),
    taxRate(taxRate) {
}

void Accountant::recordTrip(double price, double expenses) {
    totalRevenue += price;
    totalTripExpenses += expenses;
}

void Accountant::calculatePayroll(const std::vector<std::shared_ptr<Employee>>& staff) {
    for (const auto& employee : staff) {
        double pay = 0.0;

        // dynamic_cast is the right tool here: it queries the actual runtime type
        // rather than trusting a string field, and returns nullptr for non-Drivers
        // so the else branch handles every other role uniformly.
        if (const Driver* driver = dynamic_cast<Driver*>(employee.get())) {
            pay = (employee->getBaseSalary() * driver->getDaysWorked())
                + (driver->getDomesticKilometers() * domesticRate)
                + (driver->getInternationalKilometers() * internationalRate);
        }
        else {
            pay = employee->getBaseSalary();
        }

        totalPayroll += pay;
    }
}

void Accountant::generateMonthlyReport() {
    const double operatingProfit = totalRevenue - totalTripExpenses - totalPayroll;

    // Tax is levied only on positive profit; losses carry no tax liability.
    const double tax = (operatingProfit > 0.0) ? operatingProfit * taxRate : 0.0;
    const double netProfit = operatingProfit - tax;

    // Cache the formatting state so we restore it cleanly after the report.
    const std::ios::fmtflags prevFlags = std::cout.flags();
    const std::streamsize    prevPrec = std::cout.precision();

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n================================================\n";
    std::cout << "           MONTHLY FINANCIAL REPORT\n";
    std::cout << "  Prepared by: " << name << "\n";
    std::cout << "================================================\n";
    std::cout << "  Revenue:                     $" << std::setw(10) << totalRevenue << "\n";
    std::cout << "  Trip Expenses:              -$" << std::setw(10) << totalTripExpenses << "\n";
    std::cout << "  Payroll:                    -$" << std::setw(10) << totalPayroll << "\n";
    std::cout << "  ──────────────────────────────────────────────\n";
    std::cout << "  Operating Profit:            $" << std::setw(10) << operatingProfit << "\n";
    std::cout << "  Tax (" << std::setprecision(0) << (taxRate * 100)
        << std::setprecision(2) << "%):                     -$"
        << std::setw(10) << tax << "\n";
    std::cout << "  ──────────────────────────────────────────────\n";
    std::cout << "  NET PROFIT:                  $" << std::setw(10) << netProfit << "\n";
    std::cout << "================================================\n\n";

    // Restore stream state
    std::cout.flags(prevFlags);
    std::cout.precision(prevPrec);

    // Reset for the next accounting period
    totalRevenue = 0.0;
    totalTripExpenses = 0.0;
    totalPayroll = 0.0;
}

void Accountant::performDuties() {
    std::cout << "[Accountant] " << name << " is performing daily financial checks."
        << " Running revenue: $" << totalRevenue
        << " | Running expenses: $" << totalTripExpenses << ".\n";
}