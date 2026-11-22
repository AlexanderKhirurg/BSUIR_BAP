// Задание 5. Отравленная бочка.
//
// Есть 240 бочек, 5 рабов и 2 дня. Для каждого раба возможны три исхода:
// умер в первый день, умер во второй день, остался жив.
// Всего исходов 3^5 = 243, это не меньше 240, значит, рабов хватает.
//
// Номер бочки (с нуля) записывается в троичной системе из пяти цифр.
// Цифра раба говорит, что он делает с этой бочкой:
//     0 - пьёт в первый день, 1 - пьёт во второй день, 2 - не пьёт.
// По исходам для пяти рабов получается троичная запись нужной бочки.
//
// Обозначения: b - число бочек, s - число рабов.
// Сложность поиска отравленной бочки: O(b * s).

#include "Lab7.h"
#include "ConsoleUtils.h"

#include <iostream>

using namespace std;

const int DAYS = 2;
const int SURVIVED = 2;     // раб не умер ни в первый, ни во второй день

// schedule[бочка][раб] - троичная цифра
int** CreateSchedule(int barrels, int slaves) {
    int** schedule = new int*[barrels];
    for (int i = 0; i < barrels; i++) {                 // O(b * s)
        schedule[i] = new int[slaves];
        int rest = i;
        for (int j = 0; j < slaves; j++) {              // O(s)
            schedule[i][j] = rest % 3;
            rest /= 3;
        }
    }
    return schedule;
}

void FreeSchedule(int** schedule, int barrels) {
    for (int i = 0; i < barrels; i++) {                 // O(b)
        delete[] schedule[i];
    }
    delete[] schedule;
}

// Моделирует день: умирают те, кто сегодня пил из отравленной бочки.
// Только эта функция знает, где яд.
void SimulateDay(int** schedule, int poisoned, int day, int* deathDay, int slaves) {
    for (int j = 0; j < slaves; j++) {                  // O(s)
        if (deathDay[j] == SURVIVED && schedule[poisoned][j] == day) {
            deathDay[j] = day;
        }
    }
}

// Ищет бочку только по тому, кто и когда умер. Возвращает -1, если не нашёл
int FindPoisonedBarrel(int** schedule, const int* deathDay, int barrels, int slaves) {
    for (int i = 0; i < barrels; i++) {                 // O(b * s)
        bool same = true;
        for (int j = 0; j < slaves && same; j++) {      // O(s)
            same = schedule[i][j] == deathDay[j];
        }
        if (same) {
            return i;
        }
    }
    return -1;
}

void PrintDay(int** schedule, const int* deathDay, int barrels, int slaves, int day) {
    cout << "╭───────────────────────────────────────────────────────────────╮\n"
            "| День " << day + 1 << "\n"
            "├───────────────────────────────────────────────────────────────┤\n";
    for (int j = 0; j < slaves; j++) {                  // O(b * s)
        cout << "| Раб " << j + 1 << ": ";
        if (deathDay[j] < day) {
            cout << "умер раньше\n";
            continue;
        }
        int count = 0;
        for (int i = 0; i < barrels; i++) {             // O(b)
            if (schedule[i][j] == day) {
                count++;
            }
        }
        cout << "выпил из " << count << " бочек и "
             << (deathDay[j] == day ? "умер" : "остался жив") << "\n";
    }
    cout << "╰───────────────────────────────────────────────────────────────╯\n\n";
}

void PlayGame(int** schedule, int barrels, int slaves) {
    PrintFrame("Какую бочку отравить? (от 1 до 240)");
    int poisoned = ReadMenuChoice(barrels) - 1;

    int* deathDay = new int[slaves];
    for (int j = 0; j < slaves; j++) {                  // O(s)
        deathDay[j] = SURVIVED;
    }
    for (int day = 0; day < DAYS; day++) {              // O(b * s), дней всего 2
        SimulateDay(schedule, poisoned, day, deathDay, slaves);     // O(s)
        PrintDay(schedule, deathDay, barrels, slaves, day);         // O(b * s)
    }
    int found = FindPoisonedBarrel(schedule, deathDay, barrels, slaves);    // O(b * s)

    cout << "╭───────────────────────────────────────────────────────────────╮\n"
            "| Результат                                                     |\n"
            "├───────────────────────────────────────────────────────────────┤\n"
            "| Вы отравили бочку:      " << poisoned + 1 << "\n"
            "| Алгоритм нашёл бочку:   " << found + 1 << "\n"
            "| " << (found == poisoned ? "Патриций спасён, праздник состоится"
                                       : "Алгоритм ошибся") << "\n"
            "╰───────────────────────────────────────────────────────────────╯\n\n";
    delete[] deathDay;
}

// Травит каждую бочку по очереди и проверяет ответ алгоритма
void CheckAllBarrels(int** schedule, int barrels, int slaves) {
    int* deathDay = new int[slaves];
    int correct = 0;
    for (int poisoned = 0; poisoned < barrels; poisoned++) {    // O(b^2 * s)
        for (int j = 0; j < slaves; j++) {                      // O(s)
            deathDay[j] = SURVIVED;
        }
        for (int day = 0; day < DAYS; day++) {                  // O(s), дней всего 2
            SimulateDay(schedule, poisoned, day, deathDay, slaves);     // O(s)
        }
        if (FindPoisonedBarrel(schedule, deathDay, barrels, slaves) == poisoned) {  // O(b * s)
            correct++;
        }
    }
    cout << "╭───────────────────────────────────────────────────────────────╮\n"
            "| Проверено бочек: " << barrels << "\n"
            "| Найдено верно:   " << correct << "\n"
            "╰───────────────────────────────────────────────────────────────╯\n\n";
    delete[] deathDay;
}

void Task5(int barrels, int slaves) {
    int** schedule = CreateSchedule(barrels, slaves);   // O(b * s)
    int choice = 0;
    while (choice != 3) {
        cout << "╭───────────────────────────────────────────────────────────────╮\n"
                "| Праздник у Патриция: 240 бочек, 5 рабов, 48 часов             |\n"
                "├───────────────────────────────────────────────────────────────┤\n"
                "| 1. Отравить бочку и запустить поиск                           |\n"
                "| 2. Проверить алгоритм на всех бочках                          |\n"
                "| 3. Назад                                                      |\n"
                "╰───────────────────────────────────────────────────────────────╯\n";
        choice = ReadMenuChoice(3);
        if (choice == 1) {
            PlayGame(schedule, barrels, slaves);        // O(b * s)
        } else if (choice == 2) {
            CheckAllBarrels(schedule, barrels, slaves); // O(b^2 * s)
        }
    }
    FreeSchedule(schedule, barrels);                    // O(b)
}
