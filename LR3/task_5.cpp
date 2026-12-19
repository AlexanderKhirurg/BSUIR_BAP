#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

bool AskRepeat();

constexpr double kA = -1.0;
constexpr double kB = 1.0;

void ClearInput();

int ReadPositiveInt(const char* prompt);

double F(double x);

int main() {

    std::cout << "Задание 5: Нахождение приближенного кореня уравнения f(x) = 0 \n"
              << "Вариант 13"
              << "Выполнил: Шудрик Александр \n";

  do{
  const int parts = ReadPositiveInt("На сколько частей разделить отрезок: ");
  const double h = (kB - kA) / parts;

  double root = kA;
  double min_abs = std::fabs(F(kA));

  for (int i = 1; i <= parts; ++i) {
    const double x = kA + i * h;
    const double abs_f = std::fabs(F(x));
    if (abs_f < min_abs) {
      min_abs = abs_f;
      root = x;
    }
  }

  std::cout << std::fixed << std::setprecision(6);
  std::cout << "Шаг h = " << h << '\n'
            << "Корень x = " << root << '\n'
            << "f(x) = " << F(root) << '\n';

  } while (AskRepeat());

  return 0;
}

bool AskRepeat() {
  while (true) {
    std::cout << "Хотите повторить? (y/n): ";
    std::string answer;
    std::cin >> answer;
    ClearInput();
    if (answer == "y") {
      return true;
    }
    if (answer == "n") {
      return false;
    }
    std::cout << "Ошибка: введите 'y' или 'n'.\n";
  }
}

void ClearInput() {
  std::cin.clear();
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int ReadPositiveInt(const char* prompt) {
  int value = 0;
  while (true) {
    std::cout << prompt;
    std::cin >> value;
    if (std::cin.fail() || std::cin.peek() != '\n') {
      std::cout << "Ошибка: введите целое число.\n";
      ClearInput();
    } else if (value <= 0) {
      std::cout << "Ошибка: введите положительное целое число.\n";
    } else {
      return value;
    }
  }
}

// f(x) = sin(x) + tan(x) - 1 / (1 + x^2)
double F(double x) {
  return std::sin(x) + std::tan(x) - 1.0 / (1.0 + x * x);
}