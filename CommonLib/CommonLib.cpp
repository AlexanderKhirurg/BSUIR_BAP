#include "CommonLib.h"
#include <iostream>
#include <limits>
#include <iomanip>
#include <cmath>

using namespace std;

int MAX_SIZE = 100;

void ClearInput() {
    cin.clear();
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
};

int ReadSize() {

    int size = 0;

    cout << "╭───────────────────────────────────────────────────────────────╮\n"
            "| Введите размер массива (от 1 до " << MAX_SIZE << ")                          |\n"
            "╰───────────────────────────────────────────────────────────────╯\n\n";
    while (true) {
        cout << "╭────╮\n| ";
        cin >> size;
        cout << "╰────╯\n";
        if (cin.fail() || cin.peek() != '\n') {
            cout << "╭───────────────────────────╮\n"
                    "! Ошибка: Некорректный ввод !\n"
                    "╰───────────────────────────╯\n\n";
            ClearInput();
        } else if (size < 1 || size > MAX_SIZE) {
            cout << "╭─────────────────────────────╮\n"
                    "! Ошибка: Размер массива вне  !\n"
                    "!         допустимых значений !\n"
                    "╰─────────────────────────────╯\n\n";
        } else {
            return size;
        }
    }
}

int ReadChoice(int LastCh) {
    int choice = 0;

    while (true) {
        cin >> choice;
        if (cin.fail() || cin.peek() != '\n') {
            cout << "╰────╯\n"
                    "╭───────────────────────────────────────────────────────────────╮\n"
                    "! Ошибка: Некорректный ввод                                     !\n"
                    "╰───────────────────────────────────────────────────────────────╯\n\n";
            ClearInput();
            cout << "╭────╮\n| ";
        } else if (choice < 1 || choice > LastCh) {
            cout << "╰────╯\n"
                    "╭───────────────────────────────────────────────────────────────╮\n"
                    "! Ошибка: Вариант отсутствует в меню                            !\n"
                    "╰───────────────────────────────────────────────────────────────╯\n\n"
                    "╭────╮\n| ";
        } else {
            return choice;
        }
    }
}

long long ReadLongLong() {
    double val = 0;
    while (true) {
        cin >> val;
        if (cin.fail() || cin.peek() != '\n') {
            cout << "╭───────────────────────────────────────────────────────────────╮\n"
                    "! Ошибка: Некорректный ввод (введите целое число)               !\n"
                    "╰───────────────────────────────────────────────────────────────╯\n\n";
            ClearInput();
        } else if (llabs(val) > 1e18) {
            cout << "╭───────────────────────────────────────╮\n"
                    "! Ошибка: Число вне допустимых значений !\n"
                    "╰───────────────────────────────────────╯\n\n";
        } else {
            return val;
        }
    }
}

double ReadDouble() {
    double val = 0;
    while (true) {
        cin >> val;
        if (cin.fail() || cin.peek() != '\n') {
            cout << "╭───────────────────────────────────────────────────────────────╮\n"
                    "! Ошибка: Некорректный ввод (введите целое число)               !\n"
                    "╰───────────────────────────────────────────────────────────────╯\n\n";
            ClearInput();
        } else if (fabs(val) > 1e15) {
            cout << "╭───────────────────────────────────────╮\n"
                    "! Ошибка: Число вне допустимых значений !\n"
                    "╰───────────────────────────────────────╯\n\n";
        } else {
            return val;
        }
    }
}

double** td_D_matrix(int& n, int& k) {

    cout << "╭──────────────────╮\n"
            "| Количество строк |\n"
            "╰──────────────────╯\n";
        n = ReadSize();
    cout << "╭─────────────────────╮\n"
            "| Количество столбцов |\n"
            "╰─────────────────────╯\n";
        k = ReadSize();

    double** matrix = new double*[n];
        for (int i = 0; i < n; i++) {
        matrix[i] = new double[k];
        }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < k; j++) {
            cout << "M[" << i << "][" << j << "] = ";
            matrix[i][j] = ReadDouble();
        }
    }

    cout << "\n╭───────────────────────────────────────────────────────────────╮\n"
              "| Получившаяся матрица\n"
              "├───────────────────────────────────────────────────────────────┤\n";
    for (int i = 0; i < n; i++) {
        cout << "| ";
        for (int j = 0; j < k; j++) {
            cout << std::fixed << std::setprecision(2) << matrix[i][j] << "    ";
        }
        cout << "\n";
    }
    cout << "╰───────────────────────────────────────────────────────────────╯\n\n";
    return matrix;
}

long long** td_LL_matrix(int& n, int& k) {

    cout << "╭──────────────────╮\n"
            "| Количество строк |\n"
            "╰──────────────────╯\n";
        n = ReadSize();
    cout << "\n╭─────────────────────╮\n"
            "| Количество столбцов |\n"
            "╰─────────────────────╯\n";
        k = ReadSize();

    long long** matrix = new long long*[n];
        for (int i = 0; i < n; i++) {
        matrix[i] = new long long[k];
        }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < k; j++) {
            cout << "M[" << i << "][" << j << "] = ";
            matrix[i][j] = ReadLongLong();
        }
    }

    cout << "\n╭───────────────────────────────────────────────────────────────╮\n"
              "| Получившаяся матрица\n"
              "├───────────────────────────────────────────────────────────────┤\n";
    for (int i = 0; i < n; i++) {
        cout << "| ";
        for (int j = 0; j < k; j++) {
            cout << std::fixed << std::setprecision(2) << matrix[i][j] << "    ";
        }
        cout << "\n";
    }
    cout << "╰───────────────────────────────────────────────────────────────╯\n\n";
    return matrix;
}

//не рабочая
void td_D_random_num() {
    srand(time(nullptr));
    int min_val = -100;
    int max_val = 100;

    cout << "╭──────────────────╮\n"
            "| Количество строк |\n"
            "╰──────────────────╯\n";
        int n = ReadSize();
    cout << "╭─────────────────────╮\n"
            "| Количество столбцов |\n"
            "╰─────────────────────╯\n";
        int k = ReadSize();

    double** matrix = new double*[n];
        for (int i = 0; i < n; i++) {
            matrix[i] = new double[k];
        }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < k; j++) {
            double f = static_cast<double>(std::rand()) / RAND_MAX;
                matrix[i][j] = min_val + f * (max_val - min_val);
        }
    }

        for (int j = 0; j < k; ++j) {
            delete[] matrix[j];
        }
    delete[] matrix;
}