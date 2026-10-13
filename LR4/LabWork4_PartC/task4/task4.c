#include "../common.h"
#include <limits.h>
#include <time.h>

#define MAX_SIZE 10

int ***CreateArray(int n);
void FreeArray(int ***a, int n);
int ReadSize(void);
void out_array(int ***a, int n);
int Element(int ***a, int n, int d, int i);
void find_diagonal(int ***a, int n);
void user_num(void);
void random_num(void);

int main(void) {
    srand((unsigned)time(NULL));

    printf("╭───────────────────────────────────────────────────────────────╮\n"
           "|                          <Задание 4>                          |\n"
           "|                  Выполнил: Шудрик Александр                   |\n"
           "╰───────────────────────────────────────────────────────────────╯\n"
           "\n"
           "╭───────────────────────────────────────────────────────────────╮\n"
           "|                            <ЦЕЛЬ>                             |\n"
           "|   Определить диагональ с наибольшей суммой чисел в            |\n"
           "|   трёхмерном динамическом массиве n^3 без вложенных циклов    |\n"
           "╰───────────────────────────────────────────────────────────────╯\n"
           "\n");

    menu(random_num, user_num);
    return 0;
}

int ***CreateArray(int n) {
    int ***a = Alloc(n * sizeof(int **));
    for (int i = 0; i < n; ++i) {
        a[i] = Alloc(n * sizeof(int *));
        for (int j = 0; j < n; ++j) {
            a[i][j] = Alloc(n * sizeof(int));
        }
    }
    return a;
}

void FreeArray(int ***a, int n) {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            free(a[i][j]);
        }
        free(a[i]);
    }
    free(a);
}

int ReadSize(void) {
    char text[128];
    snprintf(text, sizeof(text), "Введите размер массива n (от 1 до %d)", MAX_SIZE);
    PrintBox(text);
    return (int)ReadNumber(1, MAX_SIZE);
}

void out_array(int ***a, int n) {
    int max = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            for (int k = 0; k < n; ++k) {
                if (a[i][j][k] > max) {
                    max = a[i][j][k];
                }
            }
        }
    }
    int w = Digits(max) + 1;

    printf("\n");
    for (int i = 0; i < n; ++i) {
        printf("Слой %d:\n", i + 1);
        PrintLine("╭", n * w + 1, "╮");
        for (int j = 0; j < n; ++j) {
            printf("|");
            for (int k = 0; k < n; ++k) {
                printf("%*d", w, a[i][j][k]);
            }
            printf(" |\n");
        }
        PrintLine("╰", n * w + 1, "╯");
    }
    printf("\n");
}

// Элемент d-й диагонали куба с номером i (один цикл, без вложенных)
int Element(int ***a, int n, int d, int i) {
    switch (d) {
        case 0:  return a[i][i][i];
        case 1:  return a[i][i][n - 1 - i];
        case 2:  return a[i][n - 1 - i][i];
        default: return a[n - 1 - i][i][i];
    }
}

void find_diagonal(int ***a, int n) {
    const char *names[4] = {
        "A[i][i][i]",
        "A[i][i][n-1-i]",
        "A[i][n-1-i][i]",
        "A[n-1-i][i][i]"
    };
    long long sums[4] = {0, 0, 0, 0};
    char text[512];

    // Все четыре диагонали считаются за один проход
    for (int i = 0; i < n; ++i) {
        sums[0] += a[i][i][i];
        sums[1] += a[i][i][n - 1 - i];
        sums[2] += a[i][n - 1 - i][i];
        sums[3] += a[n - 1 - i][i][i];
    }

    for (int d = 0; d < 4; ++d) {
        snprintf(text, sizeof(text), "Диагональ %d, %s: сумма = %lld", d + 1, names[d], sums[d]);
        PrintBox(text);
    }

    int best = 0;
    for (int d = 1; d < 4; ++d) {
        if (sums[d] > sums[best]) {
            best = d;
        }
    }

    int pos = snprintf(text, sizeof(text), "Наибольшая сумма %lld у диагонали %d: [", sums[best], best + 1);
    for (int i = 0; i < n; ++i) {
        pos += snprintf(text + pos, sizeof(text) - pos, " %d", Element(a, n, best, i));
    }
    snprintf(text + pos, sizeof(text) - pos, " ]");
    printf("\n");
    PrintBox(text);
    printf("\n");
}

void user_num(void) {
    int n = ReadSize();
    int ***a = CreateArray(n);
    char text[128];

    snprintf(text, sizeof(text), "Введите %d элементов массива (целые, не меньше 0)", n * n * n);
    PrintBox(text);
    printf("\n");
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            for (int k = 0; k < n; ++k) {
                a[i][j][k] = (int)ReadNumber(0, INT_MAX);
            }
        }
    }
    out_array(a, n);
    find_diagonal(a, n);
    FreeArray(a, n);
}

void random_num(void) {
    int n = ReadSize();
    int ***a = CreateArray(n);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            for (int k = 0; k < n; ++k) {
                a[i][j][k] = rand() % 100;
            }
        }
    }
    out_array(a, n);
    find_diagonal(a, n);
    FreeArray(a, n);
}