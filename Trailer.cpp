#include "Trailer.h"
#include <iostream>

Trailer::Trailer(const std::string& licensePlate, const std::string& type)
    : licensePlate(licensePlate), type(type) {
}

const std::string& Trailer::getLicensePlate() const {
    return licensePlate;
}

const std::string& Trailer::getTrailerType() const {
    return type;
}

void Trailer::printInfo() const {
    std::cout << "[Trailer] Type: " << type << " | Plate: " << licensePlate << "\n";
}