#ifndef INPUT_UTILS_H
#define INPUT_UTILS_H

// Ввод непустой строки. В text должно быть не меньше maxSymbols * 4 + 1 байт
void ReadText(const char* prompt, char* text, int maxSymbols);

// Ввод целого числа в границах [min, max]
long long ReadWhole(const char* prompt, long long min, long long max);

// Ввод дробного числа в границах [min, max] с двумя знаками после точки
double ReadReal(const char* prompt, double min, double max);

// Вопрос "да или нет"
bool AskYesNo(const char* question);

// Сравнение строк без учёта регистра (латиница и кириллица)
bool SameText(const char* first, const char* second);

// Вывод текста в столбце шириной width символов
void PrintCell(const char* text, int width);

#endif
