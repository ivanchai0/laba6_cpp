#ifndef LAB6_INPUT_H_
#define LAB6_INPUT_H_

#include <string>

namespace lab6 {

/// <summary>Читает строку с клавиатуры.</summary>
/// <param name="prompt">Приглашение к вводу.</param>
/// <returns>Введённая строка (может быть пустой).</returns>
/// <exception cref="std::runtime_error">Поток ввода закрыт.</exception>
std::string ReadLine(const std::string& prompt);

/// <summary>Читает непустую строку, повторяя запрос при ошибке.</summary>
/// <param name="prompt">Приглашение к вводу.</param>
/// <returns>Строка, содержащая не только пробелы.</returns>
std::string ReadName(const std::string& prompt);

/// <summary>Читает целое число из заданного диапазона.</summary>
/// <param name="prompt">Приглашение к вводу.</param>
/// <param name="min">Наименьшее допустимое значение.</param>
/// <param name="max">Наибольшее допустимое значение.</param>
/// <returns>Проверенное целое число.</returns>
int ReadInt(const std::string& prompt, int min, int max);

/// <summary>Читает конечное вещественное число.</summary>
/// <param name="prompt">Приглашение к вводу.</param>
/// <returns>Проверенное число.</returns>
double ReadDouble(const std::string& prompt);

/// <summary>Читает конечное положительное число.</summary>
/// <param name="prompt">Приглашение к вводу.</param>
/// <returns>Число больше нуля.</returns>
double ReadPositive(const std::string& prompt);

}  // namespace lab6

#endif  // LAB6_INPUT_H_
