#ifndef TRAIN_H
#define TRAIN_H

// Задание 1, вариант 13: свободные места в поездах на текущие сутки

const int DESTINATION_SYMBOLS = 25;
const int BENEFIT_SYMBOLS = 10;

// Какое поле union сейчас используется
const int EXTRA_PRICE = 1;
const int EXTRA_BENEFIT = 2;

// Хранится что-то одно: цена билета или код льготы
typedef union {
    double price;
    char benefitCode[BENEFIT_SYMBOLS * 4 + 1];
} TrainExtra;

typedef struct {
    int number;                                     // номер поезда, не повторяется
    char destination[DESTINATION_SYMBOLS * 4 + 1];  // пункт назначения
    int hour;                                       // время отправления
    int minute;
    int totalSeats;                                 // всего мест
    int freeSeats;                                  // свободно мест
    double occupancy;                               // занято, % (вычисляется)
    int extraType;                                  // EXTRA_PRICE или EXTRA_BENEFIT
    TrainExtra extra;
} Train;

// ----- Работа с массивом (Train.cpp) -----

// Вычисляет процент занятых мест по другим полям
void CalculateOccupancy(Train* train);

// Индекс поезда с заданным номером или -1
int FindTrain(const Train* trains, int count, int number);

// Добавляет один элемент в конец динамического массива
bool AppendTrain(Train*& trains, int& count, const Train* train);

// Три способа ввода: количество, признак, диалог
void InputFixedCount(Train*& trains, int& count);
void InputUntilDestination(Train*& trains, int& count);
void InputWithDialog(Train*& trains, int& count);

void CreateTrains(Train*& trains, int& count);
void AddTrains(Train*& trains, int& count);
void PrintTrains(const Train* trains, int count);
void SearchByDestination(const Train* trains, int count);
void DeleteTrain(Train*& trains, int& count);
void EditTrainFields(Train* train);
void EditTrain(Train* trains, int count);

// Сортировка вставкой по убыванию свободных мест
void SortByFreeSeats(Train* trains, int count);

// ----- Работа с двоичным файлом (TrainFile.cpp) -----

bool IsCorrectTrain(const Train* train);
bool SaveTrains(const Train* trains, int count, const char* fileName);
bool LoadTrains(Train*& trains, int& count, const char* fileName);

// Исправляет одну запись прямо в файле, остальные не перезаписываются
void EditTrainInFile(const char* fileName);

// ----- Меню (TrainMenu.cpp) -----
void TrainMenu(const char* fileName);

#endif
