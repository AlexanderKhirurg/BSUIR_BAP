#ifndef LAB7_H
#define LAB7_H

// ----- Общие функции для чисел-строк (NumberUtils.cpp) -----

int TextLength(const char* text);

// Ввод строки любой длины, память освобождает вызывающий (delete[])
void ReadLine(char*& line, int& length);

// Значение цифры number[index] или -1, если это не цифра
int DigitValue(const char* number, int index);

// Символ для цифры: 0-9, затем A-Z
char DigitSymbol(int value);

// Убирает плюс, лишние нули и минус у нуля
void NormalizeNumber(char* number);

// Ввод целого числа со знаком в системе счисления base
void ReadNumber(const char* prompt, char*& number, int base);

// Инвертирует биты [begin, length) и прибавляет единицу
void InvertAndAddOne(char* bits, int begin, int length);

// ----- Задание 1 -----
void ReadAdditionalCode(char*& code, int& length);
char* AdditionalToDirect(const char* code, int length);
void Task1(int systemBase);

// ----- Задание 2 -----
char* NaturalToAdditional(const char* number, int width);
char* AddAdditional(const char* first, const char* second, int width);
char* AdditionalToNatural(const char* code, int width);
void Task2(int systemBase);

// ----- Задание 3 -----
int CompareMagnitudes(const char* first, const char* second);
char* AddMagnitudes(const char* first, const char* second, int base, bool negative);
char* SubtractMagnitudes(const char* first, const char* second, int base, bool negative);
char* AddNumbers(const char* first, const char* second, int base);
char* SubtractNumbers(const char* first, const char* second, int base);
int ReadBase(int maxBase);
void Task3(int maxBase);

// ----- Задание 4 -----
long long Subtract(long long first, long long second);
long long Remainder(long long value, long long divisor);
bool IsPrime(long long value);
bool IsDecimalNumber(const char* number);
long long ReadPrime(const char* prompt);
bool IsDivisible(const char* number, long long prime);
void Task4(int primeCount);

// ----- Задание 5 -----
int** CreateSchedule(int barrels, int slaves);
void FreeSchedule(int** schedule, int barrels);
void SimulateDay(int** schedule, int poisoned, int day, int* deathDay, int slaves);
int FindPoisonedBarrel(int** schedule, const int* deathDay, int barrels, int slaves);
void PrintDay(int** schedule, const int* deathDay, int barrels, int slaves, int day);
void PlayGame(int** schedule, int barrels, int slaves);
void CheckAllBarrels(int** schedule, int barrels, int slaves);
void Task5(int barrels, int slaves);

#endif
