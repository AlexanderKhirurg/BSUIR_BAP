#include "../common.h"
#include <time.h>

typedef unsigned long long ull;

#define SHOW_LIMIT 15        // до этого n выводим квадрат целиком
#define FRAGMENT 10          // иначе показываем фрагмент 10x10
#define CHECK_LIMIT 1000     // до этого n проверяем суммы
#define SUM_LIMIT 2000000    // до этого n константа помещается в ull

ull odd_value(ull n, ull i, ull j);
ull magic_value(ull n, ull i, ull j);
int is_magic(ull n);
void out_square(ull n);
void build_square(ull n);
void user_num(void);
void random_num(void);

int main(void) {
    srand((unsigned)time(NULL));

    printf("╭───────────────────────────────────────────────────────────────╮\n"
           "|                          <Задание 6>                          |\n"
           "|                  Выполнил: Шудрик Александр                   |\n"
           "╰───────────────────────────────────────────────────────────────╯\n"
           "\n"
           "╭───────────────────────────────────────────────────────────────╮\n"
           "|                            <ЦЕЛЬ>                             |\n"
           "|   Построить магический квадрат порядка n, заданного           |\n"
           "|   пользователем (n не больше 2^32 - 1)                        |\n"
           "╰───────────────────────────────────────────────────────────────╯\n"
           "\n");

    menu(random_num, user_num);
    return 0;
}

// Нечётный порядок (метод террас), индексы с нуля
ull odd_value(ull n, ull i, ull j) {
    return n * ((i + j + 1 + n / 2) % n) + ((i + 2 * j + 1) % n) + 1;
}

// Значение клетки (i, j) без хранения всего квадрата в памяти
ull magic_value(ull n, ull i, ull j) {
    if (n % 2 == 1) {
        return odd_value(n, i, j);
    }

    if (n % 4 == 0) {
        ull value = i * n + j + 1;
        if (i % 4 == j % 4 || i % 4 + j % 4 == 3) {
            value = n * n + 1 - value;
        }
        return value;
    }

    // n = 4k + 2 (метод Штрахея)
    ull m = n / 2;
    ull k = (m - 1) / 2;
    ull ri = i % m;
    ull rj = j % m;
    // 0 - верх-лево, 1 - низ-право, 2 - верх-право, 3 - низ-лево
    int quarter = (i >= m) ? ((j >= m) ? 1 : 3) : ((j >= m) ? 2 : 0);

    if (j < m) {
        int swap = (ri == k) ? (rj >= 1 && rj <= k) : (rj < k);
        if (swap) {
            quarter = (quarter == 0) ? 3 : 0;
        }
    } else if (rj + k > m) {
        quarter = (quarter == 2) ? 1 : 2;
    }

    return odd_value(m, ri, rj) + (ull)quarter * m * m;
}

int is_magic(ull n) {
    ull target = n * (n * n + 1) / 2;
    ull d1 = 0;
    ull d2 = 0;
    for (ull i = 0; i < n; ++i) {
        ull row = 0;
        ull col = 0;
        for (ull j = 0; j < n; ++j) {
            row += magic_value(n, i, j);
            col += magic_value(n, j, i);
        }
        if (row != target || col != target) {
            return 0;
        }
        d1 += magic_value(n, i, i);
        d2 += magic_value(n, i, n - 1 - i);
    }
    return d1 == target && d2 == target;
}

void out_square(ull n) {
    ull size = (n <= SHOW_LIMIT) ? n : FRAGMENT;
    int w = Digits(n * n) + 1;
    char text[128];

    printf("\n");
    if (n > SHOW_LIMIT) {
        snprintf(text, sizeof(text), "Показан фрагмент %d×%d (левый верхний угол)", FRAGMENT, FRAGMENT);
        PrintBox(text);
    }
    PrintLine("╭", (int)(size * w + 1), "╮");
    for (ull i = 0; i < size; ++i) {
        printf("|");
        for (ull j = 0; j < size; ++j) {
            printf("%*llu", w, magic_value(n, i, j));
        }
        printf(" |\n");
    }
    PrintLine("╰", (int)(size * w + 1), "╯");
    printf("\n");
}

void build_square(ull n) {
    char text[160];

    snprintf(text, sizeof(text), "Порядок магического квадрата: %llu", n);
    PrintBox(text);

    if (n == 2) {
        PrintBox("Магического квадрата порядка 2 не существует");
        printf("\n");
        return;
    }

    out_square(n);

    if (n <= SUM_LIMIT) {
        snprintf(text, sizeof(text), "Магическая константа: %llu", n * (n * n + 1) / 2);
        PrintBox(text);
    } else {
        PrintBox("Магическая константа слишком велика для вывода");
    }

    if (n <= CHECK_LIMIT) {
        PrintBox(is_magic(n) ? "Проверка: суммы всех строк, столбцов и диагоналей равны"
                             : "Ошибка проверки!");
    } else {
        PrintBox("Проверка пропущена: n слишком велико");
    }
    printf("\n");
}

void user_num(void) {
    PrintBox("Введите порядок магического квадрата n (от 1 до 4294967295)");
    ull n = (ull)ReadNumber(1, 4294967295LL);
    build_square(n);
}

void random_num(void) {
    ull n = 3 + rand() % 13;   // от 3 до 15
    build_square(n);
}