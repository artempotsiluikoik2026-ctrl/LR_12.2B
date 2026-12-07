//ЛР 12.2 B

#include <iostream>
#include "Students.h"

using namespace std;

int main()
{
    char fname[100];                         // ім'я файлу
    cout << "enter file name: "; cin >> fname;

    char ch;                                 // пункт меню
    do
    {
        cout << endl;
        cout << "Select:" << endl;
        cout << "[1] - create file (enter students);" << endl;
        cout << "[2] - print file as table;" << endl;
        cout << "[3] - count grades '3' for each subject;" << endl;
        cout << "[4] - print surnames with 4 or 5 in physics and math;" << endl << endl;
        cout << "[0] - exit." << endl << endl;
        cout << "Your choice: "; cin >> ch;
        cout << endl;

        switch (ch)
        {
        case '0':
            break;
        case '1':
            CreateBIN(fname);
            break;
        case '2':
            PrintBIN(fname);
            break;
        case '3':
        {
            int physics, math, programming, numMethods, pedagogy;   // результати підрахунку
            CountSatisfactory(fname, physics, math, programming, numMethods, pedagogy);
            PrintCounts(physics, math, programming, numMethods, pedagogy);
            break;
        }
        case '4':
            PrintSurnamesFourFive(fname);
            break;
        default:
            cout << "Error input! ";
        }
    } while (ch != '0');

    return 0;
}