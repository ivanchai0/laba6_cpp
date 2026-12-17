#ifndef LAB6_EMPLOYEE_H_
#define LAB6_EMPLOYEE_H_

#include <string>

namespace lab6 {

/// <summary>Абстрактный базовый класс сотрудника.</summary>
class Employee {
 public:
  /// <summary>Создаёт сотрудника.</summary>
  /// <param name="name">Непустое имя.</param>
  /// <exception cref="std::invalid_argument">Имя пустое.</exception>
  explicit Employee(const std::string& name);

  /// <summary>Копирование запрещено, чтобы не было срезки.</summary>
  Employee(const Employee&) = delete;
  /// <summary>Присваивание запрещено.</summary>
  Employee& operator=(const Employee&) = delete;

  /// <summary>Виртуальный деструктор.</summary>
  virtual ~Employee() = default;

  /// <summary>Возвращает имя сотрудника.</summary>
  /// <returns>Имя.</returns>
  const std::string& getName() const;

  /// <summary>Вычисляет зарплату.</summary>
  /// <returns>Зарплата в рублях.</returns>
  virtual double value() const = 0;

  /// <summary>Выводит сведения о сотруднике.</summary>
  virtual void print() const = 0;

 protected:
  /// <summary>Выводит общее поле — имя.</summary>
  void PrintName() const;

 private:
  std::string name_;
};

/// <summary>Сотрудник на окладе: зарплата = оклад + премия.</summary>
class SalariedEmployee : public Employee {
 public:
  /// <summary>Создаёт окладника.</summary>
  /// <param name="name">Непустое имя.</param>
  /// <param name="salary">Оклад, руб. (больше 0).</param>
  /// <param name="bonus">Премия, руб. (больше 0).</param>
  /// <exception cref="std::invalid_argument">Недопустимый параметр.</exception>
  SalariedEmployee(const std::string& name, double salary, double bonus);

  /// <summary>Вычисляет зарплату по формуле s + b.</summary>
  /// <returns>Зарплата в рублях.</returns>
  double value() const override;

  /// <summary>Выводит имя, тип, параметры и зарплату.</summary>
  void print() const override;

 private:
  double salary_;
  double bonus_;
};

/// <summary>Сотрудник с почасовой оплатой.</summary>
class HourlyEmployee : public Employee {
 public:
  /// <summary>Создаёт почасового сотрудника.</summary>
  /// <param name="name">Непустое имя.</param>
  /// <param name="hours">Отработанные часы (больше 0).</param>
  /// <param name="rate">Ставка за час, руб. (больше 0).</param>
  /// <exception cref="std::invalid_argument">Недопустимый параметр.</exception>
  HourlyEmployee(const std::string& name, double hours, double rate);

  /// <summary>Вычисляет зарплату по формуле h * p.</summary>
  /// <returns>Зарплата в рублях.</returns>
  double value() const override;

  /// <summary>Выводит имя, тип, параметры и зарплату.</summary>
  void print() const override;

 private:
  double hours_;
  double rate_;
};

/// <summary>Сотрудник со сдельной оплатой.</summary>
class PieceworkEmployee : public Employee {
 public:
  /// <summary>Создаёт сдельщика.</summary>
  /// <param name="name">Непустое имя.</param>
  /// <param name="count">Число изделий (0 или больше).</param>
  /// <param name="price">Оплата за изделие, руб. (больше 0).</param>
  /// <exception cref="std::invalid_argument">Недопустимый параметр.</exception>
  PieceworkEmployee(const std::string& name, int count, double price);

  /// <summary>Вычисляет зарплату по формуле n * p.</summary>
  /// <returns>Зарплата в рублях.</returns>
  double value() const override;

  /// <summary>Выводит имя, тип, параметры и зарплату.</summary>
  void print() const override;

 private:
  int count_;
  double price_;
};

}  // namespace lab6

#endif  // LAB6_EMPLOYEE_H_
