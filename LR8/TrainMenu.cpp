// Задание 1: меню.

#include "Train.h"
#include "ConsoleUtils.h"

#include <cstdlib>
#include <iostream>

using namespace std;

void TrainMenu(const char* fileName) {
    Train* trains = nullptr;
    int count = 0;
    int choice = 0;
    while (choice != 11) {
        cout << "╭───────────────────────────────────────────────────────────────╮\n"
                "| Задание 1. Свободные места в поездах                          |\n"
                "├───────────────────────────────────────────────────────────────┤\n"
                "| 1. Создать новый список (старый удаляется)                    |\n"
                "| 2. Просмотреть список                                         |\n"
                "| 3. Добавить поезда                                            |\n"
                "| 4. Найти поезда до пункта назначения                          |\n"
                "| 5. Удалить поезд по номеру                                    |\n"
                "| 6. Изменить поезд по номеру                                   |\n"
                "| 7. Отсортировать по убыванию свободных мест                   |\n"
                "| 8. Сохранить список в двоичный файл                           |\n"
                "| 9. Загрузить список из двоичного файла                        |\n"
                "| 10. Исправить одну запись прямо в файле                       |\n"
                "| 11. Назад                                                     |\n"
                "╰───────────────────────────────────────────────────────────────╯\n";
        choice = ReadMenuChoice(11);
        switch (choice) {
            case 1:
                CreateTrains(trains, count);
                break;
            case 2:
                PrintTrains(trains, count);
                break;
            case 3:
                AddTrains(trains, count);
                break;
            case 4:
                SearchByDestination(trains, count);
                break;
            case 5:
                DeleteTrain(trains, count);
                break;
            case 6:
                EditTrain(trains, count);
                break;
            case 7:
                SortByFreeSeats(trains, count);
                PrintTrains(trains, count);
                break;
            case 8:
                if (SaveTrains(trains, count, fileName)) {
                    PrintFrame("Список сохранён");
                }
                break;
            case 9:
                if (LoadTrains(trains, count, fileName)) {
                    PrintTrains(trains, count);
                }
                break;
            case 10:
                EditTrainInFile(fileName);
                break;
        }
    }
    free(trains);
}
