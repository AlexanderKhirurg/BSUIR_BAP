#include <iostream>
#include <iomanip>
#include <limits>
#include <vector>
#include <random>
#include <string>

using std::cout;
using Matrix = std::vector<std::vector<double>>;

void ClearInput();

double ReadDouble();

int ReadChoice();

int ReadSize();

std::string Line(int length);

void out_matrix(const Matrix& a);

void calculate(const Matrix& a);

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

int ReadSize() {
    int size = 0;
    cout << "╭───────────────────────────────────────╮\n"
            "| Введите порядок матрицы N (от 1 до " << MAX_SIZE << ")|\n"
            "╰───────────────────────────────────────╯\n"
            "\n";
    while (true) {
    std::cin >> size;
    if (std::cin.fail() || std::cin.peek() != '\n') {
         cout << "╭──────────────────────────────────╮\n"
                 "| Ошибка: Введите корректное число |\n"
                 "╰──────────────────────────────────╯\n"
                 "\n";
        ClearInput();
  }
   else if (size < 1 || size > MAX_SIZE) {
         cout << "╭──────────────────────────────────────────╮\n"
                 "| Ошибка: Порядок матрицы вне допустимых   |\n"
                 "| значений                                 |\n"
                 "╰──────────────────────────────────────────╯\n"
                 "\n";
  }
   else {
        return size;
    }
  }
}

std::string Line(int length) {
    std::string result;
    for (int i = 0; i < length; ++i) {
        result += "─";
    }
    return result;
}

void out_matrix(const Matrix& a) {
    int n = a.size();
    int width = n * 8 + 2;

    cout << "\n╭" << Line(width) << "╮\n";
    cout << "|" << std::setw((width + 20) / 2) << "Получившаяся матрица"
         << std::setw(width - (width + 20) / 2) << "|\n";
    cout << "├" << Line(width) << "┤\n";
    for (int i = 0; i < n; ++i) {
        cout << "| ";
        for (int j = 0; j < n; ++j) {
            cout << std::setw(8) << std::fixed << std::setprecision(2) << a[i][j];
        }
        cout << " |\n";
    }
    cout << "╰" << Line(width) << "╯\n"
            "\n";
}

void calculate(const Matrix& a) {
    int n = a.size();
    double sum = 0;
    double prod = 1;
    int count = 0;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            bool top    = (i < j) && (i + j < n - 1);
            bool bottom = (i > j) && (i + j > n - 1);
            if (top || bottom) {
                sum += a[i][j];
                prod *= a[i][j];
                ++count;
            }
        }
    }

    if (count == 0) {
        cout << "╭───────────────────────────────────────────────────────╮\n"
                "| В заштрихованной части нет элементов (N слишком мало) |\n"
                "╰───────────────────────────────────────────────────────╯\n"
                "\n";
        return;
    }

    cout << "╭───────────────────────────────────────╮\n"
            "| Элементов в заштрихованной части: " << count << " |\n"
            "╰───────────────────────────────────────╯\n";
    cout << "╭──────────────────────────────────────────╮\n"
            "| Сумма элементов: " << sum << " |\n"
            "╰──────────────────────────────────────────╯\n";
    cout << "╭──────────────────────────────────────────╮\n"
            "| Произведение элементов: " << prod << " |\n"
            "╰──────────────────────────────────────────╯\n"
            "\n";
}

void user_num() {
    int n = ReadSize();
    Matrix a(n, std::vector<double>(n));

    cout << "╭──────────────────────────────────╮\n"
            "| Введите " << n * n << " элементов матрицы |\n"
            "╰──────────────────────────────────╯\n"
            "\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            a[i][j] = ReadDouble();
        }
    }
    out_matrix(a);
    calculate(a);
}

void random_num() {
    int n = ReadSize();
    Matrix a(n, std::vector<double>(n));

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> distr(1.0, 10.0);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            a[i][j] = distr(gen);
        }
    }
    out_matrix(a);
    calculate(a);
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