#include "input.h"
#include <iostream>
#include <limits>

using namespace std;

double readNumber(const string& prompt)
{
    double x;
    while (true)
    {
        cout << prompt;
        if (cin >> x)
            return x;
        cout << "Ошибка: это не число, попробуйте ещё раз.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

char readCommand(const string& prompt)
{
    string cmd;
    while (true)
    {
        cout << prompt;
        if (!(cin >> cmd))
            continue;
        if (cmd.size() == 1)
            return cmd[0];
        cout << "Ошибка: нужно ввести один символ.\n";
    }
}
