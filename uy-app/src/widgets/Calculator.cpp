#include "Calculator.h"
#include <QGridLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QFont>
#include <QSizePolicy>

Calculator::Calculator(QWidget *parent) 
    : QWidget(parent), currentValue(0.0), pendingValue(0.0), 
      waitingForOperand(true) {
    
    setWindowTitle("Calculator");
    resize(300, 400);
    
    auto *layout = new QVBoxLayout(this);
    layout->setSpacing(10);
    layout->setContentsMargins(15, 15, 15, 15);
    
    // Display
    display = new QLineEdit(this);
    display->setReadOnly(true);
    display->setAlignment(Qt::AlignRight);
    display->setFont(QFont("Arial", 24, QFont::Bold));
    display->setText("0");
    display->setFixedHeight(60);
    layout->addWidget(display);
    
    // Calculator buttons grid
    auto *grid = new QGridLayout();
    grid->setSpacing(8);
    
    QStringList buttonLabels = {
        "C", "±", "/", "*",
        "7", "8", "9", "-",
        "4", "5", "6", "+",
        "1", "2", "3", "=",
        "0", ".", "", ""
    };
    
    int row = 0;
    int col = 0;
    
    for (const QString &label : buttonLabels) {
        if (label.isEmpty()) {
            col++;
            continue;
        }
        
        auto *btn = new QPushButton(label, this);
        btn->setFixedSize(60, 60);
        btn->setFont(QFont("Arial", 16, QFont::Bold));
        btn->setStyleSheet(R"(
            QPushButton {
                background-color: #2A2A2A;
                color: #FFFFFF;
                border: 1px solid #3A3A3A;
                border-radius: 8px;
            }
            QPushButton:hover {
                background-color: #3A3A3A;
                border-color: #FFD700;
            }
            QPushButton:pressed {
                background-color: #FFD700;
                color: #000000;
            }
        )");
        
        if (label == "=") {
            btn->setStyleSheet(R"(
                QPushButton {
                    background-color: #FFD700;
                    color: #000000;
                    border: 1px solid #E5C100;
                    border-radius: 8px;
                }
                QPushButton:hover {
                    background-color: #FFEA00;
                }
                QPushButton:pressed {
                    background-color: #E5C100;
                }
            )");
        } else if (label == "C") {
            btn->setStyleSheet(R"(
                QPushButton {
                    background-color: #FF5252;
                    color: #FFFFFF;
                    border: 1px solid #E04040;
                    border-radius: 8px;
                }
                QPushButton:hover {
                    background-color: #FF6B6B;
                }
                QPushButton:pressed {
                    background-color: #E04040;
                }
            )");
        }
        
        grid->addWidget(btn, row, col);
        
        connect(btn, &QPushButton::clicked, this, [this, label]() {
            if (label[0].isDigit() || label == ".") {
                onDigitClick();
            } else if (label == "=") {
                onEqualClick();
            } else if (label == "C") {
                onClearClick();
            } else {
                onOperatorClick();
            }
        });
        
        col++;
        if (col > 3) {
            col = 0;
            row++;
        }
    }
    
    layout->addLayout(grid);
}

void Calculator::onDigitClick() {
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;
    
    QString digit = btn->text();
    
    if (waitingForOperand) {
        display->setText(digit == "." ? "0." : digit);
        waitingForOperand = false;
    } else {
        QString currentText = display->text();
        if (digit == "." && currentText.contains(".")) {
            return; // Prevent multiple decimals
        }
        display->setText(currentText + digit);
    }
}

void Calculator::onOperatorClick() {
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;
    
    QString op = btn->text();
    calculate(op);
    pendingOperator = op;
    waitingForOperand = true;
}

void Calculator::onEqualClick() {
    if (pendingOperator.isEmpty()) {
        return;
    }
    calculate("=");
    pendingOperator.clear();
    waitingForOperand = true;
}

void Calculator::onClearClick() {
    currentValue = 0.0;
    pendingValue = 0.0;
    pendingOperator.clear();
    waitingForOperand = true;
    display->setText("0");
}

void Calculator::calculate(const QString &op) {
    double result = 0.0;
    currentValue = display->text().toDouble();
    
    if (pendingOperator.isEmpty()) {
        pendingValue = currentValue;
        return;
    }
    
    if (op == "=") {
        if (pendingOperator == "/" && currentValue == 0.0) {
            QMessageBox::critical(this, "Error", "Division by zero is not allowed!");
            onClearClick();
            return;
        }
        
        if (pendingOperator == "+") {
            result = pendingValue + currentValue;
        } else if (pendingOperator == "-") {
            result = pendingValue - currentValue;
        } else if (pendingOperator == "*") {
            result = pendingValue * currentValue;
        } else if (pendingOperator == "/") {
            result = pendingValue / currentValue;
        }
        
        display->setText(QString::number(result, 'g', 12));
        pendingValue = result;
    } else {
        if (op == "/" && currentValue == 0.0) {
            QMessageBox::critical(this, "Error", "Division by zero is not allowed!");
            onClearClick();
            return;
        }
        
        if (pendingOperator == "+") {
            result = pendingValue + currentValue;
        } else if (pendingOperator == "-") {
            result = pendingValue - currentValue;
        } else if (pendingOperator == "*") {
            result = pendingValue * currentValue;
        } else if (pendingOperator == "/") {
            result = pendingValue / currentValue;
        }
        
        pendingValue = result;
        display->setText(QString::number(result, 'g', 12));
    }
}
