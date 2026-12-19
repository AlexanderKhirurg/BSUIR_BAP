#include <iostream>
#include <string>
#include <limits>
#include <array>
#include <random>
#include <algorithm>

bool AskRepeat();
void ClearInput();
double ReadDouble();
int ReadChoice();
void user_num();
void random_num();
int menu();

const int MAX_SIZE = 10; // Сделано константой

int main() {
    // Установка корректного вывода кириллицы в консоли
    std::setlocale(LC_ALL, "Russian");

    std::cout << "╭───────────────────────────────────────────────────────────────────────╮\n"
              << "| <Задание 1|Вариант 13>                                                |\n"
              << "| Выполнил: Шудрик Александр                                            |\n"
              << "╰───────────────────────────────────────────────────────────────────────╯\n" << "\n"
              << "╭───────────────────────────────────────────────────────────────────────╮\n"
              << "| <ЦЕЛЬ>                                                                |\n"
              << "| Определить количество элементов, значение которых больше среднего     |\n"
              << "| значения всех элементов статического массива                          |\n"
              << "╰───────────────────────────────────────────────────────────────────────╯\n" << '\n';
    
    menu();
    return 0;
}

void ClearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool AskRepeat() {
    while (true) {
        std::cout << "Желаете продолжить? y/n: ";
        std::string answer;
        std::cin >> answer;
        ClearInput();
        if (answer == "y") {
            return true;
        }
        if (answer == "n") {
            std::cout << "Спасибо за использование программы. До скорых встреч!\n";
            return false;
        }
        else {
            std::cout << "Ошибка: введите y или n. \n";
        }
    }
}

double ReadDouble() {
    double start = 0;
    while (true) {
        std::cin >> start;
        if (std::cin.fail() || std::cin.peek() != '\n') {
            std::cout << "Ошибка: введите корректное число. \n";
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
            std::cout << "Ошибка: Выберите вариант из предложенных (1, 2 или 3). \n";
            ClearInput();
        } 
        else if (choice < 1 || choice > 3) {
            std::cout << "Ошибка: Выберите вариант из предложенных (1, 2 или 3). \n";
        } 
        else {
            return choice;
        }
    }
}

void process_array(const std::array<double, MAX_SIZE>& arr) {
    std::cout << "Получившийся массив: [ ";
    for (double num : arr) {
        std::cout << num << " ";
    }
    std::cout << "] \n";

    // Считаем сумму
    double sum = 0;
    for (double num : arr) {
        sum += num; // Исправлено: += вместо =+
    }

    // Считаем среднее
    double mean_value = sum / MAX_SIZE;
    std::cout << "Среднее значение: " << mean_value << "\n";

    // Считаем элементы больше среднего
    int count = 0; // Исправлено: инициализация и вынос из цикла
    for (double num : arr) {
        if (num > mean_value) {
            ++count;
        }
    }
    std::cout << "Количество элементов больше среднего: " << count << "\n\n";
}

void user_num() {
    std::array<double, MAX_SIZE> arr{};
    std::cout << "Введите " << arr.size() << " элементов массива: \n";
    for (int i = 0; i < MAX_SIZE; ++i) { // Исправлено: строго меньше (<) вместо (<=)
        arr.at(i) = ReadDouble();
    }
    process_array(arr);
}

void random_num() {
    std::array<double, MAX_SIZE> arr{};
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> distr(1.0, 100.0); // Для работы с double лучше вещественное распределение
    
    std::generate(arr.begin(), arr.end(), [&]() { return distr(gen); });
    
    process_array(arr);
}

int menu() {
    while (true) { // Исправлено: цикл обернут вокруг всего меню, чтобы оно могло повторяться
        std::cout << "╭───────────────────────────────────────────────────────────────────────╮\n"
                  << "| <МЕНЮ>                                                                |\n"
                  << "| 1. Выполнить программу с рандомными значениями                        |\n"
                  << "| 2. Выполнить программу с вводными данными                             |\n"
                  << "| 3. Завершить программу                                                |\n"
                  << "╰───────────────────────────────────────────────────────────────────────╯\n" << "\n";

        std::cout << "╭────╮\n| ";
        int choice = ReadChoice(); // Используем валидацию выбора
        std::cout << "╰────╯\n";

        switch (choice) {
            case 1:
                random_num();
                break;
            case 2:
                user_num();
                break;
            case 3:
                std::cout << "╭───────────────────────────────────────────────────────────────────────╮\n"
                          << "| Спасибо за использование программы. До скорых встреч!                 |\n"
                          << "╰───────────────────────────────────────────────────────────────────────╯\n";
                return 0;
        }

        // Спрашиваем, нужно ли продолжить работу с меню
        if (!AskRepeat()) {
            break;
        }
    }
    return 0;
}
