#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

constexpr double kPi = 3.14159265358979323846;
constexpr double kTwoPi = 2.0 * kPi;
constexpr double kLn2 = 0.69314718055994530942;
constexpr double kMaxAbsX = 1e6;

bool AskRepeat();

void ClearInput();

double ReadAntiZero(const char* prompt);

double Absolute(double value);

double ReduceAngle(double x);

double Sine(double x);

double Cosine(double x);

double NaturalLog(double y);

int main() {

    std::cout << "Задание 6: Выбор наименьшего значения из a = sinx, b = cosx, c = ln|x| \n"
              << "Выполнил: Шудрик Александр \n";

  do {
    const double x = ReadAntiZero("Введите значение x (не 0): ");
    const double a = Sine(x);
    const double b = Cosine(x);
    const double c = NaturalLog(Absolute(x));

    double min_value = c;
    if (a <= b && a <= c) {
      min_value = a;
    } else if (b <= c) {
      min_value = b;
    }

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Минимальное значение: " << min_value << '\n';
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

double ReadAntiZero(const char* prompt) {
  double value = 0.0;
  while (true) {
    std::cout << prompt;
    std::cin >> value;
    if (std::cin.fail() || std::cin.peek() != '\n') {
      std::cout << "Ошибка: введите число.\n";
      ClearInput();
    } else if (value == 0.0) {
      std::cout << "Логарифмируемое число не может равняться нулю.\n";
    } else if (value > kMaxAbsX || value < -kMaxAbsX) {
      std::cout << "Ошибка: |x| не должен превышать 1000000.\n";
    } else {
      return value;
    }
  }
}

double Absolute(double value) {
  return value < 0.0 ? -value : value;
}

// Приводит угол к отрезку [-pi, pi], вычитая целое число полных оборотов.
double ReduceAngle(double x) {
  const long long turns = static_cast<long long>(x / kTwoPi);
  x -= turns * kTwoPi;
  if (x > kPi) {
    x -= kTwoPi;
  } else if (x < -kPi) {
    x += kTwoPi;
  }
  return x;
}

// sin x = x - x^3/3! + x^5/5! - ...
double Sine(double x) {
  x = ReduceAngle(x);
  double term = x;
  double sum = x;
  for (int k = 1; k <= 20; ++k) {
    term *= -x * x / ((2.0 * k) * (2.0 * k + 1.0));
    sum += term;
  }
  return sum;
}

// cos x = 1 - x^2/2! + x^4/4! - ...
double Cosine(double x) {
  x = ReduceAngle(x);
  double term = 1.0;
  double sum = 1.0;
  for (int k = 1; k <= 20; ++k) {
    term *= -x * x / ((2.0 * k - 1.0) * (2.0 * k));
    sum += term;
  }
  return sum;
}

// ln y для y > 0. Представляем y = m * 2^e, где 1 <= m < 2, тогда
// ln y = ln m + e * ln 2, а ln m = 2 * (z + z^3/3 + z^5/5 + ...),
// где z = (m - 1) / (m + 1).
double NaturalLog(double y) {
  int exponent = 0;
  while (y >= 2.0) {
    y /= 2.0;
    ++exponent;
  }
  while (y < 1.0) {
    y *= 2.0;
    --exponent;
  }

  const double z = (y - 1.0) / (y + 1.0);
  const double z_squared = z * z;
  double power = z;
  double sum = 0.0;
  for (int k = 0; k < 20; ++k) {
    sum += power / (2 * k + 1);
    power *= z_squared;
  }
  return 2.0 * sum + exponent * kLn2;
}