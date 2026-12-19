#include <iostream>
#include <limits>
#include <string>

void ClearInput();

bool AskRepeat();

int main() {

  std::cout << "Задание 1: Сумма с формульно определенными элементами \n"
            << "Выполнил: Шудрик Александр \n";
  do {
    long long n = 0;
    int i = 1;

    while (i <= 30) {
      long long a = 0;
      long long b = 0;

      if (i % 2 != 0) {
        a = i;
        b = i * i;
      } else {
        a = i / 2;
        b = i * i * i;
      }

      n += (a - b) * (a - b);
      ++i;
    }

    std::cout << "N = " << n << '\n';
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
