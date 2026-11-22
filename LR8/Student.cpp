// Задание 2: функции для динамического массива структур Student.

#include "Student.h"
#include "ConsoleUtils.h"
#include "InputUtils.h"
#include "CommonLib.h"

#include <cstdlib>
#include <cstring>
#include <iomanip>
#include <iostream>

using namespace std;

bool AppendStudent(Student*& students, int& count, const Student* student) {
    Student* bigger = (Student*)realloc(students, (count + 1) * sizeof(Student));
    if (bigger == nullptr) {
        PrintError("Ошибка: Не хватило памяти");
        return false;
    }
    students = bigger;
    students[count] = *student;
    count++;
    return true;
}

// В Ф.И.О. нет цифр и знаков, кроме точки, дефиса, апострофа и пробела
static bool IsCorrectName(const char* name) {
    bool hasLetter = false;
    for (int i = 0; name[i] != '\0'; i++) {
        unsigned char c = name[i];
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c >= 0x80) {
            hasLetter = true;
        } else if (c != ' ' && c != '.' && c != '-' && c != '\'') {
            return false;
        }
    }
    return hasLetter;
}

// Почта вида имя@сайт.зона, без пробелов и кириллицы
static bool IsCorrectEmail(const char* email) {
    for (int i = 0; email[i] != '\0'; i++) {
        if (email[i] == ' ' || (unsigned char)email[i] >= 0x80) {
            return false;
        }
    }
    const char* at = strchr(email, '@');
    if (at == nullptr || at == email || strchr(at + 1, '@') != nullptr) {
        return false;
    }
    const char* dot = strrchr(at, '.');
    return dot != nullptr && dot > at + 1 && dot[1] != '\0';
}

static void ReadName(Student* student) {
    memset(student->name, 0, sizeof(student->name));
    while (true) {
        ReadText("Ф.И.О. (до 40 символов)", student->name, NAME_SYMBOLS);
        if (IsCorrectName(student->name)) {
            return;
        }
        PrintError("Ошибка: В Ф.И.О. должны быть только буквы");
    }
}

static void ReadContact(Student* student) {
    cout << "╭───────────────────────────────────────────────────────────────╮\n"
            "| Способ связи                                                  |\n"
            "├───────────────────────────────────────────────────────────────┤\n"
            "| 1. Телефон                                                    |\n"
            "| 2. Электронная почта                                          |\n"
            "╰───────────────────────────────────────────────────────────────╯\n";
    student->contactType = ReadMenuChoice(2);
    memset(&student->contact, 0, sizeof(student->contact));
    if (student->contactType == CONTACT_PHONE) {
        student->contact.phone = ReadWhole("Телефон (только цифры, например 375291234567)",
                                           1000000, 999999999999999LL);
        return;
    }
    while (true) {
        ReadText("Электронная почта (до 40 символов)", student->contact.email, EMAIL_SYMBOLS);
        if (IsCorrectEmail(student->contact.email)) {
            return;
        }
        PrintError("Ошибка: Почта должна быть вида name@site.by");
    }
}

static void ReadStudent(Student* student) {
    memset(student, 0, sizeof(Student));
    ReadName(student);
    ReadText("Группа (до 10 символов)", student->group, GROUP_SYMBOLS);
    student->average = ReadReal("Средний балл (от 0 до 10)", 0, 10);
    student->income = ReadReal("Доход на члена семьи (от 0 до 1000000)", 0, MAX_INCOME);
    ReadContact(student);
}

void AddStudents(Student*& students, int& count) {
    StopIfInputEnded(cin);
    int size = ReadSize();
    ClearInput();
    for (int i = 0; i < size; i++) {
        cout << "\nСтудент " << i + 1 << " из " << size << "\n";
        Student student;
        ReadStudent(&student);
        if (!AppendStudent(students, count, &student)) {
            return;
        }
    }
    PrintStudents(students, count);
}

void InitStudents(Student*& students, int& count) {
    free(students);
    students = nullptr;
    count = 0;
    AddStudents(students, count);
}

static void PrintStudentHeader(const char* title) {
    cout << "\n";
    PrintFrame(title);
    cout << "| ";
    PrintCell("N", 5);
    PrintCell("Ф.И.О.", NAME_SYMBOLS + 1);
    PrintCell("Группа", GROUP_SYMBOLS + 1);
    PrintCell("Балл", 7);
    PrintCell("Доход", 12);
    cout << "Связь\n";
}

static void PrintStudentRow(const Student* student, int number) {
    cout << "| " << left << setw(5) << number;
    PrintCell(student->name, NAME_SYMBOLS + 1);
    PrintCell(student->group, GROUP_SYMBOLS + 1);
    cout << left << fixed << setprecision(2) << setw(7) << student->average
         << setw(12) << student->income << right;
    // Читаем то поле union, которое было записано
    if (student->contactType == CONTACT_PHONE) {
        cout << "+" << student->contact.phone << "\n";
    } else {
        cout << student->contact.email << "\n";
    }
}

void PrintStudents(const Student* students, int count) {
    if (count == 0) {
        PrintError("Список студентов пуст");
        return;
    }
    PrintStudentHeader("Список студентов");
    for (int i = 0; i < count; i++) {
        PrintStudentRow(&students[i], i + 1);
    }
    cout << "\n";
}

void DeleteStudent(Student*& students, int& count) {
    PrintStudents(students, count);
    if (count == 0) {
        return;
    }
    int index = (int)ReadWhole("Номер студента в списке для удаления", 1, count) - 1;
    for (int i = index; i + 1 < count; i++) {
        students[i] = students[i + 1];
    }
    count--;
    if (count == 0) {
        free(students);
        students = nullptr;
    } else {
        Student* smaller = (Student*)realloc(students, count * sizeof(Student));
        if (smaller != nullptr) {
            students = smaller;
        }
    }
    PrintFrame("Студент удалён");
    cout << "\n";
}

void EditStudentFields(Student* student) {
    cout << "╭───────────────────────────────────────────────────────────────╮\n"
            "| Что изменить?                                                 |\n"
            "├───────────────────────────────────────────────────────────────┤\n"
            "| 1. Ф.И.О.                                                     |\n"
            "| 2. Группу                                                     |\n"
            "| 3. Средний балл                                               |\n"
            "| 4. Доход на члена семьи                                       |\n"
            "| 5. Способ связи                                               |\n"
            "╰───────────────────────────────────────────────────────────────╯\n";
    switch (ReadMenuChoice(5)) {
        case 1:
            ReadName(student);
            break;
        case 2:
            memset(student->group, 0, sizeof(student->group));
            ReadText("Группа (до 10 символов)", student->group, GROUP_SYMBOLS);
            break;
        case 3:
            student->average = ReadReal("Средний балл (от 0 до 10)", 0, 10);
            break;
        case 4:
            student->income = ReadReal("Доход на члена семьи (от 0 до 1000000)", 0, MAX_INCOME);
            break;
        case 5:
            ReadContact(student);
            break;
    }
}

void EditStudent(Student* students, int count) {
    PrintStudents(students, count);
    if (count == 0) {
        return;
    }
    int index = (int)ReadWhole("Номер студента в списке для изменения", 1, count) - 1;
    EditStudentFields(&students[index]);
    PrintStudents(students, count);
}

bool IsEarlier(const Student* first, const Student* second, double limit) {
    bool firstPoor = first->income < limit;
    bool secondPoor = second->income < limit;
    if (firstPoor != secondPoor) {
        return firstPoor;                           // сначала малый доход
    }
    if (firstPoor) {
        return first->income < second->income;      // среди них - у кого меньше
    }
    return first->average > second->average;        // остальные - по баллу
}

void PrintQueue(const Student* students, int count) {
    if (count == 0) {
        PrintError("Список студентов пуст");
        return;
    }
    double wage = ReadReal("Минимальная зарплата (от 0.01 до 1000000)", 0.01, MAX_INCOME);
    double limit = 2 * wage;

    // Сортируем копию, чтобы исходный список не изменился
    Student* queue = (Student*)malloc(count * sizeof(Student));
    if (queue == nullptr) {
        PrintError("Ошибка: Не хватило памяти");
        return;
    }
    for (int i = 0; i < count; i++) {
        int j = i - 1;
        while (j >= 0 && IsEarlier(&students[i], &queue[j], limit)) {
            queue[j + 1] = queue[j];
            j--;
        }
        queue[j + 1] = students[i];
    }

    PrintStudentHeader("Очередь на места в общежитии");
    for (int i = 0; i < count; i++) {
        PrintStudentRow(&queue[i], i + 1);
    }
    int poor = 0;
    while (poor < count && queue[poor].income < limit) {
        poor++;
    }
    cout << "\n╭───────────────────────────────────────────────────────────────╮\n"
            "| Две минимальные зарплаты: " << fixed << setprecision(2) << limit << "\n"
            "| С доходом меньше этой суммы: " << poor << "\n"
            "| Остальные (по среднему баллу): " << count - poor << "\n"
            "╰───────────────────────────────────────────────────────────────╯\n\n";
    free(queue);
}
