#include "Lab6.h"
#include "ConsoleUtils.h"

#include <cstdio>
#include <iostream>

using namespace std;

int SymbolBytes(const char* text, int index) {
    unsigned char lead = text[index];
    if (lead < 0x80) {
        return 1;
    }
    if (lead < 0xE0) {
        return 2;
    }
    if (lead < 0xF0) {
        return 3;
    }
    return 4;
}

int SymbolCode(const char* text, int index) {
    int bytes = SymbolBytes(text, index);
    unsigned char lead = text[index];
    if (bytes == 1) {
        return lead;
    }
    // В первом байте полезны только младшие биты
    int code = lead & (0xFF >> (bytes + 1));
    for (int i = 1; i < bytes; i++) {
        code = (code << 6) | (text[index + i] & 0x3F);
    }
    return code;
}

int LowerSymbolCode(const char* text, int index) {
    int code = SymbolCode(text, index);
    if (code >= 'A' && code <= 'Z') {
        return code + ('a' - 'A');
    }
    if (code >= 0x410 && code <= 0x42F) {   // А-Я
        return code + 0x20;
    }
    if (code >= 0x400 && code <= 0x40F) {   // Ё, І, Ў и другие
        return code + 0x50;
    }
    return code;
}

bool IsLetter(const char* text, int index) {
    int code = LowerSymbolCode(text, index);
    return (code >= 'a' && code <= 'z') || (code >= 0x430 && code <= 0x45F);
}

bool IsCorrectText(const char* text) {
    int i = 0;
    while (text[i] != '\0') {
        unsigned char lead = text[i];
        if (lead >= 0x80 && (lead < 0xC2 || lead > 0xF4)) {
            return false;
        }
        int bytes = SymbolBytes(text, i);
        for (int k = 1; k < bytes; k++) {
            if ((text[i + k] & 0xC0) != 0x80) {
                return false;
            }
        }
        i += bytes;
    }
    return true;
}

void ReadText(char* text, int maxSymbols) {
    int maxBytes = maxSymbols * 4;
    while (true) {
        PrintFrame("Введите текст (не более 80 символов)");
        cout << "> ";
        StopIfInputEnded(cin);

        int bytes = 0;
        int symbols = 0;
        bool tooLong = false;
        bool wrongSymbol = false;
        int c = getchar();
        while (c != '\n' && c != EOF) {
            if ((c & 0xC0) != 0x80) {
                symbols++;
            }
            if (symbols > maxSymbols || bytes >= maxBytes) {
                tooLong = true;             // дочитываем строку, но не сохраняем
            } else if (c == '\r') {
                symbols--;                  // конец строки в стиле Windows
            } else if (c < ' ' || c == 127) {
                wrongSymbol = true;         // табуляция, стрелки и т.п.
            } else {
                text[bytes] = (char)c;
                bytes++;
            }
            c = getchar();
        }
        text[bytes] = '\0';

        if (tooLong) {
            PrintError("Ошибка: Текст длиннее 80 символов");
        } else if (wrongSymbol || !IsCorrectText(text)) {
            PrintError("Ошибка: Текст содержит недопустимые символы");
        } else if (bytes == 0) {
            PrintError("Ошибка: Введена пустая строка");
        } else {
            return;
        }
    }
}
