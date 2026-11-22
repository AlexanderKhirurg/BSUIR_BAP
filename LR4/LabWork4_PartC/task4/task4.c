#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_SIZE 1
#define MAX_SIZE 10
#define MENU_RANDOM 1
#define MENU_MANUAL 2
#define MENU_EXIT 3
#define RANDOM_MIN 0
#define RANDOM_MAX 99

void ClearInput();
int ReadChoice(int min_val, int max_val);
long long read_unsigned_int();
void print_line(int length);
unsigned int*** allocate_cube(int n);
void free_cube(unsigned int*** cube, int n);
void fill_cube_random(unsigned int*** cube, int n);
void fill_cube_manual(unsigned int*** cube, int n);
void print_cube(unsigned int*** cube, int n);
int find_max_diagonal(unsigned int*** cube, int n, unsigned long long* max_sum_out);
void run_task(int mode);
void menu();

int main() {
    srand((unsigned int)time(nullptr));
    printf("╭───────────────────────────────────────────────────────────────╮\n"
           "|                    <Задание 4|Вариант 13>                     |\n"
           "|                  Выполнил: Шудрик Александр                   |\n"
           "╰───────────────────────────────────────────────────────────────╯\n\n"
           "╭───────────────────────────────────────────────────────────────╮\n"
           "|                            <ЦЕЛЬ>                             |\n"
           "|   Дан трёхмерный динамический массив размером n^3 целых       |\n"
           "|   неотрицательных чисел. Определить диагональ с наибольшей    |\n"
           "|   суммой чисел без использования вложенных циклов для обхода. |\n"
           "╰───────────────────────────────────────────────────────────────╯\n\n");
    menu();
    return 0;
}

void ClearInput() {
    int ch = 0;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int ReadChoice(int min_val, int max_val) {
    int value = 0;
    char next_char = 0;
    while (true) {
        printf("╭────╮\n| ");
        if (scanf("%d%c", &value, &next_char) != 2 || next_char != '\n') {
            printf("╰────╯\n"
                   "╭───────────────────────────╮\n"
                   "| Ошибка: Некорректный ввод |\n"
                   "╰───────────────────────────╯\n\n");
            ClearInput();
        } else if (value < min_val || value > max_val) {
            printf("╰────╯\n"
                   "╭──────────────────────────────────────╮\n"
                   "| Ошибка: Значение вне допустимых границ |\n"
                   "╰──────────────────────────────────────╯\n\n");
        } else {
            printf("╰────╯\n");
            return value;
        }
    }
}

long long read_unsigned_int() {
    long long temp = 0;
    char next_char = 0;
    while (1) {
        if (scanf("%lld%c", &temp, &next_char) != 2 || next_char != '\n' || temp < 0) {
            printf("╭───────────────────────────────────────────────────╮\n"
                   "| Ошибка: Введите целое неотрицательное число       |\n"
                   "╰───────────────────────────────────────────────────╯\n\n");
            ClearInput();
        } else if(scanf("%lld%c", &temp, &next_char) > 10e15)  {
            printf("╭───────────────────────────────────────────────────╮\n"
                   "| Ошибка: Выход за границы значения ввода           |\n"
                   "╰───────────────────────────────────────────────────╯\n\n");
             } else {
            return temp;
        }
    }
}

void print_line(int length) {
    for (int i = 0; i < length; ++i) {
        printf("─");
    }
}

unsigned int*** allocate_cube(int n) {
    unsigned int*** cube = (unsigned int***)malloc(n * sizeof(unsigned int**));
    if (cube == NULL) {
        return NULL;
    }
    for (int i = 0; i < n; ++i) {
        cube[i] = (unsigned int**)malloc(n * sizeof(unsigned int*));
        if (cube[i] == NULL) {
            for (int part_i = 0; part_i < i; ++part_i) {
                for (int part_j = 0; part_j < n; ++part_j) {
                    free(cube[part_i][part_j]);
                }
                free(cube[part_i]);
            }
            free(cube);
            return NULL;
        }
        for (int j = 0; j < n; ++j) {
            cube[i][j] = (unsigned int*)malloc(n * sizeof(unsigned int));
            if (cube[i][j] == NULL) {
                for (int part_j = 0; part_j < j; ++part_j) {
                    free(cube[i][part_j]);
                }
                free(cube[i]);
                for (int part_i = 0; part_i < i; ++part_i) {
                    for (int part_j = 0; part_j < n; ++part_j) {
                        free(cube[part_i][part_j]);
                    }
                    free(cube[part_i]);
                }
                free(cube);
                return NULL;
            }
        }
    }
    return cube;
}

void free_cube(unsigned int*** cube, int n) {
    if (cube == NULL) {
        return;
    }
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            free(cube[i][j]);
        }
        free(cube[i]);
    }
    free(cube);
}

void fill_cube_random(unsigned int*** cube, int n) {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            for (int k = 0; k < n; ++k) {
                cube[i][j][k] = (unsigned int)(RANDOM_MIN + rand() % (RANDOM_MAX - RANDOM_MIN + 1));
            }
        }
    }
}

void fill_cube_manual(unsigned int*** cube, int n) {
    printf("╭───────────────────────────────────────────────────╮\n"
           "| Введите %4d элементов куба (по одному в строке)  |\n"
           "╰───────────────────────────────────────────────────╯\n\n", n * n * n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            for (int k = 0; k < n; ++k) {
                printf("Элемент [%d][%d][%d]: ", i, j, k);
                cube[i][j][k] = read_unsigned_int();
            }
        }
    }
}

void print_cube(unsigned int*** cube, int n) {
    int width = n * 6 + 2;
    if (width < 20) {
        width = 20;
    }
    for (int i = 0; i < n; ++i) {
        printf("\n╭");
        print_line(width);
        printf("╮\n| Слой Z = %-2d", i+1);
        for (int s = 0; s < width - 12; ++s) {
            printf(" ");
        }
        printf("|\n├");
        print_line(width);
        printf("┤\n");
        for (int j = 0; j < n; ++j) {
            printf("| ");
            for (int k = 0; k < n; ++k) {
                printf("%5u ", cube[i][j][k]);
            }
            for (int s = 0; s < width - (n * 6 + 1); ++s) {
                printf(" ");
            }
            printf("|\n");
        }
        printf("╰");
        print_line(width);
        printf("╯\n");
    }
}

int find_max_diagonal(unsigned int*** cube, int n, unsigned long long* max_sum_out) {
    unsigned long long sum1 = 0;
    unsigned long long sum2 = 0;
    unsigned long long sum3 = 0;
    unsigned long long sum4 = 0;

    for (int i = 0; i < n; ++i) {
        sum1 += cube[i][i][i];
        sum2 += cube[i][i][n - 1 - i];
        sum3 += cube[i][n - 1 - i][i];
        sum4 += cube[n - 1 - i][i][i];
    }

    unsigned long long max_sum = sum1;
    int best_diag = 1;

    if (sum2 > max_sum) {
        max_sum = sum2;
        best_diag = 2;
    }
    if (sum3 > max_sum) {
        max_sum = sum3;
        best_diag = 3;
    }
    if (sum4 > max_sum) {
        max_sum = sum4;
        best_diag = 4;
    }

    *max_sum_out = max_sum;
    return best_diag;
}

void run_task(int mode) {
    printf("╭──────────────────────────────────────────────╮\n"
           "| Введите порядок куба N (от %d до %2d)          |\n"
           "╰──────────────────────────────────────────────╯\n\n", MIN_SIZE, MAX_SIZE);
    int n = ReadChoice(MIN_SIZE, MAX_SIZE);

    unsigned int*** cube = allocate_cube(n);
    if (cube == NULL) {
        printf("╭───────────────────────────────────╮\n"
               "| Ошибка: Не удалось выделить память|\n"
               "╰───────────────────────────────────╯\n\n");
        return;
    }

    if (mode == MENU_RANDOM) {
        fill_cube_random(cube, n);
    } else {
        fill_cube_manual(cube, n);
    }

    print_cube(cube, n);

    unsigned long long max_sum = 0;
    int best_diag = find_max_diagonal(cube, n, &max_sum);

    printf("\n╭───────────────────────────────────────────────────────────────╮\n"
           "| Наибольшая сумма на главной диагонали №%d: %-18llu |\n"
           "╰───────────────────────────────────────────────────────────────╯\n\n",
           best_diag, max_sum);

    free_cube(cube, n);
}

void menu() {
    while (1) {
        printf("╭───────────────────────────────────────────────────────────────╮\n"
               "|                            <МЕНЮ>                             |\n"
               "|  1. Выполнить программу с рандомными значениями               |\n"
               "|  2. Выполнить программу с вводными данными                    |\n"
               "|  3. Завершить программу                                       |\n"
               "╰───────────────────────────────────────────────────────────────╯\n\n");
        int choice = ReadChoice(MENU_RANDOM, MENU_EXIT);
        if (choice == MENU_RANDOM || choice == MENU_MANUAL) {
            run_task(choice);
        } else if (choice == MENU_EXIT) {
            printf("╭───────────────────────────────────────────────────────────────────────╮\n"
                   "|        Спасибо за использование программы. До скорых встреч!          |\n"
                   "╰───────────────────────────────────────────────────────────────────────╯\n");
            break;
        }
    }
}
