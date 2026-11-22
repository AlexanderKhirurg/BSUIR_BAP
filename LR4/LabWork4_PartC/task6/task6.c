#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#define MIN_ORDER 1
#define MAX_PRINTABLE_ORDER 20
#define RANDOM_MAX_ORDER 12
#define MENU_RANDOM 1
#define MENU_MANUAL 2
#define MENU_EXIT 3
#define IMPOSSIBLE_ORDER 2

void ClearInput();
uint32_t read_uint(uint32_t min_val, uint32_t max_val, int forbid_two);
void print_line(int length);
uint32_t** allocate_square(uint32_t n);
void free_square(uint32_t** square, uint32_t n);
void build_odd_subsquare(uint32_t** square, uint32_t m, uint32_t row_offset, uint32_t col_offset, uint32_t start_num);
void build_doubly_even_square(uint32_t** square, uint32_t n);
void build_singly_even_square(uint32_t** square, uint32_t n);
void print_square(uint32_t** square, uint32_t n);

int main(void) {
    srand((unsigned int)time(NULL));
    printf("╭───────────────────────────────────────────────────────────────╮\n"
           "|                    <Задание 6|Вариант 13>                     |\n"
           "|                  Выполнил: Шудрик Александр                   |\n"
           "╰───────────────────────────────────────────────────────────────╯\n\n"
           "╭───────────────────────────────────────────────────────────────╮\n"
           "|                            <ЦЕЛЬ>                             |\n"
           "|   Построить магический квадрат заданного пользователем        |\n"
           "|   порядка N. Максимальный размер не превышает 2^32 - 1.       |\n"
           "╰───────────────────────────────────────────────────────────────╯\n\n");

    while (1) {
        printf("╭───────────────────────────────────────────────────────────────╮\n"
               "|                            <МЕНЮ>                             |\n"
               "|  1. Построить квадрат случайного порядка                      |\n"
               "|  2. Задать порядок квадрата вручную                           |\n"
               "|  3. Завершить программу                                       |\n"
               "╰───────────────────────────────────────────────────────────────╯\n\n");

        uint32_t choice = read_uint(MENU_RANDOM, MENU_EXIT, 0);

        if (choice == MENU_EXIT) {
            printf("╭───────────────────────────────────────────────────────────────────────╮\n"
                   "|        Спасибо за использование программы. До скорых встреч!          |\n"
                   "╰───────────────────────────────────────────────────────────────────────╯\n");
            break;
        }

        uint32_t n = 0;
        if (choice == MENU_RANDOM) {
            do {
                n = (uint32_t)(MIN_ORDER + rand() % RANDOM_MAX_ORDER);
            } while (n == IMPOSSIBLE_ORDER);
            printf("╭──────────────────────────────────────────────╮\n"
                   "| Случайно выбран порядок квадрата N = %-7u |\n"
                   "╰──────────────────────────────────────────────╯\n", n);
        } else {
            printf("╭──────────────────────────────────────────────╮\n"
                   "| Введите порядок магического квадрата N       |\n"
                   "╰──────────────────────────────────────────────╯\n\n");
            n = read_uint(MIN_ORDER, UINT32_MAX, 1);
        }

        uint32_t** square = allocate_square(n);
        if (!square) {
            printf("╭─────────────────────────────────────────────────────────╮\n"
                   "| Ошибка: Недостаточно оперативной памяти для порядка N   |\n"
                   "╰─────────────────────────────────────────────────────────╯\n\n");
            continue;
        }

        if (n % 2 == 1) build_odd_subsquare(square, n, 0, 0, 1);
        else if (n % 4 == 0) build_doubly_even_square(square, n);
        else build_singly_even_square(square, n);

        print_square(square, n);
        free_square(square, n);
    }

    return 0;
}

void ClearInput() {
    int ch = 0;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

uint32_t read_uint(uint32_t min_val, uint32_t max_val, int forbid_two) {
    unsigned long long value = 0;
    char next_char = 0;
    while (1) {
        printf("╭────╮\n| ");
        if (scanf("%llu%c", &value, &next_char) != 2 || next_char != '\n') {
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
        } else if (forbid_two && value == IMPOSSIBLE_ORDER) {
            printf("╰────╯\n"
                   "╭─────────────────────────────────────────────────╮\n"
                   "| Ошибка: Магический квадрат порядка 2 не         |\n"
                   "|         существует. Введите другой порядок.     |\n"
                   "╰─────────────────────────────────────────────────╯\n\n");
        } else {
            printf("╰────╯\n");
            return (uint32_t)value;
        }
    }
}

void print_line(int length) {
    for (int i = 0; i < length; ++i) {
        printf("─");
    }
}

uint32_t** allocate_square(uint32_t n) {
    if ((uint64_t)n > SIZE_MAX / sizeof(uint32_t*)) return NULL;
    uint32_t** square = (uint32_t**)malloc((size_t)n * sizeof(uint32_t*));
    if (!square) return NULL;

    for (uint32_t i = 0; i < n; ++i) {
        square[i] = (uint32_t*)calloc((size_t)n, sizeof(uint32_t));
        if (!square[i]) {
            while (i > 0) free(square[--i]);
            free(square);
            return NULL;
        }
    }
    return square;
}

void free_square(uint32_t** square, uint32_t n) {
    if (!square) return;
    for (uint32_t i = 0; i < n; ++i) free(square[i]);
    free(square);
}

void build_odd_subsquare(uint32_t** square, uint32_t m, uint32_t row_offset, uint32_t col_offset, uint32_t start_num) {
    uint32_t r = 0, c = m / 2;
    for (uint32_t k = 0; k < m * m; ++k) {
        square[row_offset + r][col_offset + c] = start_num + k;
        uint32_t next_r = (r == 0) ? (m - 1) : (r - 1);
        uint32_t next_c = (c + 1) % m;
        if (square[row_offset + next_r][col_offset + next_c] != 0) {
            r = (r + 1) % m;
        } else {
            r = next_r;
            c = next_c;
        }
    }
}

void build_doubly_even_square(uint32_t** square, uint32_t n) {
    uint32_t total = n * n;
    for (uint32_t i = 0; i < n; ++i) {
        for (uint32_t j = 0; j < n; ++j) {
            uint32_t val = i * n + j + 1;
            square[i][j] = ((i % 4 == j % 4) || ((i % 4 + j % 4) == 3)) ? (total + 1 - val) : val;
        }
    }
}

void build_singly_even_square(uint32_t** square, uint32_t n) {
    uint32_t m = n / 2, sub_area = m * m;
    build_odd_subsquare(square, m, 0, 0, 1);
    build_odd_subsquare(square, m, m, m, 1 + sub_area);
    build_odd_subsquare(square, m, 0, m, 1 + 2 * sub_area);
    build_odd_subsquare(square, m, m, 0, 1 + 3 * sub_area);

    uint32_t k = (n - 2) / 4;
    for (uint32_t i = 0; i < m; ++i) {
        for (uint32_t j = 0; j < k; ++j) {
            uint32_t col = (i == m / 2) ? (j + 1) : j;
            uint32_t temp = square[i][col];
            square[i][col] = square[i + m][col];
            square[i + m][col] = temp;
        }
        for (uint32_t j = 0; j < k - 1; ++j) {
            uint32_t col = n - 1 - j;
            uint32_t temp = square[i][col];
            square[i][col] = square[i + m][col];
            square[i + m][col] = temp;
        }
    }
}

void print_square(uint32_t** square, uint32_t n) {
    unsigned long long magic_constant = ((unsigned long long)n * ((unsigned long long)n * n + 1)) / 2;
    printf("\n╭───────────────────────────────────────────────────────────────╮\n"
           "| Магическая константа квадрата: %-30llu |\n"
           "╰───────────────────────────────────────────────────────────────╯\n",
           magic_constant);

    if (n > MAX_PRINTABLE_ORDER) {
        printf("╭───────────────────────────────────────────────────────────────╮\n"
               "| Квадрат успешно построен в памяти (N = %u), но слишком        |\n"
               "| велик для отображения в консоли.                              |\n"
               "╰───────────────────────────────────────────────────────────────╯\n\n", n);
        return;
    }

    int width = (int)n * 6 + 2;
    if (width < 26) width = 26;

    printf("╭");
    print_line(width);
    printf("╮\n| Магический квадрат      ");
    for (int s = 0; s < width - 25; ++s) printf(" ");
    printf("|\n├");
    print_line(width);
    printf("┤\n");

    for (uint32_t i = 0; i < n; ++i) {
        printf("| ");
        for (uint32_t j = 0; j < n; ++j) {
            printf("%5u ", square[i][j]);
        }
        for (int s = 0; s < width - ((int)n * 6 + 1); ++s) printf(" ");
        printf("|\n");
    }

    printf("╰");
    print_line(width);
    printf("╯\n\n");
}
