#pragma once

#include <exception>
#include <string>

namespace FoodDeliverySystem {
using namespace std;

class AppException : public exception {
protected:
    string message;

public:
    explicit AppException(const string& message) : message(message) {}
    const char* what() const noexcept override { return message.c_str(); }
};

class FileException : public AppException {
public:
    explicit FileException(const string& message) : AppException(message) {}
};

class ValidationException : public AppException {
public:
    explicit ValidationException(const string& message) : AppException(message) {}
};

class InsufficientFundsException : public AppException {
    double requiredAmount;
    double availableFunds;

public:
    InsufficientFundsException(double requiredAmount, double availableFunds);
    double getRequiredAmount() const { return requiredAmount; }
    double getAvailableFunds() const { return availableFunds; }
};

}
