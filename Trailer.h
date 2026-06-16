#pragma once

#include <string>

class Trailer {
private:
    std::string licensePlate;
    std::string type; // e.g. "Tanker", "Tarp", etc.

public:
    Trailer(const std::string& licensePlate, const std::string& type);

    // Getters
    const std::string& getLicensePlate() const;
    const std::string& getTrailerType() const;

    // Prints a one-line summary to the console
    void printInfo() const;
};#pragma once
