// Задание 2: меню.

#include "Student.h"
#include "ConsoleUtils.h"

#include <cstdlib>
#include <iostream>

using namespace std;

void StudentMenu(const char* fileName) {
    Student* students = nullptr;
    int count = 0;
    int choice = 0;
    while (choice != 10) {
        cout << "╭───────────────────────────────────────────────────────────────╮\n"
                "| Задание 2. Места в общежитии                                  |\n"
                "├───────────────────────────────────────────────────────────────┤\n"
                "| 1. Создать новый список (старый удаляется)                    |\n"
                "| 2. Просмотреть список                                         |\n"
                "| 3. Добавить студентов                                         |\n"
                "| 4. Удалить студента                                           |\n"
                "| 5. Изменить данные студента                                   |\n"
                "| 6. Вывести очередь на места                                   |\n"
                "| 7. Сохранить список в текстовый файл                          |\n"
                "| 8. Загрузить список из текстового файла                       |\n"
                "| 9. Исправить одну запись прямо в файле                        |\n"
                "| 10. Назад                                                     |\n"
                "╰───────────────────────────────────────────────────────────────╯\n";
        choice = ReadMenuChoice(10);
        switch (choice) {
            case 1:
                InitStudents(students, count);
                break;
            case 2:
                PrintStudents(students, count);
                break;
            case 3:
                AddStudents(students, count);
                break;
            case 4:
                DeleteStudent(students, count);
                break;
            case 5:
                EditStudent(students, count);
                break;
            case 6:
                PrintQueue(students, count);
                break;
            case 7:
                if (SaveStudents(students, count, fileName)) {
                    PrintFrame("Список сохранён");
                }
                break;
            case 8:
                if (LoadStudents(students, count, fileName)) {
                    PrintStudents(students, count);
                }
                break;
            case 9:
                EditStudentInFile(fileName);
                break;
        }
    }
    free(students);
}
