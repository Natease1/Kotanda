#include "Calculator_Cotanda.h"
#include "math.h"
#include <QPushButton>
#include <QMessageBox>

using namespace std;

// кусочек с main, оставим пока что
int main()
{
	return 0;
}

Calculator::Calculator(QWidget @id871537943(*parent)) : QWidget(parent) {
    setWindowTitle("Калькулятор");
    setFixedSize(280, 340);

    display_ = new QLineEdit("0");
    display_->setReadOnly(true);
    display_->setAlignment(Qt::AlignRight);
    display_->setFixedHeight(40);
}

void Calculator::setDigitButton(QPushButton* btn, const QString& digit) {
    connect(btn, &QPushButton::clicked, this, [this, digit] { onDigit(digit); });
}

void Calculator::setOperationButton(QPushButton* btn, const QString& op) {
    connect(btn, &QPushButton::clicked, this, [this, op] { onOperation(op); });
}

void Calculator::setEqualsButton(QPushButton* btn) {
    connect(btn, &QPushButton::clicked, this, &Calculator::onEquals);
}

void Calculator::setClearButton(QPushButton* btn) {
    connect(btn, &QPushButton::clicked, this, &Calculator::onClear);
}

void Calculator::onDigit(const QString& digit) {
    if (awaitingSecond_) {
        display_->setText("");
        awaitingSecond_ = false;
    }
    display_->setText(display_->text() == "0" ? digit : display_->text() + digit);
}

void Calculator::onOperation(const QString& op) {
    firstNumber_ = display_->text().toDouble();
    operation_ = op;
    awaitingSecond_ = true;
}

void Calculator::onEquals() {
    if (operation_.isEmpty()) return;

    double secondNumber = display_->text().toDouble();
    double result = 0;

    if (!calculate(firstNumber_, operation_, secondNumber, result)) {
        QMessageBox::warning(this, "Ошибка", "Деление на ноль!");
        return;
    }

    display_->setText(QString::number(result, 'g', 12));
    operation_.clear();
    awaitingSecond_ = true;
}

void Calculator::onClear() {
    display_->setText("0");
    firstNumber_ = 0;
    operation_.clear();
    awaitingSecond_ = false;
}
