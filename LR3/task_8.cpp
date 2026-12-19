#include <iostream>
#include <limits>
#include <string>

void ClearInput();

bool AskRepeat();

int ReadInt(const char* prompt);

int ReadPositiveInt(const char* prompt);

int main() {

        std::cout << "Задание 8: Поиск значения ряда \n"
                  << "Выполнил: Шудрик Александр \n";

     do {
      long long a = ReadInt("Введите первый член последовательности: ");
      const int n = ReadPositiveInt("Введите количество членов последовательности: ");
      long long sum = 0;
    
      for (int i = 0; i < n; ++i) {
       sum += a;
        if(i < n - 1) {
         a *= -2;
        }
      }

     std::cout << "Ответ: " << sum << '\n';

     } while(AskRepeat());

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
    if ( answer == "y") {
    return true;
    }
    if( answer == "n" ) {
        return false;
    }
    std::cout << "Ошибка: введите y или n. \n";

  }
}

int ReadInt(const char* prompt) {
    int start = 0;
    while (true) {
    std::cout << prompt;
    std::cin >> start;
    if (std::cin.fail() || std::cin.peek() != '\n') {
        std::cout << "Ошибка: введите число типа int. \n";
        ClearInput();
  } else {
    return start;
    }
  }
}

int ReadPositiveInt(const char* prompt) {
    int start = 0;
    while (true) {
    std::cout << prompt;
    std::cin >> start;
    if (std::cin.fail() || std::cin.peek() != '\n') {
        std::cout << "Ошибка: введите число типа int. \n";
        ClearInput();
    } else if (start <= 0) {
        std::cout << "Ошибка: Введите положительное число. \n";
    } else {
        return start;
    }
  }
}
