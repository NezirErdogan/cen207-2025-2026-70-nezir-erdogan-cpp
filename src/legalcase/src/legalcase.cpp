#include "../header/legalcase.h"
#include <stdexcept>

using namespace Coruh::Legalcase;

double Legalcase::add(double a, double b) {
    return a + b;
}

double Legalcase::subtract(double a, double b) {
    return a - b;
}

double Legalcase::multiply(double a, double b) {
    return a * b;
}

double Legalcase::divide(double a, double b) {
    if (b == 0) {
        throw std::invalid_argument("Division by zero is not allowed.");
    }
    return a / b;
}