#pragma once

#include <string>

class Employee {
protected:
    std::string name;
    double baseSalary;
    std::string role;

public:
    Employee(const std::string& name, double baseSalary, const std::string& role);

    // Virtual destructor is mandatory: without it, deleting a derived object
    // through an Employee* is undefined behaviour.
    virtual ~Employee() = default;

    // Non-copyable by default is fine here; add if the fleet needs it later.

    // Getters
    const std::string& getName() const;
    double getBaseSalary() const;
    const std::string& getRole() const;

    // Every concrete employee type must define what they actually do on shift.
    virtual void performDuties() = 0;
};#pragma once
