#include "LogisticsCompany.h"
#include "Accountant.h"
#include "Driver.h"
#include "Logist.h"
#include "Mechanic.h"

#include <iostream>
#include <limits>
#include <string>

// ── Input validation ──────────────────────────────────────────────────────────
// Reads one integer from stdin. If the user types non-numeric input the error
// flag is cleared, the bad input is discarded, and they are prompted again —
// preventing the infinite-spin crash loop that an unguarded cin >> int causes.
static int readInt(const std::string& prompt = "") {
    int val = 0;
    while (true) {
        if (!prompt.empty()) std::cout << prompt;
        if (std::cin >> val) {
            // Discard anything after the number on the same line (e.g. "5abc")
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  [!] Please enter a whole number: ";
    }
}

// ── Menu helpers ──────────────────────────────────────────────────────────────
static void printMainMenu(const std::string& company) {
    std::cout << "\n+------------------------------------------+\n";
    std::cout << "|   " << company << " -- Operations HQ"
        << std::string(std::max(0, 27 - static_cast<int>(company.size())), ' ')
        << "|\n";
    std::cout << "+------------------------------------------+\n";
    std::cout << "|  1.  Advance Time                        |\n";
    std::cout << "|  2.  Logistics  (Generate market orders) |\n";
    std::cout << "|  3.  Fleet      (View trucks & trailers) |\n";
    std::cout << "|  4.  Personnel  (View staff)             |\n";
    std::cout << "|  5.  Exit                                |\n";
    std::cout << "+------------------------------------------+\n";
}

static void handleAdvanceTime(LogisticsCompany& company) {
    std::cout << "\n  Advance by:\n";
    std::cout << "    1. 1 day\n";
    std::cout << "    2. 7 days\n";
    std::cout << "    0. Back\n";
    const int sub = readInt("  Choice: ");
    switch (sub) {
    case 1: company.advanceTime(1);  break;
    case 2: company.advanceTime(7);  break;
    case 0:                          break;
    default: std::cout << "  [!] Unknown option.\n"; break;
    }
}

static void handleGenerateOrders(LogisticsCompany& company) {
    const int n = readInt("  How many orders to generate? (1-20): ");
    if (n < 1 || n > 20) {
        std::cout << "  [!] Enter a value between 1 and 20.\n";
        return;
    }
    company.generateMarketOrders(n);
}

// ── Company bootstrap ─────────────────────────────────────────────────────────
static void seedCompany(LogisticsCompany& company) {
    std::cout << "\n--- Bootstrapping " << company.getCompanyName() << " ---\n";

    // ── Personnel ─────────────────────────────────────────────────────────────
    company.hireEmployee(std::make_shared<Logist>("Oksana Petrenko", 45000.0));
    company.hireEmployee(std::make_shared<Mechanic>("Vasyl Sydorenko", 35000.0));
    company.hireEmployee(std::make_shared<Accountant>("Olha Marchenko", 40000.0));

    // ── Fleet: trucks first so we can attach trailers before hiring drivers ───
    auto truck1 = std::make_shared<Truck>("Volvo", "FH16", 2022, "AA1111BB");
    auto truck2 = std::make_shared<Truck>("Scania", "R450", 2021, "CC2222DD");
    auto truck3 = std::make_shared<Truck>("MAN", "TGX", 2023, "EE3333FF");

    auto trailer1 = std::make_shared<Trailer>("TR-001", "Tarp");
    auto trailer2 = std::make_shared<Trailer>("TR-002", "Tanker");
    auto trailer3 = std::make_shared<Trailer>("TR-003", "Tarp");

    truck1->attachTrailer(trailer1);
    truck2->attachTrailer(trailer2);
    truck3->attachTrailer(trailer3);

    company.buyTruck(truck1);
    company.buyTruck(truck2);
    company.buyTruck(truck3);

    company.addTrailer(trailer1);
    company.addTrailer(trailer2);
    company.addTrailer(trailer3);

    // ── Drivers — created before hiring so trucks can be assigned up-front ───
    // The fleet (company) and Driver share the truck via shared_ptr — the
    // pattern we established in step 2.
    auto ivan = std::make_shared<Driver>("Ivan Kovalenko", 1200.0, true);
    auto mykola = std::make_shared<Driver>("Mykola Bondarenko", 1000.0, false);
    auto dmytro = std::make_shared<Driver>("Dmytro Shevchenko", 1100.0, true);

    ivan->assignTruck(truck1);
    mykola->assignTruck(truck2);
    dmytro->assignTruck(truck3);

    company.hireEmployee(ivan);
    company.hireEmployee(mykola);
    company.hireEmployee(dmytro);

    std::cout << "--- Bootstrap complete ---\n";
}

// ── Entry point ───────────────────────────────────────────────────────────────
int main() {
    LogisticsCompany company("Lviv Trans LLC");
    seedCompany(company);

    bool running = true;
    while (running) {
        printMainMenu(company.getCompanyName());
        const int choice = readInt("  Choice: ");

        switch (choice) {
        case 1: handleAdvanceTime(company);    break;
        case 2: handleGenerateOrders(company); break;
        case 3: company.listFleet();            break;
        case 4: company.listPersonnel();        break;
        case 5:
            std::cout << "\nShutting down. Safe travels.\n";
            running = false;
            break;
        default:
            std::cout << "  [!] Choose a number between 1 and 5.\n";
            break;
        }
    }

    return 0;
}