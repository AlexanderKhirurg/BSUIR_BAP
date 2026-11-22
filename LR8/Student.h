#ifndef STUDENT_H
#define STUDENT_H

// Задание 2, вариант 13: очередь на места в общежитии

const int NAME_SYMBOLS = 40;
const int GROUP_SYMBOLS = 10;
const int EMAIL_SYMBOLS = 40;

const double MAX_INCOME = 1000000;

// Какое поле union сейчас используется
const int CONTACT_PHONE = 1;
const int CONTACT_EMAIL = 2;

// Хранится один способ связи: телефон или почта
typedef union {
    long long phone;
    char email[EMAIL_SYMBOLS * 4 + 1];
} Contact;

typedef struct {
    char name[NAME_SYMBOLS * 4 + 1];        // Ф.И.О.
    char group[GROUP_SYMBOLS * 4 + 1];      // группа
    double average;                         // средний балл
    double income;                          // доход на члена семьи
    int contactType;                        // CONTACT_PHONE или CONTACT_EMAIL
    Contact contact;
} Student;

// ----- Работа с массивом (Student.cpp) -----

bool AppendStudent(Student*& students, int& count, const Student* student);
void InitStudents(Student*& students, int& count);
void AddStudents(Student*& students, int& count);
void PrintStudents(const Student* students, int count);
void DeleteStudent(Student*& students, int& count);
void EditStudentFields(Student* student);
void EditStudent(Student* students, int count);

// Должен ли первый студент стоять в очереди раньше второго.
// limit - две минимальные зарплаты
bool IsEarlier(const Student* first, const Student* second, double limit);
void PrintQueue(const Student* students, int count);

// ----- Работа с текстовым файлом (StudentFile.cpp) -----

void StudentToLine(const Student* student, char* line);
bool LineToStudent(const char* line, Student* student);
bool SaveStudents(const Student* students, int count, const char* fileName);
bool LoadStudents(Student*& students, int& count, const char* fileName);

// Исправляет одну строку прямо в файле, остальные не перезаписываются
void EditStudentInFile(const char* fileName);

// ----- Меню (StudentMenu.cpp) -----
void StudentMenu(const char* fileName);

#endif
