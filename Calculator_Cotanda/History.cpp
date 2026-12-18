#include <vector>
#include "History.h"
#include <iostream>

using namespace std;

void History::reset(double first)
{
    values.clear();
    ops.clear();
    values.push_back(first);
}

double History::current() const
{
    return values.back();
}

void History::commit(double value, char op)
{
    values.push_back(value);
    ops.push_back(op);
}

bool History::undo()
{
    if (values.size() < 2)
        return false;
    values.pop_back();
    ops.pop_back();
    return true;
}

void History::show() const
{
    cout << "\nИстория вычислений:\n" << values[0];
    for (size_t i = 0; i < ops.size(); ++i)
        cout << " " << ops[i] << " " << values[i + 1];
    cout << " = " << values.back() << "\n";
}