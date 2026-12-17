#ifndef LAB6_UNIQUE_LIST_H_
#define LAB6_UNIQUE_LIST_H_

#include <cstddef>
#include <iostream>
#include <vector>

namespace lab6 {

/// <summary>Список без повторяющихся элементов.</summary>
/// <typeparam name="T">Тип с операциями == и вывода в поток.</typeparam>
template <typename T>
class UniqueList {
 public:
  /// <summary>Создаёт пустой список.</summary>
  UniqueList() = default;

  /// <summary>Добавляет значение, если его ещё нет.</summary>
  /// <param name="x">Добавляемое значение.</param>
  void add(const T& x) {
    if (!contains(x)) {
      items_.push_back(x);
    }
  }

  /// <summary>Удаляет значение; если его нет, список не меняется.</summary>
  /// <param name="x">Удаляемое значение.</param>
  void remove(const T& x) {
    for (std::size_t i = 0; i < items_.size(); ++i) {
      if (items_[i] == x) {
        items_.erase(items_.begin() + i);
        return;
      }
    }
  }

  /// <summary>Проверяет наличие значения.</summary>
  /// <param name="x">Искомое значение.</param>
  /// <returns>true, если значение есть в списке.</returns>
  bool contains(const T& x) const {
    for (const T& item : items_) {
      if (item == x) {
        return true;
      }
    }
    return false;
  }

  /// <summary>Возвращает число элементов.</summary>
  /// <returns>Размер списка.</returns>
  std::size_t size() const { return items_.size(); }

  /// <summary>Проверяет, пуст ли список.</summary>
  /// <returns>true, если элементов нет.</returns>
  bool empty() const { return items_.empty(); }

  /// <summary>Выводит элементы в порядке хранения.</summary>
  void print() const {
    if (empty()) {
      std::cout << "(список пуст)\n";
      return;
    }
    for (const T& item : items_) {
      std::cout << item << "  ";
    }
    std::cout << '\n';
  }

 private:
  std::vector<T> items_;
};

}  // namespace lab6

#endif  // LAB6_UNIQUE_LIST_H_
