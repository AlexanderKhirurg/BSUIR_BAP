#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

static inline void ClearInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static inline void PrintLine(const char *left, int length, const char *right) {
    printf("%s", left);
    for (int i = 0; i < length; ++i) {
        printf("─");
    }
    printf("%s\n", right);
}

// Длина строки в символах (кириллица в UTF-8 занимает 2 байта)
static inline int Utf8Len(const char *text) {
    int length = 0;
    for (; *text; ++text) {
        if (((unsigned char)*text & 0xC0) != 0x80) {
            ++length;
        }
    }
    return length;
}

// Рамка, которая сама подгоняется под длину текста
static inline void PrintBox(const char *text) {
    int length = Utf8Len(text);
    PrintLine("╭", length + 2, "╮");
    printf("| %s |\n", text);
    PrintLine("╰", length + 2, "╯");
}

static inline int Digits(unsigned long long x) {
    int d = 1;
    while (x >= 10) {
        x /= 10;
        ++d;
    }
    return d;
}

static inline void *Alloc(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        PrintBox("Ошибка: не удалось выделить память");
        exit(1);
    }
    return ptr;
}

static inline long long ReadNumber(long long min, long long max) {
    char buf[64];
    char *end;
    while (1) {
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            exit(1);
        }
        if (strchr(buf, '\n') == NULL) {
            ClearInput();
            PrintBox("Ошибка: Введите корректное число");
            printf("\n");
            continue;
        }
        errno = 0;
        long long value = strtoll(buf, &end, 10);
        if (end == buf || *end != '\n' || errno == ERANGE) {
            PrintBox("Ошибка: Введите корректное число");
            printf("\n");
            continue;
        }
        if (value < min || value > max) {
            PrintBox("Ошибка: Число вне допустимого диапазона");
            printf("\n");
            continue;
        }
        return value;
    }
}

static inline int ReadChoice(void) {
    return (int)ReadNumber(1, 3);
}

static inline void menu(void (*random_num)(void), void (*user_num)(void)) {
    while (1) {
        printf("╭───────────────────────────────────────────────────────────────────────╮\n"
               "|                                <МЕНЮ>                                 |\n"
               "|          1. Выполнить программу с рандомными значениями               |\n"
               "|          2. Выполнить программу с вводными данными                    |\n"
               "|          3. Завершить программу                                       |\n"
               "╰───────────────────────────────────────────────────────────────────────╯\n"
               "\n");
        printf("╭────╮\n| ");
        int choice = ReadChoice();
        printf("╰────╯\n");

        if (choice == 1) {
            random_num();
        } else if (choice == 2) {
            user_num();
        } else {
            printf("╭───────────────────────────────────────────────────────────────────────╮\n"
                   "|        Спасибо за использование программы. До скорых встреч!          |\n"
                   "╰───────────────────────────────────────────────────────────────────────╯\n");
            return;
        }
    }
}

#endif