#ifndef OPERATIONS_H
#define OPERATIONS_H


double apply(double res, char op, double num, bool& ok);


bool applyUnary(double res, char op, double& out);

#endif


#include "operations.h"
#include <iostream>
#include <cmath>

using namespace std;

double apply(double res, char op, double num, bool& ok)
{
    ok = true;
    double r = res;

    switch (op)
    {
    case '+': r = res + num; break;
    case '-': r = res - num; break;
    case '*': r = res * num; break;
    case '/':
        if (num == 0) { cout << "Ошибка: на ноль делить нельзя!\n"; ok = false; return res; }
        r = res / num;
        break;
    case '%': r = res * num / 100.0; break; // 200 % 15 -> 15% от 200
    case '^': r = pow(res, num); break;
    default:
        cout << "Ошибка: неизвестная операция '" << op << "'!\n";
        ok = false;
        return res;
    }

    if (!isfinite(r))
    {
        cout << "Ошибка: результат слишком велик или не определён!\n";
        ok = false;
        return res;
    }
    return r;
}

bool applyUnary(double res, char op, double& out)
{
    switch (op)
    {
    case 's':
        if (res < 0) { cout << "Ошибка: корень из отрицательного числа не существует!\n"; return false; }
        out = sqrt(res);
        return true;
    case 'l':
    case 'n':
        if (res <= 0) { cout << "Ошибка: логарифм определён только для чисел больше нуля!\n"; return false; }
        out = (op == 'l') ? log10(res) : log(res);
        return true;
    default:
        return false;
    }
}