#include <iostream>
#include <limits>
#include <string>

bool AskRepeat();

void ClearInput();

int ReadPositiveInt(const char* prompt);

int CountDigits(int num);

// Возведение целого числа в целую неотрицательную степень без <cmath>.
long long IntPow(int base, int exponent);

bool YesArmstrong(int num);

int main() {

    std::cout << "Задание 7: Нахождение чисел Армстронга меньше вводимого числа \n"
              << "Выполнил: Шудрик Александр \n";

  do{
    const int start = ReadPositiveInt("Введите число (выведутся числа Армстронга меньше него): ");

  bool found = false;
  for (int num = 1; num < start; ++num) {
    if (YesArmstrong(num)) {
      std::cout << num << '\n';
      found = true;
    }
  }

  if (!found) {
    std::cout << "Чисел Армстронга меньше " << start << " нет.\n";
  }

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
   while (true) {
    std::cout << prompt;
    std::string text;
    std::cin >> text;
    ClearInput();

    bool only_digits = true;
    for (char symbol : text) {
      if (symbol < '0' || symbol > '9') {
        only_digits = false;
        break;
      }
    }

    if (!only_digits) {
      std::cout << "Ошибка: введите целое положительное число без знаков и букв.\n";
    } else if (text[0] == '0') {
      std::cout << "Ошибка: число не должно начинаться с нуля.\n";
    } else if (text.size() > 9) {
      std::cout << "Ошибка: слишком большое число (не более 9 цифр).\n";
    } else {
      return std::stoi(text);
    }
  }
}

int CountDigits(int num) {
  int count = 0;
  while (num > 0) {
    num /= 10;
    ++count;
  }
  return count;
}

long long IntPow(int base, int exponent) {
  long long result = 1;
  for (int i = 0; i < exponent; ++i) {
    result *= base;
  }
  return result;
}

bool YesArmstrong(int num) {
  const int digits = CountDigits(num);
  long long sum = 0;
  int rest = num;
  while (rest > 0) {
    sum += IntPow(rest % 10, digits);
    rest /= 10;
  }
  return sum == num;
}
