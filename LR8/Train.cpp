// Задание 1: функции для динамического массива структур Train.
// Память выделяется в стиле языка С: malloc, realloc и free.

#include "Train.h"
#include "ConsoleUtils.h"
#include "InputUtils.h"
#include "CommonLib.h"

#include <cstdlib>
#include <cstring>
#include <iomanip>
#include <iostream>

using namespace std;

void CalculateOccupancy(Train* train) {
    int busy = train->totalSeats - train->freeSeats;
    train->occupancy = 100.0 * busy / train->totalSeats;
}

int FindTrain(const Train* trains, int count, int number) {
    for (int i = 0; i < count; i++) {
        if (trains[i].number == number) {
            return i;
        }
    }
    return -1;
}

bool AppendTrain(Train*& trains, int& count, const Train* train) {
    Train* bigger = (Train*)realloc(trains, (count + 1) * sizeof(Train));
    if (bigger == nullptr) {
        PrintError("Ошибка: Не хватило памяти");
        return false;
    }
    trains = bigger;
    trains[count] = *train;
    count++;
    return true;
}

static void ReadSeats(Train* train) {
    train->totalSeats = (int)ReadWhole("Всего мест (от 1 до 2000)", 1, 2000);
    while (true) {
        train->freeSeats = (int)ReadWhole("Свободных мест", 0, 2000);
        if (train->freeSeats <= train->totalSeats) {
            break;
        }
        PrintError("Ошибка: Свободных мест больше, чем всего");
    }
    CalculateOccupancy(train);
}

static void ReadTime(Train* train) {
    train->hour = (int)ReadWhole("Час отправления (от 0 до 23)", 0, 23);
    train->minute = (int)ReadWhole("Минута отправления (от 0 до 59)", 0, 59);
}

static void ReadExtra(Train* train) {
    cout << "╭───────────────────────────────────────────────────────────────╮\n"
            "| Дополнительные сведения                                       |\n"
            "├───────────────────────────────────────────────────────────────┤\n"
            "| 1. Цена билета                                                |\n"
            "| 2. Код льготы                                                 |\n"
            "╰───────────────────────────────────────────────────────────────╯\n";
    train->extraType = ReadMenuChoice(2);
    memset(&train->extra, 0, sizeof(train->extra));
    if (train->extraType == EXTRA_PRICE) {
        train->extra.price = ReadReal("Цена билета (от 0 до 100000)", 0, 100000);
    } else {
        ReadText("Код льготы (до 10 символов)", train->extra.benefitCode, BENEFIT_SYMBOLS);
    }
}

// Ввод одной структуры. Массив нужен, чтобы номера не повторялись
static void ReadTrain(Train* train, const Train* trains, int count) {
    memset(train, 0, sizeof(Train));
    while (true) {
        train->number = (int)ReadWhole("Номер поезда (от 1 до 9999)", 1, 9999);
        if (FindTrain(trains, count, train->number) == -1) {
            break;
        }
        PrintError("Ошибка: Поезд с таким номером уже есть");
    }
    ReadText("Пункт назначения (до 25 символов)", train->destination, DESTINATION_SYMBOLS);
    ReadTime(train);
    ReadSeats(train);
    ReadExtra(train);
}

void InputFixedCount(Train*& trains, int& count) {
    StopIfInputEnded(cin);
    int size = ReadSize();
    ClearInput();
    for (int i = 0; i < size; i++) {
        cout << "\nПоезд " << i + 1 << " из " << size << "\n";
        Train train;
        ReadTrain(&train, trains, count);
        if (!AppendTrain(trains, count, &train)) {
            return;
        }
    }
}

// Признак конца - заданный пункт назначения.
// Поезд с этим признаком тоже попадает в массив
void InputUntilDestination(Train*& trains, int& count) {
    char* last = (char*)malloc(DESTINATION_SYMBOLS * 4 + 1);
    if (last == nullptr) {
        PrintError("Ошибка: Не хватило памяти");
        return;
    }
    ReadText("Пункт назначения, на котором закончить ввод", last, DESTINATION_SYMBOLS);
    bool finished = false;
    while (!finished) {
        cout << "\nСледующий поезд\n";
        Train train;
        ReadTrain(&train, trains, count);
        finished = !AppendTrain(trains, count, &train) || SameText(train.destination, last);
    }
    free(last);
}

void InputWithDialog(Train*& trains, int& count) {
    bool next = true;
    while (next) {
        cout << "\nСледующий поезд\n";
        Train train;
        ReadTrain(&train, trains, count);
        next = AppendTrain(trains, count, &train) && AskYesNo("Продолжить ввод?");
    }
}

void AddTrains(Train*& trains, int& count) {
    cout << "╭───────────────────────────────────────────────────────────────╮\n"
            "| Способ ввода                                                  |\n"
            "├───────────────────────────────────────────────────────────────┤\n"
            "| 1. Заданное количество поездов                                |\n"
            "| 2. До поезда с заданным пунктом назначения                    |\n"
            "| 3. Спрашивать после каждого поезда                            |\n"
            "╰───────────────────────────────────────────────────────────────╯\n";
    switch (ReadMenuChoice(3)) {
        case 1:
            InputFixedCount(trains, count);
            break;
        case 2:
            InputUntilDestination(trains, count);
            break;
        case 3:
            InputWithDialog(trains, count);
            break;
    }
    PrintTrains(trains, count);
}

void CreateTrains(Train*& trains, int& count) {
    free(trains);
    trains = nullptr;
    count = 0;
    AddTrains(trains, count);
}

static void PrintTableHeader(const char* title) {
    cout << "\n";
    PrintFrame(title);
    cout << "| ";
    PrintCell("Номер", 6);
    PrintCell("Пункт назначения", DESTINATION_SYMBOLS + 1);
    PrintCell("Время", 7);
    PrintCell("Всего", 7);
    PrintCell("Своб.", 7);
    PrintCell("Занято", 9);
    cout << "Дополнительно\n";
}

static void PrintTrainRow(const Train* train) {
    cout << "| " << left << setw(6) << train->number;
    PrintCell(train->destination, DESTINATION_SYMBOLS + 1);
    cout << right << setfill('0') << setw(2) << train->hour << ":"
         << setw(2) << train->minute << setfill(' ') << "  ";
    cout << left << setw(7) << train->totalSeats << setw(7) << train->freeSeats;
    cout << right << fixed << setprecision(1) << setw(5) << train->occupancy << "%   ";
    // Читаем то поле union, которое было записано
    if (train->extraType == EXTRA_PRICE) {
        cout << "цена " << setprecision(2) << train->extra.price << "\n";
    } else {
        cout << "льгота " << train->extra.benefitCode << "\n";
    }
}

void PrintTrains(const Train* trains, int count) {
    if (count == 0) {
        PrintError("Список поездов пуст");
        return;
    }
    PrintTableHeader("Список поездов");
    for (int i = 0; i < count; i++) {
        PrintTrainRow(&trains[i]);
    }
    cout << "\n";
}

void SearchByDestination(const Train* trains, int count) {
    if (count == 0) {
        PrintError("Список поездов пуст");
        return;
    }
    char* destination = (char*)malloc(DESTINATION_SYMBOLS * 4 + 1);
    if (destination == nullptr) {
        PrintError("Ошибка: Не хватило памяти");
        return;
    }
    ReadText("Пункт назначения", destination, DESTINATION_SYMBOLS);
    int found = 0;
    int seats = 0;
    for (int i = 0; i < count; i++) {
        if (SameText(trains[i].destination, destination)) {
            if (found == 0) {
                PrintTableHeader("Поезда до заданного пункта");
            }
            PrintTrainRow(&trains[i]);
            found++;
            seats += trains[i].freeSeats;
        }
    }
    if (found == 0) {
        PrintError("Поездов до этого пункта нет");
    } else {
        cout << "\n╭───────────────────────────────────────────────────────────────╮\n"
                "| Найдено поездов: " << found << "\n"
                "| Всего свободных мест: " << seats << "\n"
                "╰───────────────────────────────────────────────────────────────╯\n\n";
    }
    free(destination);
}

void DeleteTrain(Train*& trains, int& count) {
    if (count == 0) {
        PrintError("Список поездов пуст");
        return;
    }
    int number = (int)ReadWhole("Номер поезда для удаления", 1, 9999);
    int index = FindTrain(trains, count, number);
    if (index == -1) {
        PrintError("Поезда с таким номером нет");
        return;
    }
    for (int i = index; i + 1 < count; i++) {
        trains[i] = trains[i + 1];
    }
    count--;
    if (count == 0) {
        free(trains);
        trains = nullptr;
    } else {
        Train* smaller = (Train*)realloc(trains, count * sizeof(Train));
        if (smaller != nullptr) {
            trains = smaller;
        }
    }
    PrintFrame("Поезд удалён");
    cout << "\n";
}

void EditTrainFields(Train* train) {
    PrintTableHeader("Изменяемый поезд");
    PrintTrainRow(train);
    cout << "\n╭───────────────────────────────────────────────────────────────╮\n"
            "| Что изменить?                                                 |\n"
            "├───────────────────────────────────────────────────────────────┤\n"
            "| 1. Пункт назначения                                           |\n"
            "| 2. Время отправления                                          |\n"
            "| 3. Количество мест                                            |\n"
            "| 4. Дополнительные сведения                                    |\n"
            "╰───────────────────────────────────────────────────────────────╯\n";
    switch (ReadMenuChoice(4)) {
        case 1:
            memset(train->destination, 0, sizeof(train->destination));
            ReadText("Пункт назначения (до 25 символов)", train->destination, DESTINATION_SYMBOLS);
            break;
        case 2:
            ReadTime(train);
            break;
        case 3:
            ReadSeats(train);
            break;
        case 4:
            ReadExtra(train);
            break;
    }
}

void EditTrain(Train* trains, int count) {
    if (count == 0) {
        PrintError("Список поездов пуст");
        return;
    }
    int number = (int)ReadWhole("Номер поезда для изменения", 1, 9999);
    int index = FindTrain(trains, count, number);
    if (index == -1) {
        PrintError("Поезда с таким номером нет");
        return;
    }
    EditTrainFields(&trains[index]);
    PrintTableHeader("Поезд после изменения");
    PrintTrainRow(&trains[index]);
    cout << "\n";
}

void SortByFreeSeats(Train* trains, int count) {
    for (int i = 1; i < count; i++) {
        Train current = trains[i];
        int j = i - 1;
        // Сдвигаем вправо все поезда, где свободных мест меньше
        while (j >= 0 && trains[j].freeSeats < current.freeSeats) {
            trains[j + 1] = trains[j];
            j--;
        }
        trains[j + 1] = current;
    }
}
