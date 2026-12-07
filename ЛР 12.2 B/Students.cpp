//Studemts.cpp

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include "Students.h"

using namespace std;

const char* SpecialtyName(Specialty s)       // повертає назву спеціальності
{
    switch (s)
    {
    case INFORMATICS:         return "Informatics";
    case COMPUTER_SCIENCE:    return "Computer Science";
    case MATH_ECONOMICS:      return "Math & Economics";
    case LABOR_TRAINING:      return "Labor Training";
    case PHYSICS_INFORMATICS: return "Physics & Informatics";
    }
    return "";
}

int InputInt(const char* prompt, int minV, int maxV)   // вводить ціле число від minV до maxV
{
    int x;
    while (true)                             // повторюємо, поки не введуть правильно
    {
        cout << prompt;
        if (cin >> x && x >= minV && x <= maxV)    // ввели число і воно в межах
            return x;
        cin.clear();                         // скинули стан помилки потоку
        cin.ignore(32767, '\n');             // викинули неправильно введені символи
        cout << "Error input! Enter a number from " << minV << " to " << maxV << "." << endl;
    }
}

void CreateBIN(char* fname)                  // створення файлу студентів з клавіатури
{
    ofstream f(fname, ios::binary);          // відкрили файл для запису
    if (!f)
    {
        cerr << "Error opening file '" << fname << "'" << endl;
        return;
    }

    char ch;                                 // відповідь – чи продовжувати введення
    do
    {
        Student s = {};                      // порожній запис (усі поля обнулені)

        cout << endl;
        cout << "surname: "; cin >> setw(sizeof(s.surname)) >> s.surname;   // setw – щоб не вийти за масив
        s.course = InputInt("course (1-6): ", 1, 6);

        cout << "specialty:" << endl;
        for (int i = INFORMATICS; i <= PHYSICS_INFORMATICS; i++)   // виводимо варіанти вибору
            cout << "  " << i + 1 << " - " << SpecialtyName((Specialty)i) << endl;
        s.specialty = (Specialty)(InputInt("choose specialty (1-5): ", 1, 5) - 1);

        s.physics = InputInt("physics (1-5): ", 1, 5);
        s.math = InputInt("math (1-5): ", 1, 5);

        switch (s.specialty)                 // третя оцінка залежить від спеціальності
        {
        case COMPUTER_SCIENCE:
            s.programming = InputInt("programming (1-5): ", 1, 5);
            break;
        case INFORMATICS:
            s.numericalMethods = InputInt("numerical methods (1-5): ", 1, 5);
            break;
        default:
            s.pedagogy = InputInt("pedagogy (1-5): ", 1, 5);
        }

        if (!f.write((char*)&s, sizeof(Student)))    // записали студента у файл
            cerr << "Error writing file." << endl;

        cout << "continue? (y/n): "; cin >> ch;
    } while (ch == 'y' || ch == 'Y');
}

void PrintLine()                             // виводить рядок з '=' (межа таблиці)
{
    cout << setfill('=') << setw(114) << "" << setfill(' ') << endl;
}

void PrintTableHeader()                      // заголовок і шапка таблиці
{
    PrintLine();
    cout << "                                              STUDENTS TABLE" << endl;
    PrintLine();
    cout << "| " << setw(3) << right << "No"
        << " | " << setw(15) << left << "Surname"
        << " | " << setw(6) << right << "Course"
        << " | " << setw(21) << left << "Specialty"
        << " | " << setw(7) << right << "Physics"
        << " | " << setw(4) << right << "Math"
        << " | " << setw(11) << right << "Programming"
        << " | " << setw(11) << right << "Num.methods"
        << " | " << setw(8) << right << "Pedagogy"
        << " |" << endl;
    PrintLine();
}

void PrintStudentRow(const Student& s, int number)   // один рядок таблиці
{
    cout << "| " << setw(3) << right << number
        << " | " << setw(15) << left << s.surname
        << " | " << setw(6) << right << s.course
        << " | " << setw(21) << left << SpecialtyName(s.specialty)
        << " | " << setw(7) << right << s.physics
        << " | " << setw(4) << right << s.math;

    // у рядку заповнена лише одна з трьох клітинок третьої оцінки
    cout << " | " << setw(11) << right;
    if (s.specialty == COMPUTER_SCIENCE) cout << s.programming; else cout << "";
    cout << " | " << setw(11) << right;
    if (s.specialty == INFORMATICS) cout << s.numericalMethods; else cout << "";
    cout << " | " << setw(8) << right;
    if (s.specialty != COMPUTER_SCIENCE && s.specialty != INFORMATICS) cout << s.pedagogy; else cout << "";
    cout << " |" << endl;
}

void PrintBIN(char* fname)                   // виведення файлу у вигляді таблиці
{
    ifstream f(fname, ios::binary);          // відкрили файл для зчитування
    if (!f)
    {
        cerr << "Error opening file '" << fname << "'" << endl;
        return;
    }

    PrintTableHeader();
    Student s;
    int i = 0;                               // порядковий номер студента
    while (f.read((char*)&s, sizeof(Student)))   // поки можна прочитати студента
        PrintStudentRow(s, ++i);
    PrintLine();
}

void CountSatisfactory(char* fname, int& physics, int& math,
    int& programming, int& numMethods, int& pedagogy)
{                                            // рахує оцінки "3" з кожного предмету
    physics = math = programming = numMethods = pedagogy = 0;   // лічильники

    ifstream f(fname, ios::binary);
    if (!f)
    {
        cerr << "Error opening file '" << fname << "'" << endl;
        return;
    }

    Student s;
    while (f.read((char*)&s, sizeof(Student)))   // перебираємо студентів по одному
    {
        if (s.physics == 3) physics++;
        if (s.math == 3) math++;
        switch (s.specialty)                 // третя оцінка – залежно від спеціальності
        {
        case COMPUTER_SCIENCE:
            if (s.programming == 3) programming++;
            break;
        case INFORMATICS:
            if (s.numericalMethods == 3) numMethods++;
            break;
        default:
            if (s.pedagogy == 3) pedagogy++;
        }
    }
}

void PrintCounts(int physics, int math, int programming, int numMethods, int pedagogy)
{
    cout << "Number of grades '3' (satisfactory):" << endl;
    cout << "  physics:           " << physics << endl;
    cout << "  math:              " << math << endl;
    cout << "  programming:       " << programming << endl;
    cout << "  numerical methods: " << numMethods << endl;
    cout << "  pedagogy:          " << pedagogy << endl;
}

bool IsFourOrFive(int grade)                 // чи оцінка рівна 4 або 5
{
    return grade == 4 || grade == 5;
}

void PrintSurnamesFourFive(char* fname)      // виводить прізвища студентів з 4/5 і з фізики, і з математики
{
    ifstream f(fname, ios::binary);
    if (!f)
    {
        cerr << "Error opening file '" << fname << "'" << endl;
        return;
    }

    cout << "Students with 4 or 5 in physics and math:" << endl;
    Student s;
    int k = 0;                               // скільки таких студентів знайшли
    while (f.read((char*)&s, sizeof(Student)))
        if (IsFourOrFive(s.physics) && IsFourOrFive(s.math))
        {
            cout << "  " << s.surname << endl;
            k++;
        }
    if (k == 0)
        cout << "  there are no such students" << endl;
}