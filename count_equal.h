#ifndef LAB6_COUNT_EQUAL_H_
#define LAB6_COUNT_EQUAL_H_

#include <cstddef>
#include <vector>

namespace lab6 {

/// <summary>Считает элементы, равные заданному.</summary>
/// <typeparam name="T">Тип элементов с операцией ==.</typeparam>
/// <param name="data">Исходный вектор (не изменяется).</param>
/// <param name="x">Искомое значение.</param>
/// <returns>Количество элементов, равных x; для пустого вектора 0.</returns>
template <typename T>
std::size_t countEqual(const std::vector<T>& data, const T& x) {
  std::size_t count = 0;
  for (const T& item : data) {
    if (item == x) {
      ++count;
    }
  }
  return count;
}

}  // namespace lab6

#endif  // LAB6_COUNT_EQUAL_H_
