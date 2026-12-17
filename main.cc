#include <exception>
#include <iostream>

#include "input.h"
#include "tasks.h"

/// <summary>Точка входа: меню лабораторной работы.</summary>
/// <returns>0 при обычном завершении, 1 при ошибке.</returns>
int main() {
  try {
    while (true) {
      std::cout << "\n===== Лабораторная работа №6, вариант 3 =====\n"
                << "1 - Наследование (сотрудники)\n"
                << "2 - Абстрактный класс и полиморфизм\n"
                << "3 - Шаблон функции countEqual\n"
                << "4 - Шаблон класса UniqueList\n"
                << "0 - Выход\n";
      switch (lab6::ReadInt("Ваш выбор: ", 0, 4)) {
        case 1:
          lab6::RunTask1();
          break;
        case 2:
          lab6::RunTask2();
          break;
        case 3:
          lab6::RunTask3();
          break;
        case 4:
          lab6::RunTask4();
          break;
        case 0:
          return 0;
        default:
          break;
      }
    }
  } catch (const std::exception& error) {
    std::cout << "\nОшибка: " << error.what() << '\n';
    return 1;
  }
}
