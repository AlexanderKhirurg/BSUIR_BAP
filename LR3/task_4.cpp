#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

// Диапазон x по условию задачи.
constexpr double kXMin = 0.1;
constexpr double kXMax = 1.0;

void ClearInput();

bool AskRepeat();

int ReadPositiveInt(const char* prompt);

double ReadX();

double SeriesSum(double x, int n);

double ExactValue(double x);

int main() {

    std::cout << "Задание 4: Подсчет значения функции с помощью ряда и с помощью стандартных функций \n"
              << "Выполнил: Шудрик Александр \n";

  std::cout << std::fixed << std::setprecision(6);

  do {
    const int n = ReadPositiveInt("Введите количество членов ряда n: ");
    const int count = ReadPositiveInt("Введите количество чисел x: ");

    for (int i = 1; i <= count; ++i) {
      const double x = ReadX();
      const double series = SeriesSum(x, n);
      const double exact = ExactValue(x);

      std::cout << "x = " << x << '\n'
                << "  S(x) (ряд)         = " << series << '\n'
                << "  Y(x) (std::log)    = " << exact << '\n'
                << "  |S(x) - Y(x)|      = " << std::fabs(series - exact)
                << '\n';
    }
  } while (AskRepeat());

  return 0;
}

void ClearInput() {
  std::cin.clear();
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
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

double ReadX() {
  double value = 0.0;
  while (true) {
    std::cout << "Введите x от " << kXMin << " до " << kXMax << ": ";
    std::cin >> value;
    if (std::cin.fail() || std::cin.peek() != '\n') {
      std::cout << "Ошибка: введите число.\n";
      ClearInput();
    } else if (value < kXMin || value > kXMax) {
      std::cout << "Ошибка: x вне допустимого диапазона.\n";
    } else {
      return value;
    }
  }
}

// S(x) = sum_{k=1..n} (-1)^k * (1 + x)^(2k) / k
double SeriesSum(double x, int n) {
  const double u = (1.0 + x) * (1.0 + x);
  double power = 1.0;
  double sum = 0.0;
  for (int k = 1; k <= n; ++k) {
    power *= u;
    const double term = power / k;
    sum += (k % 2 == 0) ? term : -term;
  }
  return sum;
}

double ExactValue(double x) {
  return std::log(1.0 / (2.0 + 2.0 * x + x * x));
}