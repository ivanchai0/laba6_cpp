#include "input.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>

namespace lab6 {

std::string ReadLine(const std::string& prompt) {
  std::cout << prompt;
  std::string line;
  if (!std::getline(std::cin, line)) {
    throw std::runtime_error("Ввод прерван.");
  }
  return line;
}

std::string ReadName(const std::string& prompt) {
  while (true) {
    std::string line = ReadLine(prompt);
    if (line.find_first_not_of(" \t") != std::string::npos) {
      return line;
    }
    std::cout << "Ошибка: строка не должна быть пустой.\n";
  }
}

int ReadInt(const std::string& prompt, int min, int max) {
  while (true) {
    std::istringstream stream(ReadLine(prompt));
    int value = 0;
    // после числа не должно остаться лишних символов
    if (stream >> value && (stream >> std::ws).eof() && value >= min &&
        value <= max) {
      return value;
    }
    std::cout << "Ошибка: введите целое число от " << min << " до " << max
              << ".\n";
  }
}

double ReadDouble(const std::string& prompt) {
  while (true) {
    std::istringstream stream(ReadLine(prompt));
    double value = 0;
    if (stream >> value && (stream >> std::ws).eof() && std::isfinite(value)) {
      return value;
    }
    std::cout << "Ошибка: введите число (дробная часть через точку).\n";
  }
}

double ReadPositive(const std::string& prompt) {
  while (true) {
    double value = ReadDouble(prompt);
    if (value > 0) {
      return value;
    }
    std::cout << "Ошибка: число должно быть больше нуля.\n";
  }
}

}  // namespace lab6
