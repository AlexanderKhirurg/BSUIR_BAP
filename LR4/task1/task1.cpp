#include <iostream>
#include <iomanip>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <string>


void ClearInput();

double ReadDouble();

int ReadChoice();

void out_array(double array[], int size);

void user_num();

void random_num();

int menu();

using std::cout;

const int MAX_SIZE = 10;

int main() {

    cout  << "╭───────────────────────────────────────────────────────────────╮\n"
             "|                    <Задание 1|Вариант 13>                     |\n"
             "|                  Выполнил: Шудрик Александр                   |\n"
             "╰───────────────────────────────────────────────────────────────╯\n\n"
             "╭───────────────────────────────────────────────────────────────╮\n"
             "|                            <ЦЕЛЬ>                             |\n"
             "|   Определить количество элементов, значение которых больше    |\n"
             "|   среднего значения всех элементов статического массива       |\n"
             "╰───────────────────────────────────────────────────────────────╯\n\n";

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
  } else if(start > 1e15) {
         cout << "╭───────────────────────────────────────╮\n"
                 "| Ошибка: Число вне допустимых значений |\n"
                 "╰───────────────────────────────────────╯\n"
                 "\n";
  } else {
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

void out_array(double arr[], int MAX_SIZE) {
      cout << "╭───────────────────────────────────────────────────────────────────────────────────────╮\n"
                           "| Получившийся массив: [ ";
            for (int i = 0; i < MAX_SIZE; i++) {
                cout << std::fixed << std::setprecision(2) <<  arr[i] << " ";
            } 
              cout << "]  |\n"
                           "╰───────────────────────────────────────────────────────────────────────────────────────╯\n"
                           "\n";

          double sum = 0;
     for (int i = 0; i < MAX_SIZE; i++) {
        sum += arr[i];
     }

     double mean_value = sum / MAX_SIZE;
     cout << "╭───────────────────────────╮\n"
             "| Среднее значение: " << mean_value << "   |\n"
             "╰───────────────────────────╯\n";
     int count = 0;
     for (int i = 0; i < MAX_SIZE; i++) {
        if (arr[i] > mean_value) {
            ++count;
        }   
      }
     cout << "╭─────────────────────────────────────╮\n"
             "| Колво элеменотов больше среднего: " << count << " |\n"
             "╰─────────────────────────────────────╯\n\n";
}

void user_num() {
     double arr[MAX_SIZE];
          cout << "╭──────────────────────────────╮\n"
                  "| Введите " << MAX_SIZE << " элементов массива |\n"
                  "╰──────────────────────────────╯\n"
                  "\n";
            for (int i = 0; i < MAX_SIZE; ++i) {
                arr[i] = ReadDouble();
            }
    out_array(arr, MAX_SIZE);
}

void random_num() {
        
    std::srand(std::time(nullptr));
    
    int min_val = 0;
    int max_val = 100;

        double arr[MAX_SIZE]; 
            for (int i = 0; i < MAX_SIZE; i++) { 
                double f = static_cast<double>(std::rand()) / RAND_MAX;
                arr[i] = min_val + f * (max_val - min_val);
            }
    out_array(arr, MAX_SIZE);
    }

int menu() {

  while(true) {
    cout << "╭───────────────────────────────────────────────────────────────╮\n"
            "|                            <МЕНЮ>                             |\n"
            "|  1. Выполнить программу с рандомными значениями               |\n"
            "|  2. Выполнить программу с вводными данными                    |\n"
            "|  3. Завершить программу                                       |\n"
            "╰───────────────────────────────────────────────────────────────╯\n"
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
}
