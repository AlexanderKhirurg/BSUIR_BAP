#include "../common.h"
#include <time.h>

#define MAX_SIZE 20

char **CreateField(int n, int m);
void FreeField(char **f, int n);
int ReadSize(const char *what);
void ReadRow(char *row, int m);
void out_field(const char *title, char **f, int n, int m);
char **build_result(char **f, int n, int m);
void solve(char **f, int n, int m);
void user_num(void);
void random_num(void);

int main(void) {
    srand((unsigned)time(NULL));

    printf("╭───────────────────────────────────────────────────────────────╮\n"
           "|                          <Задание 5>                          |\n"
           "|                  Выполнил: Шудрик Александр                   |\n"
           "╰───────────────────────────────────────────────────────────────╯\n"
           "\n"
           "╭───────────────────────────────────────────────────────────────╮\n"
           "|                            <ЦЕЛЬ>                             |\n"
           "|   Дополнить поле для игры в «сапёр» числами: для каждой       |\n"
           "|   пустой клетки '.' указать количество соседних бомб '*'      |\n"
           "╰───────────────────────────────────────────────────────────────╯\n"
           "\n");

    menu(random_num, user_num);
    return 0;
}

char **CreateField(int n, int m) {
    char **f = Alloc(n * sizeof(char *));
    for (int i = 0; i < n; ++i) {
        f[i] = Alloc((m + 1) * sizeof(char));
        f[i][m] = '\0';
    }
    return f;
}

void FreeField(char **f, int n) {
    for (int i = 0; i < n; ++i) {
        free(f[i]);
    }
    free(f);
}

int ReadSize(const char *what) {
    char text[128];
    snprintf(text, sizeof(text), "Введите %s (от 1 до %d)", what, MAX_SIZE);
    PrintBox(text);
    return (int)ReadNumber(1, MAX_SIZE);
}

void ReadRow(char *row, int m) {
    char buf[256];
    char text[128];
    while (1) {
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            exit(1);
        }
        size_t len = strcspn(buf, "\n");
        if (buf[len] == '\0') {
            ClearInput();
        }
        int ok = (len == (size_t)m);
        for (size_t k = 0; ok && k < len; ++k) {
            if (buf[k] != '.' && buf[k] != '*') {
                ok = 0;
            }
        }
        if (ok) {
            memcpy(row, buf, m);
            row[m] = '\0';
            return;
        }
        snprintf(text, sizeof(text), "Ошибка: нужно ровно %d символов '.' или '*'", m);
        PrintBox(text);
        printf("\n");
    }
}

void out_field(const char *title, char **f, int n, int m) {
    printf("\n");
    PrintBox(title);
    PrintLine("╭", 2 * m + 1, "╮");
    for (int i = 0; i < n; ++i) {
        printf("| ");
        for (int j = 0; j < m; ++j) {
            printf("%c ", f[i][j]);
        }
        printf("|\n");
    }
    PrintLine("╰", 2 * m + 1, "╯");
    printf("\n");
}

char **build_result(char **f, int n, int m) {
    char **r = CreateField(n, m);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (f[i][j] == '*') {
                r[i][j] = '*';
                continue;
            }
            int count = 0;
            for (int di = -1; di <= 1; ++di) {
                for (int dj = -1; dj <= 1; ++dj) {
                    int ni = i + di;
                    int nj = j + dj;
                    if (ni >= 0 && ni < n && nj >= 0 && nj < m && f[ni][nj] == '*') {
                        ++count;
                    }
                }
            }
            r[i][j] = (count > 0) ? (char)('0' + count) : '.';
        }
    }
    return r;
}

void solve(char **f, int n, int m) {
    out_field("Исходное поле", f, n, m);
    char **r = build_result(f, n, m);
    out_field("Поле с числами", r, n, m);
    FreeField(r, n);
}

void user_num(void) {
    int n = ReadSize("количество строк n");
    int m = ReadSize("количество столбцов m");
    char **f = CreateField(n, m);

    PrintBox("Введите поле построчно: '.' - пусто, '*' - бомба");
    printf("\n");
    for (int i = 0; i < n; ++i) {
        ReadRow(f[i], m);
    }
    solve(f, n, m);
    FreeField(f, n);
}

void random_num(void) {
    int n = ReadSize("количество строк n");
    int m = ReadSize("количество столбцов m");
    char **f = CreateField(n, m);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            f[i][j] = (rand() % 100 < 20) ? '*' : '.';   // примерно 20% бомб
        }
    }
    solve(f, n, m);
    FreeField(f, n);
}