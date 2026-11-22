#ifndef LAB6_H
#define LAB6_H

const int MAX_SYMBOLS = 80;
// Символ UTF-8 занимает до 4 байт, последний байт - конец строки
const int MAX_BYTES = MAX_SYMBOLS * 4 + 1;

// ----- Работа с текстом (TextUtils.cpp) -----

// Размер символа в байтах, который начинается с позиции index
int SymbolBytes(const char* text, int index);

// Код символа, который начинается с позиции index
int SymbolCode(const char* text, int index);

// Код того же символа, приведённый к нижнему регистру
int LowerSymbolCode(const char* text, int index);

// Является ли символ с позиции index буквой
bool IsLetter(const char* text, int index);

// Проверка, что строка является правильным текстом UTF-8
bool IsCorrectText(const char* text);

// Ввод строки через getchar()
void ReadText(char* text, int maxSymbols);

// ----- Задания -----

// Задание 1: номер и позиция самого длинного слова
void FindLongestWord(const char* text, int& number, int& position, int& length, int& startByte);
void Task1(char* text);

// Задание 2: цепочка слов
bool NextWord(const char* text, int& begin, int& end);
int CountWords(const char* text);
void SplitWords(const char* text, char** words, int count);
void FreeWords(char** words, int count);
int FirstLetter(const char* word);
int LastLetter(const char* word);
bool HasSameFirstLetters(char** words, int count);
int BuildChain(char** words, int count, int start, int* chain);
int FindLongestChain(char** words, int count, int* bestChain);
void Task2(char* text);

// Задание 3: символы, из которых состоит строка
int FindUniqueSymbols(const char* text, int* positions);
void PrintSymbol(const char* text, int index);
void Task3(char* text);

#endif
