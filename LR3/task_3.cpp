#include <cmath>
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

void ClearInput();

bool AskRepeat();

int main() {

     std::cout << "Задание 3: Вычисление значения функции на отрезке \n"
               << "Выполнил: Шудрик Александр \n";

    do {
        constexpr int kM = 20;
    constexpr double kA = 0.0;
    const double kB = std::acos(-1.0) / 2.0; // π/2
    const double h = (kB - kA) / kM;

    std::cout << std::fixed << std::setprecision(3);

    for (int i = 0; i <= kM; ++i){

        double X = kA + i * h;
        double y = std::sin(X) - std::cos(X);

    std::cout << "x = " << X << ", y = " << y << '\n';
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