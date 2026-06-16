#include "Employee.h"

Employee::Employee(const std::string& name, double baseSalary, const std::string& role)
    : name(name), baseSalary(baseSalary), role(role) {
}

const std::string& Employee::getName() const {
    return name;
}

double Employee::getBaseSalary() const {
    return baseSalary;
}

const std::string& Employee::getRole() const {
    return role;
}