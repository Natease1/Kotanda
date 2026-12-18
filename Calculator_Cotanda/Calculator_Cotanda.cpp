#include "Calculator_Cotanda.h"
#include "Elina_branch.h"
#include "History.h"
#include "input.h"
#include <windows.h>
#include <iostream>

using namespace std;

int main() {
    SetConsoleOutputCP(CP_UTF8); // 65001
    SetConsoleCP(CP_UTF8);
    History hist;

    cout << "=== Калькулятор ===\n";
    double current = readNumber("Введите первое число: ");
    hist.reset(current);

    while (true) {
        cout << "\nТекущее значение: " << current << "\n";
        char cmd = readCommand(
            "Введите операцию (+, -, *, /, %, ^) или команду:\n"
            "  s - корень, l - log10, n - ln\n"
            "  u - отменить шаг, h - показать историю, q - выход\n> "
        );

        if (cmd == 'q') break;

        if (cmd == 'u') {
            if (hist.undo()) {
                current = hist.current();
                cout << "Шаг отменён. Текущее значение: " << current << "\n";
            }
            else {
                cout << "Отменять нечего.\n";
            }
            continue;
        }

        if (cmd == 'h') {
            hist.show();
            continue;
        }

        if (cmd == 's' || cmd == 'l' || cmd == 'n') {
            double out = 0;
            if (applyUnary(current, cmd, out)) {
                current = out;
                hist.commit(current, cmd);
                cout << "Результат: " << current << "\n";
            }
            continue;
        }

        // Бинарные операции
        double num = readNumber("Введите второе число: ");
        bool ok = true;
        double res = apply(current, cmd, num, ok);

        if (ok) {
            current = res;
            hist.commit(current, cmd);
            cout << "Результат: " << current << "\n";
        }
        else {
            cout << "Операция не выполнена, текущее значение осталось " << current << "\n";
        }
    }

    cout << "Выход из калькулятора.\n";
    return 0;
}
