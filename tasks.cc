#include "tasks.h"

#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "count_equal.h"
#include "employee.h"
#include "input.h"
#include "record.h"
#include "unique_list.h"

namespace lab6 {

namespace {
using Staff = std::vector<std::unique_ptr<Employee>>;

/// <summary>Выводит сведения о любом сотруднике через базовый класс.</summary>
/// <param name="employee">Сотрудник.</param>
void ShowEmployee(const Employee& employee) {
  employee.print();
  std::cout << '\n';
}

/// <summary>Выводит сотрудников, сумму, среднее и максимум.</summary>
/// <param name="staff">Коллекция сотрудников.</param>
void ProcessStaff(const Staff& staff) {
  double sum = 0;
  const Employee* best = nullptr;
  for (const auto& employee : staff) {
    ShowEmployee(*employee);
    sum += employee->value();
    // строгое сравнение: при равенстве остаётся первый
    if (best == nullptr || employee->value() > best->value()) {
      best = employee.get();
    }
  }

  std::cout << std::fixed << std::setprecision(2) << "Сумма зарплат: " << sum
            << " руб.\n";
  if (staff.empty()) {
    std::cout << "Коллекция пуста: среднее и максимум не вычисляются.\n";
    return;
  }
  std::cout << "Средняя зарплата: " << sum / staff.size() << " руб.\n"
            << "Максимальная зарплата: " << best->getName() << " ("
            << best->value() << " руб.)\n";
}

/// <summary>Проверяет countEqual на одном векторе.</summary>
/// <typeparam name="T">Тип элементов.</typeparam>
/// <param name="title">Название проверки.</param>
/// <param name="data">Вектор.</param>
/// <param name="x">Искомое значение.</param>
template <typename T>
void ShowCount(const std::string& title, const std::vector<T>& data,
               const T& x) {
  std::cout << title << ": { ";
  for (const T& item : data) {
    std::cout << item << ' ';
  }
  std::cout << "}, x = " << x << " -> " << countEqual(data, x) << '\n';
}

/// <summary>Читает окладника с клавиатуры.</summary>
/// <returns>Созданный сотрудник.</returns>
std::unique_ptr<Employee> ReadSalaried() {
  std::cout << "\nОкладник\n";
  std::string name = ReadName("Имя: ");
  double salary = ReadPositive("Оклад, руб.: ");
  double bonus = ReadPositive("Премия, руб.: ");
  return std::make_unique<SalariedEmployee>(name, salary, bonus);
}

/// <summary>Читает почасового сотрудника с клавиатуры.</summary>
/// <returns>Созданный сотрудник.</returns>
std::unique_ptr<Employee> ReadHourly() {
  std::cout << "\nПочасовая оплата\n";
  std::string name = ReadName("Имя: ");
  double hours = ReadPositive("Часы: ");
  double rate = ReadPositive("Ставка за час, руб.: ");
  return std::make_unique<HourlyEmployee>(name, hours, rate);
}

/// <summary>Читает сдельщика с клавиатуры.</summary>
/// <returns>Созданный сотрудник.</returns>
std::unique_ptr<Employee> ReadPiecework() {
  std::cout << "\nСдельщик\n";
  std::string name = ReadName("Имя: ");
  int count = ReadInt("Число изделий: ", 0, 1000000);
  double price = ReadPositive("Оплата за изделие, руб.: ");
  return std::make_unique<PieceworkEmployee>(name, count, price);
}

/// <summary>Добавляет в коллекцию сотрудников, введённых пользователем.</summary>
/// <param name="staff">Коллекция сотрудников.</param>
void AddUserEmployees(Staff* staff) {
  while (true) {
    std::cout << "\nДобавить: 1 - окладник, 2 - почасовой, 3 - сдельщик, "
                 "0 - показать итоги\n";
    switch (ReadInt("Ваш выбор: ", 0, 3)) {
      case 1:
        staff->push_back(ReadSalaried());
        break;
      case 2:
        staff->push_back(ReadHourly());
        break;
      case 3:
        staff->push_back(ReadPiecework());
        break;
      default:
        return;
    }
  }
}

/// <summary>Показывает задание 1 на данных пользователя.</summary>
void ShowUserEmployees() {
  auto salaried = ReadSalaried();
  auto hourly = ReadHourly();
  auto piecework = ReadPiecework();

  std::cout << '\n';
  ShowEmployee(*salaried);
  ShowEmployee(*hourly);
  ShowEmployee(*piecework);
}

/// <summary>Считает элементы в векторе, введённом пользователем.</summary>
/// <param name="type">Тип: 1 - int, 2 - double, 3 - string.</param>
void CountUserData(int type) {
  int n = ReadInt("Число элементов (0..100): ", 0, 100);

  if (type == 1) {
    std::vector<int> data;
    for (int i = 0; i < n; ++i) {
      data.push_back(ReadInt("Элемент: ", -1000000, 1000000));
    }
    ShowCount("Результат", data, ReadInt("Искомое x: ", -1000000, 1000000));
  } else if (type == 2) {
    std::vector<double> data;
    for (int i = 0; i < n; ++i) {
      data.push_back(ReadDouble("Элемент: "));
    }
    ShowCount("Результат", data, ReadDouble("Искомое x: "));
  } else {
    std::vector<std::string> data;
    for (int i = 0; i < n; ++i) {
      data.push_back(ReadLine("Элемент: "));
    }
    ShowCount("Результат", data, ReadLine("Искомое x: "));
  }
}

/// <summary>Читает целое число для списка.</summary>
/// <returns>Число.</returns>
int ReadIntValue() { return ReadInt("Число: ", -1000000, 1000000); }

/// <summary>Читает строку для списка.</summary>
/// <returns>Непустая строка.</returns>
std::string ReadStringValue() { return ReadName("Строка: "); }

/// <summary>Читает запись для списка.</summary>
/// <returns>Запись.</returns>
Record ReadRecordValue() {
  int id = ReadInt("id: ", 0, 1000000);
  return Record(id, ReadName("Название: "));
}

/// <summary>Меню работы с UniqueList.</summary>
/// <typeparam name="T">Тип элементов.</typeparam>
/// <param name="read_value">Функция ввода одного значения.</param>
template <typename T>
void RunListMenu(T (*read_value)()) {
  UniqueList<T> list;
  while (true) {
    std::cout << "\n1 - add, 2 - remove, 3 - contains, 4 - print, "
                 "5 - size и empty, 0 - назад\n";
    switch (ReadInt("Ваш выбор: ", 0, 5)) {
      case 1:
        list.add(read_value());
        list.print();
        break;
      case 2:
        list.remove(read_value());
        list.print();
        break;
      case 3:
        std::cout << (list.contains(read_value()) ? "есть" : "нет") << '\n';
        break;
      case 4:
        list.print();
        break;
      case 5:
        std::cout << "size: " << list.size()
                  << ", empty: " << (list.empty() ? "да" : "нет") << '\n';
        break;
      default:
        return;
    }
  }
}

}  // namespace

void RunTask1() {
  std::cout << "\n=== Задание 1. Наследование ===\n";
  ShowUserEmployees();
}

void RunTask2() {
  std::cout << "\n=== Задание 2. Полиморфизм ===\n"
            << "Введите по два сотрудника каждого типа.\n";
  Staff staff;
  for (int i = 0; i < 2; ++i) {
    staff.push_back(ReadSalaried());
    staff.push_back(ReadHourly());
    staff.push_back(ReadPiecework());
  }
  AddUserEmployees(&staff);
  std::cout << '\n';
  ProcessStaff(staff);

  // unique_ptr сам удаляет объекты при очистке вектора
  staff.clear();
  std::cout << "\nПосле clear() объектов: " << staff.size() << '\n';
  ProcessStaff(staff);
}

void RunTask3() {
  std::cout << "\n=== Задание 3. countEqual ===\n";
  while (true) {
    std::cout << "\nТип: 1 - int, 2 - double, 3 - string, 0 - назад\n";
    int type = ReadInt("Ваш выбор: ", 0, 3);
    if (type == 0) {
      return;
    }
    CountUserData(type);
  }
}

void RunTask4() {
  std::cout << "\n=== Задание 4. UniqueList ===\n";
  while (true) {
    std::cout << "\nТип: 1 - int, 2 - string, 3 - Record, 0 - назад\n";
    switch (ReadInt("Ваш выбор: ", 0, 3)) {
      case 1:
        RunListMenu(ReadIntValue);
        break;
      case 2:
        RunListMenu(ReadStringValue);
        break;
      case 3:
        RunListMenu(ReadRecordValue);
        break;
      default:
        return;
    }
  }
}

}  // namespace lab6
