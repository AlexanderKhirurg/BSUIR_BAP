#include <iostream>
#include <limits>
#include <array>
#include <random>
#include <algorithm>

void ClearInput();

double ReadDouble();

int ReadChoice();

void user_num();

void random_num();

int menu();

using std::cout;

 const int MAX_SIZE = 10;

int main() {

    cout  << "╭───────────────────────────────────────────────────────────────╮\n"
             "|                    <Задание 1|Вариант 13>                     |\n"
             "|                  Выполнил: Шудрик Александр                   |\n"
             "╰───────────────────────────────────────────────────────────────╯\n"
             "\n"
             "╭───────────────────────────────────────────────────────────────╮\n"
             "|                            <ЦЕЛЬ>                             |\n"
             "|   Определить количество элементов, значение которых больше    |\n"
             "|   среднего значения всех элементов статического массива       |\n"
             "╰───────────────────────────────────────────────────────────────╯\n"
             "\n";

    menu();
    return 0;
}

void ClearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
}

double ReadDouble() {
    double start = 0;
    while (true) {
    std::cin >> start;
    if (std::cin.fail() || std::cin.peek() != '\n') {
         cout << "╭──────────────────────────────────╮\n"
                 "| Ошибка: Введите корректное число |\n"
                 "╰──────────────────────────────────╯\n"
                 "\n";
        ClearInput();
  }
   else {
        return start;
    }
  }
}

int ReadChoice() {
    int choice = 0;
    while (true) {
    std::cin >> choice;
    if (std::cin.fail() || std::cin.peek() != '\n') {
         cout << "╭──────────────────────────────────╮\n"
                 "| Ошибка: Введите корректное число |\n"
                 "╰──────────────────────────────────╯\n"
                 "\n";
        ClearInput();
  }
   else if (choice < 1 || choice > 3) {
         cout << "╭──────────────────────────────────────────╮\n"
                 "| Ошибка: Выберете вариант из предложенных |\n"
                 "╰──────────────────────────────────────────╯\n"
                 "\n";
  }
   else {
        return choice;
    }
  }
}

void out_array(const std::array<double, MAX_SIZE>& arr) {
              cout << "╭──────────────────────────────────────────────────────────────────────────────────────────────────────────╮\n"
                           "| Получившийся массив: [ ";
            for (double num : arr) {
                cout << num << " ";
            } 
              cout << "]  |\n"
                           "╰──────────────────────────────────────────────────────────────────────────────────────────────────────────╯\n"
                           "\n";

          double sum = 0;
     for (double num : arr) {
        sum += num;
     }

     double mean_value = sum / MAX_SIZE;
     cout << "╭───────────────────────────╮\n"
             "| Среднее значение: " << mean_value << " |\n"
             "╰───────────────────────────╯\n";
     int count = 0;
     for ( double num : arr) {
        if (num > mean_value) {
            ++count;
        }   
      }
     cout << "╭─────────────────────────────────────╮\n"
             "| Колво элеменотов больше среднего: " << count << " |\n"
             "╰─────────────────────────────────────╯\n"
             "\n";
}

void user_num() {
     std::array<double, MAX_SIZE> arr{};
          cout << "╭──────────────────────────────╮\n"
                  "| Введите " << arr.size() << " элементов массива |\n"
                  "╰──────────────────────────────╯\n"
                  "\n";
            for (int i = 0; i < MAX_SIZE; ++i) {
        arr.at(i) = ReadDouble();
            }
    out_array(arr);
}

void random_num() {
        
     std::array<double, 10> arr{};
     std::random_device rd;
     std::mt19937 gen(rd());
     std::uniform_real_distribution<double> distr(1.0, 100.0);

     std::generate(arr.begin(), arr.end(), [&]() {
        return distr(gen);
     });
     out_array(arr);
    }

int menu() {
  while(true) {
    cout << "╭───────────────────────────────────────────────────────────────────────╮\n"
            "|                                <МЕНЮ>                                 |\n"
            "|          1. Выполнить программу с рандомными значениями               |\n"
            "|          2. Выполнить программу с вводными данными                    |\n"
            "|          3. Завершить программу                                       |\n"
            "╰───────────────────────────────────────────────────────────────────────╯\n"
            "\n";
    cout << "╭────╮\n| ";
    int choice = ReadChoice();
    cout << "╰────╯\n";

      switch (choice)
        {
        case 1:
            random_num();
            break;
        case 2:
            user_num();
            break;            
        case 3:
          cout << "╭───────────────────────────────────────────────────────────────────────╮\n"
                  "|        Спасибо за использование программы. До скорых встреч!          |\n"
                  "╰───────────────────────────────────────────────────────────────────────╯\n";
          return 0;
        }
    }
    return 0;
}
