// Задание 1: двоичный файл с записями Train.
// Все записи одного размера, запись i начинается с байта i * sizeof(Train).

#include "Train.h"
#include "ConsoleUtils.h"
#include "InputUtils.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

// Проверка записи из файла: файл мог быть повреждён
bool IsCorrectTrain(const Train* train) {
    if (train->number < 1 || train->number > 9999 ||
        train->hour < 0 || train->hour > 23 ||
        train->minute < 0 || train->minute > 59 ||
        train->totalSeats < 1 || train->totalSeats > 2000 ||
        train->freeSeats < 0 || train->freeSeats > train->totalSeats) {
        return false;
    }
    // В строках обязательно должен быть символ конца
    if (memchr(train->destination, '\0', sizeof(train->destination)) == nullptr) {
        return false;
    }
    if (train->extraType == EXTRA_BENEFIT) {
        return memchr(train->extra.benefitCode, '\0', sizeof(train->extra.benefitCode)) != nullptr;
    }
    return train->extraType == EXTRA_PRICE;
}

bool SaveTrains(const Train* trains, int count, const char* fileName) {
    if (count == 0) {
        // Иначе пустой список стёр бы ранее сохранённые данные
        PrintError("Список пуст, сохранять нечего");
        return false;
    }
    FILE* file = fopen(fileName, "wb");
    if (file == nullptr) {
        PrintError("Ошибка: Не удалось открыть файл для записи");
        return false;
    }
    bool written = fwrite(trains, sizeof(Train), count, file) == (size_t)count;
    // fclose дописывает остаток на диск, поэтому его тоже проверяем
    if (fclose(file) != 0 || !written) {
        PrintError("Ошибка: Не удалось записать файл");
        return false;
    }
    return true;
}

bool LoadTrains(Train*& trains, int& count, const char* fileName) {
    FILE* file = fopen(fileName, "rb");
    if (file == nullptr) {
        PrintError("Ошибка: Файл не найден, сначала сохраните список");
        return false;
    }
    // Читаем в новый массив: если файл повреждён, старый останется
    Train* loaded = nullptr;
    int loadedCount = 0;
    bool correct = true;
    Train train;
    size_t bytes = fread(&train, 1, sizeof(Train), file);
    while (bytes == sizeof(Train) && correct) {
        correct = IsCorrectTrain(&train) &&
                  FindTrain(loaded, loadedCount, train.number) == -1 &&
                  AppendTrain(loaded, loadedCount, &train);
        bytes = fread(&train, 1, sizeof(Train), file);
    }
    fclose(file);
    if (!correct || bytes != 0) {
        PrintError("Ошибка: Файл повреждён");
        free(loaded);
        return false;
    }
    free(trains);
    trains = loaded;
    count = loadedCount;
    return true;
}

void EditTrainInFile(const char* fileName) {
    // "rb+" открывает файл для чтения и записи, не стирая его
    FILE* file = fopen(fileName, "rb+");
    if (file == nullptr) {
        PrintError("Ошибка: Файл не найден, сначала сохраните список");
        return;
    }
    int number = (int)ReadWhole("Номер поезда для исправления в файле", 1, 9999);

    Train train;
    long index = 0;
    bool found = false;
    while (!found && fread(&train, sizeof(Train), 1, file) == 1) {
        if (train.number == number) {
            found = true;
        } else {
            index++;
        }
    }
    if (!found) {
        PrintError("Поезда с таким номером в файле нет");
        fclose(file);
        return;
    }
    if (!IsCorrectTrain(&train)) {
        PrintError("Ошибка: Запись в файле повреждена");
        fclose(file);
        return;
    }

    EditTrainFields(&train);

    // Возвращаемся к началу записи и перезаписываем только её
    long offset = index * (long)sizeof(Train);
    bool written = fseek(file, offset, SEEK_SET) == 0 &&
                   fwrite(&train, sizeof(Train), 1, file) == 1;

    // Читаем запись обратно, чтобы показать, что лежит в файле
    Train check;
    written = written && fseek(file, offset, SEEK_SET) == 0 &&
              fread(&check, sizeof(Train), 1, file) == 1;
    if (fclose(file) != 0 || !written) {
        PrintError("Ошибка: Не удалось исправить запись");
        return;
    }
    PrintFrame("Запись исправлена, остальной файл не перезаписан");
    PrintTrains(&check, 1);
}
