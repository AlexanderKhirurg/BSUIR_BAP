#include <iostream>
#include <iomanip>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <string>

using std::cout;
using std::cin;

void ClearInput();
double ReadDouble();
int ReadChoice();
int ReadSize();
void out_matrix(double** square_m, int rc);
int IntCounter(int length);
double culc(double** square_m, int rc);
void user_num();
void random_num();
int menu();

const int MAX_SIZE = 10;

int main() {

    cout  << "╭───────────────────────────────────────────────────────────────╮\n"
             "|                    <Задание 3|Вариант 13>                     |\n"
             "|                  Выполнил: Шудрик Александр                   |\n"
             "╰───────────────────────────────────────────────────────────────╯\n"
             "\n"
             "╭───────────────────────────────────────────────────────────────╮\n"
             "|                            <ЦЕЛЬ>                             |\n"
             "|   Найти сумму и произведение элементов, расположенных в       |\n"
             "|   заштрихованной части (рис. «а») динамической квадратной     |\n"
             "|   матрицы порядка N                                           |\n"
             "╰───────────────────────────────────────────────────────────────╯\n"
             "\n";

    menu();
    return 0;
}

void ClearInput() {
    cin.clear();
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

double ReadDouble() {
    double start = 0;
    while (true) {
    cin >> start;
    if (cin.fail() || cin.peek() != '\n') {
         cout << "╭───────────────────────────────────────────────────────────────╮\n"
                 "! Ошибка: Некорректный ввод                                     !\n"
                 "╰───────────────────────────────────────────────────────────────╯\n"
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
    cin >> choice;
    if (cin.fail() || cin.peek() != '\n') {
         cout << "╰────╯\n"
                 "╭───────────────────────────────────────────────────────────────╮\n"
                 "! Ошибка: Некорректный ввод                                     !\n"
                 "╰───────────────────────────────────────────────────────────────╯\n"
                 "\n";
        ClearInput();
         cout << "╭────╮\n| ";
  }
   else if (choice < 1 || choice > 3) {
         cout << "╰────╯\n"
                 "╭───────────────────────────────────────────────────────────────╮\n"
                 "! Ошибка: Вариант отсутствует в меню                            !\n"
                 "╰───────────────────────────────────────────────────────────────╯\n"
                 "\n"
                 "╭────╮\n| ";
  }
   else {
        return choice;
    }
  }
}

int ReadSize() {
    int size = 0;
    cout << "╭───────────────────────────────────────────────────────────────╮\n"
            "| Введите порядок матрицы N (от 1 до " << MAX_SIZE << ")                        |\n"
            "╰───────────────────────────────────────────────────────────────╯\n\n";
    while(true) {
    cout <<  "╭────╮\n| ";
    cin >> size;
    cout <<  "╰────╯\n";
        if (cin.fail() || cin.peek() != '\n') {
            cout << "╭───────────────────────────╮\n"
                    "! Ошибка: Некорректный ввод !\n"
                    "╰───────────────────────────╯\n\n";
            ClearInput();
        } else if (size < 1 || size > MAX_SIZE) {
            cout << "╭─────────────────────────────╮\n"
                    "! Ошибка: Порядок матрицы вне !\n"
                    "!         допустимых значений !\n"
                    "╰─────────────────────────────╯\n\n";
          } else {
                return size;
              }
    }
}

void out_matrix(double** square_m, int rc) {

    double** matrix = square_m;
    int n = rc;

    cout << "\n╭───────────────────────────────────────────────────────────────╮\n";
    cout << "| Получившаяся матрица\n";
    cout << "├───────────────────────────────────────────────────────────────┤\n";
    for (int i = 0; i < n; i++) {
        cout << "| ";
        for (int j = 0; j < n; j++) {
            cout << std::fixed << std::setprecision(2) << matrix[i][j] << "    ";
        }
        cout << "\n";
    }
    cout << "╰───────────────────────────────────────────────────────────────╯\n"
            "\n";
}

int IntCounter(int num) {
    int result = 0;
    while(num > 0) {
        num /= 10;
        ++result;
    }
    return result;
}

double culc(double** matrix, int n) {

    double sum = 0;
    double prod = 1;
    int count = 0;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            bool top    = (i < j) && (i + j < n - 1);
            bool bottom = (i > j) && (i + j > n - 1);
            if (top || bottom) {
                sum += matrix[i][j];
                prod *= matrix[i][j];
                ++count;
            }
        }
    }

    if (count == 0) {
        cout << "╭───────────────────────────────────────────────────────────────╮\n"
                "| В заштрихованной части нет элементов (N слишком мало)         |\n"
                "╰───────────────────────────────────────────────────────────────╯\n"
                "\n";
    }

    cout << "╭───────────────────────────────────────────────────────────────╮\n"
            "| Элементов в заштрихованной части: " << count << "\n"
            "╰───────────────────────────────────────────────────────────────╯\n";
    cout << "╭───────────────────────────────────────────────────────────────╮\n"
            "| Сумма элементов: " << sum << "                                \n"
            "| Произведение элементов: " << prod << "                        \n"
            "╰───────────────────────────────────────────────────────────────╯\n"
            "\n";
  return count;
}

void user_num() {

    int n = ReadSize();

    cout << "╭───────────────────────────────────────────────────────────────╮\n"
            "| Введите " << n * n << " элементов матрицы                     |\n"
            "╰───────────────────────────────────────────────────────────────╯\n\n";

    double** matrix = new double*[n];

    for (int i = 0; i < n; i++) {
        matrix[i] = new double[n];
        }
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    matrix[i][j] = ReadDouble();
                }
            }

    out_matrix(matrix, n);
    culc(matrix, n);

            for (int j = 0; j < n; ++j) {
                delete[] matrix[j];
                }
        delete[] matrix;
}

void random_num() {
    std::srand(std::time(nullptr));
    int min_val = 0;
    int max_val = 10;

    int n = ReadSize();

    double** matrix = new double*[n];

    for (int i = 0; i < n; i++) {
        matrix[i] = new double[n];
    }
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                double f = static_cast<double>(std::rand()) / RAND_MAX;
                matrix[i][j] = min_val + f * (max_val - min_val);
            }
        }
    out_matrix(matrix, n);
    culc(matrix, n);
        for (int j = 0; j < n; ++j) {
            delete[] matrix[j];
        }
    delete[] matrix;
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
          cout << "╭───────────────────────────────────────────────────────────────╮\n"
                  "|     Спасибо за использование программы. До скорых встреч!     |\n"
                  "╰───────────────────────────────────────────────────────────────╯\n";
          return 0;
        }
    }
}