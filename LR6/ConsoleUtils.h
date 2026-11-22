#ifndef CONSOLE_UTILS_H
#define CONSOLE_UTILS_H

#include <istream>

// Количество символов (не байт) в строке UTF-8
int SymbolCount(const char* text);

// Вывод одной строки текста в рамке
void PrintFrame(const char* text);

// Вывод сообщения об ошибке в рамке
void PrintError(const char* text);

// Завершает программу, если ввод закончился (Ctrl+D)
void StopIfInputEnded(std::istream& input);

// Чтение пункта меню от 1 до lastChoice
int ReadMenuChoice(int lastChoice);

#endif
