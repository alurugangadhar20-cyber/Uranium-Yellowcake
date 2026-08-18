#include "TitleBar.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QMouseEvent>
#include <QPainter>
#include <QApplication>

TitleBar::TitleBar(QWidget *parent)
    : QWidget(parent)
    , m_logoLabel(nullptr)
    , m_projectLabel(nullptr)
    , m_searchEdit(nullptr)
    , m_notifyButton(nullptr)
    , m_minimizeButton(nullptr)
    , m_maximizeButton(nullptr)
    , m_closeButton(nullptr)
    , m_mousePressed(false)
{
    setFixedHeight(50);
    setObjectName("titleBar");
    setupUI();
}

void TitleBar::setProjectName(const QString &name)
{
    if (m_projectLabel) {
        m_projectLabel->setText(name);
    }
}

QString TitleBar::projectName() const
{
    return m_projectLabel ? m_projectLabel->text() : QString();
}

void TitleBar::setupUI()
{
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setSpacing(15);
    layout->setContentsMargins(20, 8, 20, 8);
    
    // UY Logo
    m_logoLabel = new QLabel("UY");
    m_logoLabel->setObjectName("logoLabel");
    m_logoLabel->setFixedSize(36, 36);
    m_logoLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(m_logoLabel);
    
    // Separator
    QLabel *separator = new QLabel("|");
    separator->setObjectName("separatorLabel");
    layout->addWidget(separator);
    
    // Project Name
    m_projectLabel = new QLabel("MyProject");
    m_projectLabel->setObjectName("projectLabel");
    layout->addWidget(m_projectLabel);
    
    // Spacer
    layout->addStretch();
    
    // Search Box
    m_searchEdit = new QLineEdit();
    m_searchEdit->setObjectName("searchEdit");
    m_searchEdit->setPlaceholderText("Search...");
    m_searchEdit->setFixedWidth(250);
    connect(m_searchEdit, &QLineEdit::textChanged, this, &TitleBar::searchTextChanged);
    layout->addWidget(m_searchEdit);
    
    // Notification Button
    m_notifyButton = new QPushButton("●");
    m_notifyButton->setObjectName("notifyButton");
    m_notifyButton->setFixedSize(28, 28);
    layout->addWidget(m_notifyButton);
    
    // Window Controls
    m_minimizeButton = new QPushButton("─");
    m_minimizeButton->setObjectName("minimizeButton");
    m_minimizeButton->setFixedSize(36, 28);
    connect(m_minimizeButton, &QPushButton::clicked, this, &TitleBar::minimizeClicked);
    layout->addWidget(m_minimizeButton);
    
    m_maximizeButton = new QPushButton("□");
    m_maximizeButton->setObjectName("maximizeButton");
    m_maximizeButton->setFixedSize(36, 28);
    connect(m_maximizeButton, &QPushButton::clicked, this, &TitleBar::maximizeClicked);
    layout->addWidget(m_maximizeButton);
    
    m_closeButton = new QPushButton("×");
    m_closeButton->setObjectName("closeButton");
    m_closeButton->setFixedSize(36, 28);
    connect(m_closeButton, &QPushButton::clicked, this, &TitleBar::closeClicked);
    layout->addWidget(m_closeButton);
}

void TitleBar::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_mousePressed = true;
        m_mousePos = event->globalPosition().toPoint() - frameGeometry().topLeft();
        event->accept();
    }
}

void TitleBar::mouseMoveEvent(QMouseEvent *event)
{
    if (m_mousePressed && event->buttons() & Qt::LeftButton) {
        move(event->globalPosition().toPoint() - m_mousePos);
        event->accept();
    }
}

void TitleBar::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_mousePressed = false;
        event->accept();
    }
}

void TitleBar::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // Draw bottom border
    painter.fillRect(0, height() - 1, width(), 1, QColor(45, 45, 45));
}
