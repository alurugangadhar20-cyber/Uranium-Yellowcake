#include "TitleBar.h"
#include <QApplication>
#include <QMouseEvent>

TitleBar::TitleBar(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("TitleBar");
    setFixedHeight(48);
    
    setupUI();
    setupConnections();
}

void TitleBar::setupUI()
{
    m_layout = new QHBoxLayout(this);
    m_layout->setContentsMargins(8, 0, 8, 0);
    m_layout->setSpacing(0);
    
    // Title label
    m_titleLabel = new QLabel("UY", this);
    m_titleLabel->setObjectName("titleLabel");
    m_titleLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    
    // Window control buttons
    m_minimizeButton = new QPushButton("─", this);
    m_minimizeButton->setObjectName("minimizeButton");
    m_minimizeButton->setFixedSize(32, 32);
    
    m_maximizeButton = new QPushButton("□", this);
    m_maximizeButton->setObjectName("maximizeButton");
    m_maximizeButton->setFixedSize(32, 32);
    
    m_closeButton = new QPushButton("×", this);
    m_closeButton->setObjectName("closeButton");
    m_closeButton->setFixedSize(32, 32);
    
    // Add widgets to layout
    m_layout->addWidget(m_titleLabel);
    m_layout->addStretch();
    m_layout->addWidget(m_minimizeButton);
    m_layout->addWidget(m_maximizeButton);
    m_layout->addWidget(m_closeButton);
}

void TitleBar::setupConnections()
{
    connect(m_minimizeButton, &QPushButton::clicked, this, &TitleBar::onMinimizeClicked);
    connect(m_maximizeButton, &QPushButton::clicked, this, &TitleBar::onMaximizeClicked);
    connect(m_closeButton, &QPushButton::clicked, this, &TitleBar::onCloseClicked);
}

void TitleBar::setTitle(const QString &title)
{
    m_titleLabel->setText(title);
}

void TitleBar::onMinimizeClicked()
{
    if (parentWidget()) {
        parentWidget()->showMinimized();
    }
}

void TitleBar::onMaximizeClicked()
{
    if (parentWidget()) {
        if (parentWidget()->isMaximized()) {
            parentWidget()->showNormal();
        } else {
            parentWidget()->showMaximized();
        }
    }
}

void TitleBar::onCloseClicked()
{
    if (parentWidget()) {
        parentWidget()->close();
    }
}

void TitleBar::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragPosition = event->globalPos() - parentWidget()->frameGeometry().topLeft();
        event->accept();
    }
}

void TitleBar::mouseMoveEvent(QMouseEvent *event)
{
    if (event->buttons() & Qt::LeftButton && parentWidget()) {
        parentWidget()->move(event->globalPos() - m_dragPosition);
        event->accept();
    }
}
