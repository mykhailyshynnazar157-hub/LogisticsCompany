#include "LogisticsCompany.h"

// Derived-type headers are intentionally NOT in LogisticsCompany.h:
// they're only needed here, where dynamic_cast instantiations live.
#include "Accountant.h"
#include "Logist.h"
#include "Mechanic.h"

#include <cmath>
#include <iostream>

// ── Destinations ─────────────────────────────────────────────────────────────
static const std::vector<std::string> DOMESTIC_DESTS = {
    "Kyiv", "Kharkiv", "Odessa", "Dnipro", "Zaporizhzhia", "Mykolaiv"
};
static const std::vector<std::string> INTL_DESTS = {
    "Warsaw", "Berlin", "Prague", "Vienna", "Budapest",
    "Krakow", "Munich", "Gdansk", "Wroclaw", "Dresden"
};
static const std::vector<std::string> TRAILER_TYPES = { "Tarp", "Tanker" };

// ── Constructor ───────────────────────────────────────────────────────────────
LogisticsCompany::LogisticsCompany(const std::string& name)
    : companyName(name),
    totalDaysElapsed(0),
    nextOrderId(1001),
    rng(std::random_device{}()) {
    std::cout << "[" << companyName << "] Company initialised. Ready for business.\n";
}

// ── Setup ─────────────────────────────────────────────────────────────────────
void LogisticsCompany::hireEmployee(std::shared_ptr<Employee> emp) {
    std::cout << "[HR] Hired " << emp->getRole() << ": " << emp->getName() << ".\n";
    staff.push_back(std::move(emp));
}

void LogisticsCompany::buyTruck(std::shared_ptr<Truck> truck) {
    std::cout << "[Fleet] Added truck " << truck->getLicensePlate() << " to fleet.\n";
    fleet.push_back(std::move(truck));
}

void LogisticsCompany::addTrailer(std::shared_ptr<Trailer> trailer) {
    std::cout << "[Fleet] Added " << trailer->getTrailerType()
        << " trailer " << trailer->getLicensePlate() << " to storage.\n";
    storageTrailers.push_back(std::move(trailer));
}

// ── Internal helpers ──────────────────────────────────────────────────────────
std::vector<std::shared_ptr<Driver>> LogisticsCompany::collectDrivers() const {
    std::vector<std::shared_ptr<Driver>> drivers;
    for (const auto& emp : staff) {
        if (auto d = std::dynamic_pointer_cast<Driver>(emp)) {
            drivers.push_back(d);
        }
    }
    return drivers;
}

// ── Simulation ────────────────────────────────────────────────────────────────
void LogisticsCompany::generateMarketOrders(int count) {
    if (count <= 0) return;

    Logist* logist = findStaff<Logist>();
    if (!logist) {
        std::cerr << "[Company] WARNING: No Logist on staff — orders cannot be queued.\n";
        return;
    }

    std::uniform_int_distribution<int>     pct(1, 100);
    std::uniform_real_distribution<double> domCost(500.0, 3000.0);
    std::uniform_real_distribution<double> intlCost(3000.0, 12000.0);

    auto domIdx = [&] { return std::uniform_int_distribution<int>(
        0, static_cast<int>(DOMESTIC_DESTS.size()) - 1)(rng); };
    auto intlIdx = [&] { return std::uniform_int_distribution<int>(
        0, static_cast<int>(INTL_DESTS.size()) - 1)(rng); };
    auto trIdx = [&] { return std::uniform_int_distribution<int>(
        0, static_cast<int>(TRAILER_TYPES.size()) - 1)(rng); };

    std::cout << "\n[Market] Generating " << count << " order(s)...\n";

    for (int i = 0; i < count; ++i) {
        const bool isIntl = (pct(rng) <= 30);   // 30 % international
        const bool noTrailer = (pct(rng) <= 15);   // 15 % trailer-agnostic

        const std::string dest = isIntl ? INTL_DESTS[intlIdx()]
            : DOMESTIC_DESTS[domIdx()];
        const double      cost = std::round(isIntl ? intlCost(rng)
            : domCost(rng));
        const std::string trailerType = noTrailer ? "None" : TRAILER_TYPES[trIdx()];

        auto order = std::make_shared<Order>(
            nextOrderId++, dest, cost, trailerType, isIntl
        );

        masterOrdersList.push_back(order);
        logist->addOrder(*order);
        order->printOrderInfo();
    }

    std::cout << "[Market] Done. Queue size: " << masterOrdersList.size()
        << " total orders tracked.\n";
}

void LogisticsCompany::advanceTime(int days) {
    if (days <= 0) return;

    Logist* logist = findStaff<Logist>();
    Mechanic* mechanic = findStaff<Mechanic>();
    Accountant* accountant = findStaff<Accountant>();

    for (int d = 0; d < days; ++d) {
        ++totalDaysElapsed;
        std::cout << "\n========== Day " << totalDaysElapsed
            << " | " << companyName << " ==========\n";

        // ── 1. Start new shifts for every Driver ──────────────────────────────
        int shiftCount = 0;
        for (const auto& emp : staff) {
            if (Driver* dr = dynamic_cast<Driver*>(emp.get())) {
                dr->startNewShift();
                ++shiftCount;
            }
        }
        std::cout << "[Shifts] " << shiftCount << " driver(s) clocked in.\n";

        // ── 2. Dispatch the highest-value pending order ───────────────────────
        if (logist && logist->hasOrders()) {
            // Peek at the cost *before* popping so we can record it only if
            // the dispatch actually succeeds (not on a re-queue).
            const double  orderCost = logist->peekTopOrder().getShippingCost();
            const bool    isIntl = logist->peekTopOrder().isInternationalOrder();

            auto drivers = collectDrivers();
            const bool dispatched = logist->processTopOrder(drivers);

            if (dispatched && accountant) {
                // Expenses estimated at 20 % domestic / 25 % international
                const double expenses = orderCost * (isIntl ? 0.25 : 0.20);
                accountant->recordTrip(orderCost, expenses);
            }
        }

        // ── 3. Daily duties ───────────────────────────────────────────────────
        if (logist)   logist->performDuties();
        if (mechanic) mechanic->performDuties();

        // ── 4. 30-day payroll cycle ───────────────────────────────────────────
        if (totalDaysElapsed % 30 == 0) {
            std::cout << "\n[Payroll] Day " << totalDaysElapsed
                << " — end of billing period.\n";
            if (accountant) {
                accountant->calculatePayroll(staff);
                accountant->generateMonthlyReport();
            }
        }
    }
}

// ── Display ───────────────────────────────────────────────────────────────────
void LogisticsCompany::listFleet() const {
    std::cout << "\n=== Trucks (" << fleet.size() << ") ===\n";
    if (fleet.empty()) {
        std::cout << "  (no trucks in fleet)\n";
    }
    for (const auto& truck : fleet) {
        truck->printInfo();
    }

    // Show only trailers not currently hooked to any truck in the fleet.
    std::cout << "\n=== Unattached Trailers ===\n";
    int freeCount = 0;
    for (const auto& trailer : storageTrailers) {
        bool attached = false;
        for (const auto& truck : fleet) {
            if (truck->hasTrailer() &&
                truck->getTrailer()->getLicensePlate() == trailer->getLicensePlate()) {
                attached = true;
                break;
            }
        }
        if (!attached) {
            trailer->printInfo();
            ++freeCount;
        }
    }
    if (freeCount == 0) {
        std::cout << "  (all trailers are currently in use)\n";
    }
    std::cout << "\n";
}

void LogisticsCompany::listPersonnel() const {
    std::cout << "\n=== Personnel (" << staff.size() << " employee(s)) ===\n";
    if (staff.empty()) {
        std::cout << "  (no staff hired)\n";
    }
    for (const auto& emp : staff) {
        // Drivers have a richer printInfo() that shows truck, km stats, etc.
        if (const Driver* d = dynamic_cast<Driver*>(emp.get())) {
            d->printInfo();
        }
        else {
            std::cout << "[" << emp->getRole() << "] " << emp->getName()
                << " | Salary: $" << emp->getBaseSalary() << "\n";
        }
    }
    std::cout << "\n";
}

const std::string& LogisticsCompany::getCompanyName() const {
    return companyName;
}