#include "InputUtils.h"
#include "ConsoleUtils.h"
#include "CommonLib.h"

#include <cmath>
#include <cstdio>
#include <iostream>

using namespace std;

// Проверка, что байты складываются в правильные символы UTF-8
static bool IsCorrectText(const char* text) {
    int i = 0;
    while (text[i] != '\0') {
        unsigned char lead = text[i];
        int next = 0;       // сколько байт должно идти следом
        if (lead >= 0x80) {
            if (lead < 0xC2 || lead > 0xF4) {
                return false;
            }
            next = lead < 0xE0 ? 1 : (lead < 0xF0 ? 2 : 3);
        }
        for (int k = 1; k <= next; k++) {
            if ((text[i + k] & 0xC0) != 0x80) {
                return false;
            }
        }
        i += next + 1;
    }
    return true;
}

void ReadText(const char* prompt, char* text, int maxSymbols) {
    int maxBytes = maxSymbols * 4;
    while (true) {
        PrintFrame(prompt);
        cout << "> ";
        StopIfInputEnded(cin);

        int bytes = 0;
        int symbols = 0;
        bool tooLong = false;
        bool wrongSymbol = false;
        int c = cin.get();
        while (c != '\n' && c != EOF) {
            bool skipped = c == '\r' || (c == ' ' && bytes == 0);
            if (!skipped) {
                if ((c & 0xC0) != 0x80) {
                    symbols++;
                }
                if (symbols > maxSymbols || bytes >= maxBytes) {
                    tooLong = true;
                } else if (c < ' ' || c == 127 || c == '|') {
                    wrongSymbol = true;     // | разделяет поля в текстовом файле
                } else {
                    text[bytes] = (char)c;
                    bytes++;
                }
            }
            c = cin.get();
        }
        while (bytes > 0 && text[bytes - 1] == ' ') {
            bytes--;                        // пробелы в конце не нужны
        }
        text[bytes] = '\0';

        if (tooLong) {
            PrintError("Ошибка: Слишком длинная строка");
        } else if (wrongSymbol || !IsCorrectText(text)) {
            PrintError("Ошибка: Строка содержит недопустимые символы");
        } else if (bytes == 0) {
            PrintError("Ошибка: Введена пустая строка");
        } else {
            return;
        }
    }
}

long long ReadWhole(const char* prompt, long long min, long long max) {
    while (true) {
        PrintFrame(prompt);
        cout << "> ";
        StopIfInputEnded(cin);
        // ReadLongLong отбрасывает дробную часть, а 3.7 здесь - ошибка,
        // поэтому читаем дробное число и проверяем, что оно целое
        double value = ReadDouble();
        ClearInput();
        if (value != floor(value)) {
            PrintError("Ошибка: Нужно целое число");
        } else if (value < (double)min || value > (double)max) {
            PrintError("Ошибка: Число вне допустимых значений");
        } else {
            return (long long)value;
        }
    }
}

double ReadReal(const char* prompt, double min, double max) {
    while (true) {
        PrintFrame(prompt);
        cout << "> ";
        StopIfInputEnded(cin);
        double value = ReadDouble();
        ClearInput();
        if (value < min || value > max) {
            PrintError("Ошибка: Число вне допустимых значений");
        } else {
            return round(value * 100) / 100;
        }
    }
}

bool AskYesNo(const char* question) {
    PrintFrame(question);
    cout << "╭───────────────────────────────────────────────────────────────╮\n"
            "| 1. Да                                                         |\n"
            "| 2. Нет                                                        |\n"
            "╰───────────────────────────────────────────────────────────────╯\n";
    return ReadMenuChoice(2) == 1;
}

// Берёт один символ, сдвигает index и возвращает код в нижнем регистре.
// Буквы кириллицы занимают два байта, первый из них 0xD0 или 0xD1
static int NextLowerSymbol(const char* text, int& index) {
    unsigned char lead = text[index];
    index++;
    if (lead >= 'A' && lead <= 'Z') {
        return lead + ('a' - 'A');
    }
    if (lead != 0xD0 && lead != 0xD1) {
        return lead;
    }
    int code = ((lead & 0x1F) << 6) | (text[index] & 0x3F);
    index++;
    if (code >= 0x410 && code <= 0x42F) {   // А-Я
        return code + 0x20;
    }
    if (code >= 0x400 && code <= 0x40F) {   // Ё, І, Ў и другие
        return code + 0x50;
    }
    return code;
}

bool SameText(const char* first, const char* second) {
    int i = 0;
    int j = 0;
    while (first[i] != '\0' && second[j] != '\0') {
        if (NextLowerSymbol(first, i) != NextLowerSymbol(second, j)) {
            return false;
        }
    }
    return first[i] == '\0' && second[j] == '\0';
}

void PrintCell(const char* text, int width) {
    // setw считает байты, а не символы, поэтому пробелы добавляем сами
    cout << text;
    for (int i = SymbolCount(text); i < width; i++) {
        cout << " ";
    }
}
