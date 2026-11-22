// Задание 2: текстовый файл со студентами.
//
// Каждый студент - одна строка, поля разделены символом | и дополнены
// пробелами до постоянной ширины. Все строки одной длины, поэтому строка i
// начинается с байта i * RECORD_BYTES и её можно исправить на месте.

#include "Student.h"
#include "ConsoleUtils.h"
#include "InputUtils.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

// Ширина полей в байтах
const int NAME_WIDTH = NAME_SYMBOLS * 4;
const int GROUP_WIDTH = GROUP_SYMBOLS * 4;
const int AVERAGE_WIDTH = 5;        // 10.00
const int INCOME_WIDTH = 10;        // 1000000.00
const int TYPE_WIDTH = 1;
const int CONTACT_WIDTH = EMAIL_SYMBOLS * 4;

// Шесть полей, пять разделителей и перевод строки
const int RECORD_BYTES = NAME_WIDTH + GROUP_WIDTH + AVERAGE_WIDTH + INCOME_WIDTH +
                         TYPE_WIDTH + CONTACT_WIDTH + 5 + 1;

// В line должно быть не меньше RECORD_BYTES + 1 байт
void StudentToLine(const Student* student, char* line) {
    char contact[CONTACT_WIDTH + 1];
    if (student->contactType == CONTACT_PHONE) {
        snprintf(contact, sizeof(contact), "%lld", student->contact.phone);
    } else {
        snprintf(contact, sizeof(contact), "%s", student->contact.email);
    }
    snprintf(line, RECORD_BYTES + 1, "%-*s|%-*s|%*.2f|%*.2f|%d|%-*s\n",
             NAME_WIDTH, student->name, GROUP_WIDTH, student->group,
             AVERAGE_WIDTH, student->average, INCOME_WIDTH, student->income,
             student->contactType, CONTACT_WIDTH, contact);
}

// Копирует поле ширины width без пробелов в конце и сдвигает position
static void TakeField(const char* line, int& position, int width, char* field) {
    memcpy(field, line + position, width);
    int length = width;
    while (length > 0 && field[length - 1] == ' ') {
        length--;
    }
    field[length] = '\0';
    position += width + 1;
}

// Переводит поле в число. Всё поле должно быть числом из границ [min, max]
static bool TakeNumber(const char* line, int& position, int width,
                       double min, double max, double& value) {
    char field[CONTACT_WIDTH + 1];
    TakeField(line, position, width, field);
    char* end = nullptr;
    value = strtod(field, &end);
    return end != field && *end == '\0' && value >= min && value <= max;
}

bool LineToStudent(const char* line, Student* student) {
    // Проверяем длину строки и места разделителей
    if (strlen(line) != (size_t)RECORD_BYTES || line[RECORD_BYTES - 1] != '\n') {
        return false;
    }
    const int widths[] = {NAME_WIDTH, GROUP_WIDTH, AVERAGE_WIDTH, INCOME_WIDTH, TYPE_WIDTH};
    int separator = -1;
    for (int i = 0; i < 5; i++) {
        separator += widths[i] + 1;
        if (line[separator] != '|') {
            return false;
        }
    }

    memset(student, 0, sizeof(Student));
    int position = 0;
    double type = 0;
    TakeField(line, position, NAME_WIDTH, student->name);
    TakeField(line, position, GROUP_WIDTH, student->group);
    if (student->name[0] == '\0' || student->group[0] == '\0' ||
        !TakeNumber(line, position, AVERAGE_WIDTH, 0, 10, student->average) ||
        !TakeNumber(line, position, INCOME_WIDTH, 0, MAX_INCOME, student->income) ||
        !TakeNumber(line, position, TYPE_WIDTH, CONTACT_PHONE, CONTACT_EMAIL, type)) {
        return false;
    }
    student->contactType = (int)type;
    if (student->contactType == CONTACT_EMAIL) {
        TakeField(line, position, CONTACT_WIDTH, student->contact.email);
        return student->contact.email[0] != '\0';
    }
    double phone = 0;
    if (!TakeNumber(line, position, CONTACT_WIDTH, 1, 999999999999999.0, phone)) {
        return false;
    }
    student->contact.phone = (long long)phone;
    return true;
}

bool SaveStudents(const Student* students, int count, const char* fileName) {
    if (count == 0) {
        // Иначе пустой список стёр бы ранее сохранённые данные
        PrintError("Список пуст, сохранять нечего");
        return false;
    }
    // Режим "b" нужен, чтобы перевод строки всегда занимал один байт
    FILE* file = fopen(fileName, "wb");
    if (file == nullptr) {
        PrintError("Ошибка: Не удалось открыть файл для записи");
        return false;
    }
    char line[RECORD_BYTES + 1];
    bool written = true;
    for (int i = 0; i < count && written; i++) {
        StudentToLine(&students[i], line);
        written = fputs(line, file) != EOF;
    }
    if (fclose(file) != 0 || !written) {
        PrintError("Ошибка: Не удалось записать файл");
        return false;
    }
    return true;
}

bool LoadStudents(Student*& students, int& count, const char* fileName) {
    FILE* file = fopen(fileName, "rb");
    if (file == nullptr) {
        PrintError("Ошибка: Файл не найден, сначала сохраните список");
        return false;
    }
    // Читаем в новый массив: если файл повреждён, старый останется
    Student* loaded = nullptr;
    int loadedCount = 0;
    bool correct = true;
    char line[RECORD_BYTES + 1];
    while (correct && fgets(line, sizeof(line), file) != nullptr) {
        Student student;
        correct = LineToStudent(line, &student) &&
                  AppendStudent(loaded, loadedCount, &student);
    }
    fclose(file);
    if (!correct) {
        PrintError("Ошибка: Файл повреждён");
        free(loaded);
        return false;
    }
    free(students);
    students = loaded;
    count = loadedCount;
    return true;
}

void EditStudentInFile(const char* fileName) {
    // Показываем содержимое файла, чтобы было видно номера строк
    Student* students = nullptr;
    int count = 0;
    if (!LoadStudents(students, count, fileName)) {
        return;
    }
    PrintStudents(students, count);
    if (count == 0) {
        return;
    }
    int index = (int)ReadWhole("Номер записи для исправления в файле", 1, count) - 1;
    EditStudentFields(&students[index]);

    // "rb+" открывает файл для чтения и записи, не стирая его
    FILE* file = fopen(fileName, "rb+");
    if (file == nullptr) {
        PrintError("Ошибка: Не удалось открыть файл для записи");
        free(students);
        return;
    }
    // Переходим к началу строки и перезаписываем только её
    char line[RECORD_BYTES + 1];
    StudentToLine(&students[index], line);
    bool written = fseek(file, (long)index * RECORD_BYTES, SEEK_SET) == 0 &&
                   fputs(line, file) != EOF;
    if (fclose(file) != 0 || !written) {
        PrintError("Ошибка: Не удалось исправить запись");
    } else if (LoadStudents(students, count, fileName)) {
        // Читаем файл заново, чтобы показать, что в нём лежит
        PrintFrame("Запись исправлена, остальной файл не перезаписан");
        PrintStudents(students, count);
    }
    free(students);
}
