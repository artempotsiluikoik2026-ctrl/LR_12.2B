//Studemts.h

#pragma once

// Спеціальності. Порядок у переліку = алфавітний порядок їх назв
// (Інформатика, Комп'ютерні науки, Математика та економіка,
//  Трудове навчання, Фізика та інформатика), тому порівнювати
// спеціальності "за назвою" можна просто за значенням переліку
enum Specialty
{
    INFORMATICS,           // Інформатика
    COMPUTER_SCIENCE,      // Комп'ютерні науки
    MATH_ECONOMICS,        // Математика та економіка
    LABOR_TRAINING,        // Трудове навчання
    PHYSICS_INFORMATICS    // Фізика та інформатика
};

// Запис файлу. Рядок string у структуру для бінарного файлу класти не можна,
// тому прізвище – масив символів
struct Student
{
    char surname[64];      // прізвище
    int course;            // курс
    Specialty specialty;   // спеціальність
    int physics;           // оцінка з фізики
    int math;              // оцінка з математики
    union                  // третя оцінка: у пам'яті є лише одна з трьох
    {
        int programming;        // з програмування (Комп'ютерні науки)
        int numericalMethods;   // з чисельних методів (Інформатика)
        int pedagogy;           // з педагогіки (всі інші спеціальності)
    };
};

const char* SpecialtyName(Specialty s);                    // назва спеціальності
int InputInt(const char* prompt, int minV, int maxV);      // введення цілого з перевіркою
void CreateBIN(char* fname);                               // створення файлу студентів
void PrintBIN(char* fname);                                // вивід файлу у вигляді таблиці

// ---- завдання 12.2, варіант 11 ----
// 1) кількість оцінок "задовільно" (3) з кожного предмету
void CountSatisfactory(char* fname, int& physics, int& math,
    int& programming, int& numMethods, int& pedagogy);
void PrintCounts(int physics, int math, int programming, int numMethods, int pedagogy);
// 2) прізвища студентів, які з фізики і з математики мають оцінки 5 або 4
void PrintSurnamesFourFive(char* fname);