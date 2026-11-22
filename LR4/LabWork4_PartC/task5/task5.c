#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_DIM 1
#define MAX_DIM 30
#define MENU_RANDOM 1
#define MENU_MANUAL 2
#define MENU_EXIT 3
#define BOMB_CHAR '*'
#define EMPTY_CHAR '.'
#define BOMB_CHANCE_PERCENT 25

void ClearInput();
int read_int_in_range(int min_val, int max_val);
char read_cell_char();
void print_line(int length);
char** allocate_field(int rows, int cols);
void free_field(char** field, int rows);
void fill_field_random(char** field, int rows, int cols);
void fill_field_manual(char** field, int rows, int cols);
void process_minesweeper_field(char** field, int rows, int cols);
void print_field(char** field, int rows, int cols, int is_result);
void run_task(int mode);
void menu();

int main(void) {
    srand((unsigned int)time(NULL));
    printf("╭───────────────────────────────────────────────────────────────╮\n"
           "|                    <Задание 5|Вариант 13>                     |\n"
           "|                  Выполнил: Шудрик Александр                   |\n"
           "╰───────────────────────────────────────────────────────────────╯\n\n"
           "╭───────────────────────────────────────────────────────────────╮\n"
           "|                            <ЦЕЛЬ>                             |\n"
           "|   На вход подаётся поле для игры в «сапёр» размером n*m       |\n"
           "|   символов ('.' - пусто, '*' - бомба). Требуется дополнить    |\n"
           "|   это же поле числами в соответствии с правилами игры.        |\n"
           "╰───────────────────────────────────────────────────────────────╯\n\n");
    menu();
    return 0;
}

void ClearInput() {
    int ch = 0;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int read_int_in_r3ange(int min_val, int max_val) {
    int value = 0;
    char next_char = 0;
    while (1) {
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

char read_cell_char() {
    char ch = 0;
    char next_char = 0;
    while (1) {
        if (scanf("%c%c", &ch, &next_char) != 2 || next_char != '\n' || (ch != EMPTY_CHAR && ch != BOMB_CHAR)) {
            printf("╭─────────────────────────────────────────────╮\n"
                   "| Ошибка: Введите ровно один символ '.' или '*'|\n"
                   "╰─────────────────────────────────────────────╯\n\n");
            if (next_char != '\n') {
                ClearInput();
            }
        } else {
            return ch;
        }
    }
}

void print_line(int length) {
    for (int i = 0; i < length; ++i) {
        printf("─");
    }
}

char** allocate_field(int rows, int cols) {
    char** field = (char**)malloc((size_t)rows * sizeof(char*));
    if (field == NULL) {
        return NULL;
    }
    for (int i = 0; i < rows; ++i) {
        field[i] = (char*)malloc((size_t)cols * sizeof(char));
        if (field[i] == NULL) {
            for (int prev_i = 0; prev_i < i; ++prev_i) {
                free(field[prev_i]);
            }
            free(field);
            return NULL;
        }
    }
    return field;
}

void free_field(char** field, int rows) {
    if (field == NULL) {
        return;
    }
    for (int i = 0; i < rows; ++i) {
        free(field[i]);
    }
    free(field);
}

void fill_field_random(char** field, int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if ((rand() % 100) < BOMB_CHANCE_PERCENT) {
                field[i][j] = BOMB_CHAR;
            } else {
                field[i][j] = EMPTY_CHAR;
            }
        }
    }
}

void fill_field_manual(char** field, int rows, int cols) {
    printf("╭─────────────────────────────────────────────────────────╮\n"
           "| Введите символы поля ('.' или '*') по одному в строке   |\n"
           "╰─────────────────────────────────────────────────────────╯\n\n");
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            printf("Клетка [%d][%d]: ", i, j);
            field[i][j] = read_cell_char();
        }
    }
}

void process_minesweeper_field(char** field, int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (field[i][j] == BOMB_CHAR) {
                continue;
            }
            int mines_around = 0;
            for (int di = -1; di <= 1; ++di) {
                for (int dj = -1; dj <= 1; ++dj) {
                    if (di == 0 && dj == 0) {
                        continue;
                    }
                    int ni = i + di;
                    int nj = j + dj;
                    if (ni >= 0 && ni < rows && nj >= 0 && nj < cols) {
                        if (field[ni][nj] == BOMB_CHAR) {
                            ++mines_around;
                        }
                    }
                }
            }
            field[i][j] = (char)('0' + mines_around);
        }
    }
}

void print_field(char** field, int rows, int cols, int is_result) {
    int width = cols * 2 + 2;
    if (width < 24) {
        width = 24;
    }
    printf("\n╭");
    print_line(width);
    printf("╮\n");
    if (is_result) {
        printf("| Итоговое поле Сапёра ");
    } else {
        printf("| Исходное поле Сапёра ");
    }
    for (int s = 0; s < width - 22; ++s) {
        printf(" ");
    }
    printf("|\n├");
    print_line(width);
    printf("┤\n");
    for (int i = 0; i < rows; ++i) {
        printf("| ");
        for (int j = 0; j < cols; ++j) {
            printf("%c ", field[i][j]);
        }
        for (int s = 0; s < width - (cols * 2 + 1); ++s) {
            printf(" ");
        }
        printf("|\n");
    }
    printf("╰");
    print_line(width);
    printf("╯\n");
}

void run_task(int mode) {
    printf("╭────────────────────────────────────────────────╮\n"
           "| Введите количество строк N (от %d до %2d)        |\n"
           "╰────────────────────────────────────────────────╯\n\n", MIN_DIM, MAX_DIM);
    int rows = read_int_in_range(MIN_DIM, MAX_DIM);

    printf("╭────────────────────────────────────────────────╮\n"
           "| Введите количество столбцов M (от %d до %2d)     |\n"
           "╰────────────────────────────────────────────────╯\n\n", MIN_DIM, MAX_DIM);
    int cols = read_int_in_range(MIN_DIM, MAX_DIM);

    char** field = allocate_field(rows, cols);
    if (field == NULL) {
        printf("╭───────────────────────────────────╮\n"
               "| Ошибка: Не удалось выделить память|\n"
               "╰───────────────────────────────────╯\n\n");
        return;
    }

    if (mode == MENU_RANDOM) {
        fill_field_random(field, rows, cols);
    } else {
        fill_field_manual(field, rows, cols);
    }

    print_field(field, rows, cols, 0);
    process_minesweeper_field(field, rows, cols);
    print_field(field, rows, cols, 1);

    free_field(field, rows);
}

void menu() {
    while (1) {
        printf("╭───────────────────────────────────────────────────────────────╮\n"
               "|                            <МЕНЮ>                             |\n"
               "|  1. Сгенерировать случайное поле                              |\n"
               "|  2. Ввести поле вручную                                       |\n"
               "|  3. Завершить программу                                       |\n"
               "╰───────────────────────────────────────────────────────────────╯\n\n");
        int choice = read_int_in_range(MENU_RANDOM, MENU_EXIT);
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
