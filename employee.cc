#include "employee.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace lab6 {

namespace {
/// <summary>Проверяет, что число конечное и положительное.</summary>
/// <param name="x">Проверяемое число.</param>
/// <returns>То же число.</returns>
/// <exception cref="std::invalid_argument">Число недопустимо.</exception>
double CheckPositive(double x) {
  if (!std::isfinite(x) || x <= 0) {
    throw std::invalid_argument("Параметр должен быть положительным числом.");
  }
  return x;
}
}  // namespace

Employee::Employee(const std::string& name) : name_(name) {
  if (name.find_first_not_of(" \t") == std::string::npos) {
    throw std::invalid_argument("Имя не должно быть пустым.");
  }
}

const std::string& Employee::getName() const { return name_; }

void Employee::PrintName() const { std::cout << "Имя: " << name_ << '\n'; }

SalariedEmployee::SalariedEmployee(const std::string& name, double salary,
                                   double bonus)
    : Employee(name),
      salary_(CheckPositive(salary)),
      bonus_(CheckPositive(bonus)) {}

double SalariedEmployee::value() const { return salary_ + bonus_; }

void SalariedEmployee::print() const {
  PrintName();
  std::cout << std::fixed << std::setprecision(2) << "Тип: окладник\n"
            << "Оклад: " << salary_ << " руб., премия: " << bonus_ << " руб.\n"
            << "Зарплата: " << value() << " руб.\n";
}

HourlyEmployee::HourlyEmployee(const std::string& name, double hours,
                               double rate)
    : Employee(name),
      hours_(CheckPositive(hours)),
      rate_(CheckPositive(rate)) {}

double HourlyEmployee::value() const { return hours_ * rate_; }

void HourlyEmployee::print() const {
  PrintName();
  std::cout << std::fixed << std::setprecision(2) << "Тип: почасовая оплата\n"
            << "Часы: " << hours_ << ", ставка: " << rate_ << " руб./ч\n"
            << "Зарплата: " << value() << " руб.\n";
}

PieceworkEmployee::PieceworkEmployee(const std::string& name, int count,
                                     double price)
    : Employee(name), count_(count), price_(CheckPositive(price)) {
  if (count < 0) {
    throw std::invalid_argument("Число изделий не может быть отрицательным.");
  }
}

double PieceworkEmployee::value() const { return count_ * price_; }

void PieceworkEmployee::print() const {
  PrintName();
  std::cout << std::fixed << std::setprecision(2) << "Тип: сдельщик\n"
            << "Изделий: " << count_ << ", за изделие: " << price_ << " руб.\n"
            << "Зарплата: " << value() << " руб.\n";
}

}  // namespace lab6
