#ifndef HISTORY_H
#define HISTORY_H

#include <vector>

class History
{
public:
    void reset(double first);          // начать новую цепочку
    double current() const;            // текущий результат
    void commit(double value, char op);// записать шаг
    bool undo();                       // отменить последний шаг; false, если нечего
    void show() const;                 // напечатать всю цепочку
private:
    std::vector<double> values;        // история результатов
    std::vector<char>   ops;           // история операций
};

#endif