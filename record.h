#ifndef LAB6_RECORD_H_
#define LAB6_RECORD_H_

#include <iostream>
#include <string>

namespace lab6 {

/// <summary>Запись с номером и названием.</summary>
class Record {
 public:
  /// <summary>Создаёт запись.</summary>
  /// <param name="id">Номер записи.</param>
  /// <param name="name">Название.</param>
  Record(int id, const std::string& name);

  /// <summary>Сравнивает записи по id.</summary>
  /// <param name="other">Вторая запись.</param>
  /// <returns>true, если id совпадают.</returns>
  bool operator==(const Record& other) const;

  /// <summary>Задаёт порядок записей по id.</summary>
  /// <param name="other">Вторая запись.</param>
  /// <returns>true, если id меньше.</returns>
  bool operator<(const Record& other) const;

  /// <summary>Выводит запись в поток.</summary>
  /// <param name="out">Поток вывода.</param>
  /// <param name="record">Выводимая запись.</param>
  /// <returns>Тот же поток.</returns>
  friend std::ostream& operator<<(std::ostream& out, const Record& record);

 private:
  int id_;
  std::string name_;
};

}  // namespace lab6

#endif  // LAB6_RECORD_H_
