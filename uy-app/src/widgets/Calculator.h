#pragma once

#include <QWidget>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>

class Calculator : public QWidget {
    Q_OBJECT

public:
    explicit Calculator(QWidget *parent = nullptr);

private slots:
    void onDigitClick();
    void onOperatorClick();
    void onEqualClick();
    void onClearClick();

private:
    QLineEdit *display;
    double currentValue;
    double pendingValue;
    QString pendingOperator;
    bool waitingForOperand;

    void calculate(const QString &op);
};
