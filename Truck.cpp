#include "Truck.h"
#include <iostream>

Truck::Truck(const std::string& make, const std::string& model, int year,
    const std::string& licensePlate, int mileage)
    : make(make), model(model), year(year), licensePlate(licensePlate),
    mileage(mileage), attachedTrailer(nullptr) {
}

const std::string& Truck::getMake() const {
    return make;
}

const std::string& Truck::getModel() const {
    return model;
}

int Truck::getYear() const {
    return year;
}

const std::string& Truck::getLicensePlate() const {
    return licensePlate;
}

int Truck::getMileage() const {
    return mileage;
}

void Truck::addMileage(int distance) {
    // Guard against negative trips corrupting the odometer
    if (distance > 0) {
        mileage += distance;
    }
}

void Truck::resetMileage() {
    mileage = 0;
}

void Truck::attachTrailer(std::shared_ptr<Trailer> trailer) {
    // Taking the parameter by value + moving it in avoids an extra atomic
    // refcount increment: ownership is transferred straight into the member.
    attachedTrailer = std::move(trailer);
}

void Truck::detachTrailer() {
    // Drops this truck's share of ownership. If the fleet (or another
    // structure) still holds a shared_ptr to the same Trailer, it remains
    // alive and can be handed to a different truck.
    attachedTrailer.reset();
}

bool Truck::hasTrailer() const {
    return attachedTrailer != nullptr;
}

const std::shared_ptr<Trailer>& Truck::getTrailer() const {
    return attachedTrailer;
}

void Truck::printInfo() const {
    std::cout << "[Truck] " << year << " " << make << " " << model
        << " | Plate: " << licensePlate
        << " | Mileage: " << mileage << " km | Trailer: ";

    if (attachedTrailer) {
        std::cout << attachedTrailer->getTrailerType()
            << " (" << attachedTrailer->getLicensePlate() << ")";
    }
    else {
        std::cout << "None";
    }

    std::cout << "\n";
}