// Задание 4.
// Проверка делимости числа на три простых числа, которые вводит
// пользователь. В этом файле нет операций умножения, деления,
// вычитания и взятия остатка: только сложение, сдвиги и побитовые.
// Сложность проверки делимости: O(n), где n - количество цифр числа.
// Сложность проверки на простоту: O(sqrt(p) * log p).

#include "Lab7.h"
#include "ConsoleUtils.h"

#include <iostream>

using namespace std;

const long long MAX_PRIME = 1000000000;

// Разность через дополнительный код: a + (~b + 1)
long long Subtract(long long first, long long second) {
    return first + (~second + 1);
}

// Остаток: вычитаем делитель, сдвинутый влево, начиная с самого большого
long long Remainder(long long value, long long divisor) {
    long long shifted = divisor;
    while ((shifted << 1) <= value) {                   // O(log(value / divisor))
        shifted <<= 1;
    }
    while (shifted >= divisor) {                        // O(log(value / divisor))
        if (value >= shifted) {
            value = Subtract(value, shifted);
        }
        shifted >>= 1;
    }
    return value;
}

bool IsPrime(long long value) {
    if (value < 2) {
        return false;
    }
    long long divisor = 2;
    long long square = 4;
    while (square <= value) {                           // O(sqrt(p) * log p)
        if (Remainder(value, divisor) == 0) {           // O(log p)
            return false;
        }
        // (d + 1)^2 = d^2 + d + d + 1
        square += divisor + divisor + 1;
        divisor++;
    }
    return true;
}

// Необязательный знак и хотя бы одна десятичная цифра
bool IsDecimalNumber(const char* number) {
    int i = (number[0] == '-' || number[0] == '+') ? 1 : 0;
    if (number[i] == '\0') {
        return false;
    }
    while (number[i] != '\0') {                         // O(n)
        if (number[i] < '0' || number[i] > '9') {
            return false;
        }
        i++;
    }
    return true;
}

long long ReadPrime(const char* prompt) {
    while (true) {
        PrintFrame(prompt);
        cout << "> ";
        char* line = nullptr;
        int length = 0;
        ReadLine(line, length);                         // O(n)

        bool correct = IsDecimalNumber(line);           // O(n)
        long long value = 0;
        if (correct) {
            int i = (line[0] == '-' || line[0] == '+') ? 1 : 0;
            correct = line[0] != '-';
            while (line[i] != '\0' && correct) {        // O(n)
                // value * 10 = value * 8 + value * 2, цифра - младшие 4 бита
                value = (value << 3) + (value << 1) + (line[i] & 15);
                correct = value <= MAX_PRIME;
                i++;
            }
        }
        delete[] line;

        if (!correct) {
            PrintError("Ошибка: Нужно целое число от 2 до 1000000000");
        } else if (!IsPrime(value)) {                   // O(sqrt(p) * log p)
            PrintError("Ошибка: Это число не простое");
        } else {
            return value;
        }
    }
}

// Деление столбиком по цифрам, хранится только остаток
bool IsDivisible(const char* number, long long prime) {
    long long remainder = 0;
    int i = (number[0] == '-' || number[0] == '+') ? 1 : 0;
    while (number[i] != '\0') {                         // O(n)
        remainder = (remainder << 3) + (remainder << 1) + (number[i] & 15);
        // Здесь remainder < 10 * prime, поэтому остаток считается за O(1)
        remainder = Remainder(remainder, prime);
        i++;
    }
    return remainder == 0;
}

void Task4(int primeCount) {
    char* number = nullptr;
    while (true) {
        PrintFrame("Введите целое число любой длины");
        cout << "> ";
        int length = 0;
        ReadLine(number, length);                       // O(n)
        if (IsDecimalNumber(number)) {                  // O(n)
            break;
        }
        PrintError("Ошибка: Нужно целое десятичное число");
        delete[] number;
    }

    long long* primes = new long long[primeCount];
    for (int i = 0; i < primeCount; i++) {              // O(k * sqrt(p) * log p), k = 3
        cout << "Простое число " << i + 1 << " из " << primeCount << "\n";
        primes[i] = ReadPrime("Введите простое число"); // O(sqrt(p) * log p)
    }

    cout << "\n╭───────────────────────────────────────────────────────────────╮\n"
            "| Проверка делимости                                            |\n"
            "├───────────────────────────────────────────────────────────────┤\n";
    cout << "| Число: " << number << "\n";              // O(n)
    for (int i = 0; i < primeCount; i++) {              // O(k * n), k = 3
        bool divisible = IsDivisible(number, primes[i]);    // O(n)
        cout << "| " << (divisible ? "Делится на " : "Не делится на ") << primes[i] << "\n";
    }
    cout << "╰───────────────────────────────────────────────────────────────╯\n\n";

    delete[] primes;
    delete[] number;
}
