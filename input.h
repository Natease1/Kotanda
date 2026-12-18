#ifndef INPUT_H
#define INPUT_H

#include <string>

// Читает дробное число; при ошибке ввода просит повторить
double readNumber(const std::string& prompt);

// Читает односимвольную команду; при ошибке просит повторить
char readCommand(const std::string& prompt);

#endif
