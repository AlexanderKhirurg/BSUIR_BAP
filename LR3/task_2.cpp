#include <iostream>
#include <cmath>
#include <iomanip>
#include <limits>
#include <string>

void ClearInput();

bool AskRepeat();

int main() {

    std::cout << "Задание 2: Сумма ряда по общему члену \n"
              << "Выполнил: Шудрик Александр \n";

    constexpr double kEpsilon = 1e-3;
    double sum = 0.0;
    double term = 0.0;
    int n = 0;
    
do{
    do {
        ++n;
        term = 1.0 / std::pow(2, n) + 1.0 / std::pow(3, n);
        sum += term;
    } while  ( term >= kEpsilon );

    std::cout << std::fixed << std::setprecision(3);

    std::cout <<"Результат: " << sum << '\n';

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