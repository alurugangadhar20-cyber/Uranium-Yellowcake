#include "Components.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QLabel>
#include <QApplication>
#include <QScreen>

// ============== UYButton ==============

UYButton::UYButton(const QString &text, Style style, QWidget *parent)
    : QPushButton(text, parent)
    , m_style(style)
{
    setButtonStyle(style);
}

void UYButton::setButtonStyle(Style style)
{
    m_style = style;
    
    switch (style) {
        case Style::Primary:
            setStyleSheet(R"(
                QPushButton {
                    background: #FFD700;
                    color: #1a1a1a;
                    border: none;
                    border-radius: 6px;
                    padding: 8px 20px;
                    font-weight: 600;
                    font-size: 13px;
                }
                QPushButton:hover {
                    background: #FFE44D;
                }
                QPushButton:pressed {
                    background: #E5C200;
                }
            )");
            break;
            
        case Style::Secondary:
            setStyleSheet(R"(
                QPushButton {
                    background: #3a3a3a;
                    color: #FFFFFF;
                    border: 1px solid #555555;
                    border-radius: 6px;
                    padding: 8px 20px;
                    font-weight: 500;
                    font-size: 13px;
                }
                QPushButton:hover {
                    background: #4a4a4a;
                    border-color: #666666;
                }
                QPushButton:pressed {
                    background: #2a2a2a;
                }
            )");
            break;
            
        case Style::Ghost:
            setStyleSheet(R"(
                QPushButton {
                    background: transparent;
                    color: #CCCCCC;
                    border: none;
                    border-radius: 6px;
                    padding: 8px 16px;
                    font-size: 13px;
                }
                QPushButton:hover {
                    background: #2a2a2a;
                    color: #FFFFFF;
                }
            )");
            break;
            
        case Style::Icon:
            setStyleSheet(R"(
                QPushButton {
                    background: transparent;
                    color: #888888;
                    border: none;
                    border-radius: 4px;
                    padding: 4px;
                    font-size: 14px;
                }
                QPushButton:hover {
                    background: #2a2a2a;
                    color: #FFD700;
                }
            )");
            break;
            
        case Style::Destructive:
            setStyleSheet(R"(
                QPushButton {
                    background: #c0392b;
                    color: #FFFFFF;
                    border: none;
                    border-radius: 6px;
                    padding: 8px 20px;
                    font-weight: 600;
                    font-size: 13px;
                }
                QPushButton:hover {
                    background: #e74c3c;
                }
                QPushButton:pressed {
                    background: #a93226;
                }
            )");
            break;
    }
}

// ============== UYLineEdit ==============

UYLineEdit::UYLineEdit(QWidget *parent)
    : QLineEdit(parent)
{
    applyStyle();
}

void UYLineEdit::applyStyle()
{
    setStyleSheet(R"(
        QLineEdit {
            background: #2a2a2a;
            color: #FFFFFF;
            border: 1px solid #444444;
            border-radius: 6px;
            padding: 8px 12px;
            font-size: 13px;
            selection-background-color: #FFD700;
            selection-color: #1a1a1a;
        }
        QLineEdit:focus {
            border: 1px solid #FFD700;
        }
        QLineEdit:disabled {
            background: #1f1f1f;
            color: #666666;
        }
        QLineEdit::placeholder {
            color: #666666;
        }
    )");
}

// ============== UYComboBox ==============

UYComboBox::UYComboBox(QWidget *parent)
    : QComboBox(parent)
{
    applyStyle();
}

void UYComboBox::applyStyle()
{
    setStyleSheet(R"(
        QComboBox {
            background: #2a2a2a;
            color: #FFFFFF;
            border: 1px solid #444444;
            border-radius: 6px;
            padding: 6px 12px;
            font-size: 13px;
        }
        QComboBox:focus {
            border: 1px solid #FFD700;
        }
        QComboBox::drop-down {
            border: none;
            width: 24px;
        }
        QComboBox::down-arrow {
            image: none;
            border-left: 4px solid transparent;
            border-right: 4px solid transparent;
            border-top: 5px solid #888888;
            margin-right: 8px;
        }
        QComboBox QAbstractItemView {
            background: #2a2a2a;
            color: #FFFFFF;
            border: 1px solid #444444;
            selection-background-color: #FFD700;
            selection-color: #1a1a1a;
        }
        QComboBox QAbstractItemView::item {
            padding: 6px 12px;
        }
        QComboBox QAbstractItemView::item:hover {
            background: #3a3a3a;
        }
        QComboBox QAbstractItemView::item:selected {
            background: #FFD700;
            color: #1a1a1a;
        }
    )");
}

// ============== UYContextMenu ==============

UYContextMenu::UYContextMenu(QWidget *parent)
    : QWidget(parent, Qt::Popup | Qt::FramelessWindowHint)
    , m_layout(nullptr)
{
    setAttribute(Qt::WA_TranslucentBackground);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    
    QWidget *contentWidget = new QWidget(this);
    contentWidget->setObjectName("contextMenuContent");
    contentWidget->setStyleSheet(R"(
        QWidget#contextMenuContent {
            background: #2a2a2a;
            border: 1px solid #444444;
            border-radius: 8px;
        }
    )");
    
    m_layout = new QVBoxLayout(contentWidget);
    m_layout->setSpacing(2);
    m_layout->setContentsMargins(4, 4, 4, 4);
    
    mainLayout->addWidget(contentWidget);
}

void UYContextMenu::addItem(const QString &text)
{
    QPushButton *button = new QPushButton(text, this);
    button->setStyleSheet(R"(
        QPushButton {
            background: transparent;
            color: #CCCCCC;
            border: none;
            padding: 6px 16px;
            text-align: left;
            font-size: 13px;
        }
        QPushButton:hover {
            background: #3a3a3a;
            color: #FFFFFF;
        }
    )");
    connect(button, &QPushButton::clicked, this, [this, text]() {
        emit itemClicked(text);
        hide();
    });
    m_layout->addWidget(button);
}

void UYContextMenu::addSeparator()
{
    QLabel *separator = new QLabel(this);
    separator->setFixedHeight(1);
    separator->setStyleSheet("background: #444444; margin: 4px 8px;");
    m_layout->addWidget(separator);
}

// ============== UYTooltip ==============

UYTooltip::UYTooltip(QWidget *parent)
    : QLabel(parent)
{
    setWindowFlags(Qt::Tool | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_ShowWithoutActivating);
    applyStyle();
}

void UYTooltip::setText(const QString &text)
{
    QLabel::setText(text);
    adjustSize();
}

void UYTooltip::showNear(QWidget *widget)
{
    if (!widget) return;
    
    QPoint pos = widget->mapToGlobal(widget->rect().bottomRight());
    pos.rx() += 10;
    move(pos);
    show();
}

void UYTooltip::applyStyle()
{
    setStyleSheet(R"(
        QLabel {
            background: rgba(42, 42, 42, 250);
            color: #FFFFFF;
            border: 1px solid #444444;
            border-radius: 4px;
            padding: 6px 10px;
            font-size: 12px;
        }
    )");
}
