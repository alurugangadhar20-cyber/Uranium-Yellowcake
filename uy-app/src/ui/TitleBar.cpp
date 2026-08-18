#include "ui/TitleBar.h"
#include <QHBoxLayout>
#include <QMouseEvent>

TitleBar::TitleBar(QWidget* parent) : QWidget(parent), isMaximized(false)
{
    setFixedHeight(40);
    setupUI();
    setupConnections();
}

void TitleBar::setupUI()
{
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setContentsMargins(12, 0, 12, 0);
    layout->setSpacing(16);
    
    // Logo
    logoLabel = new QLabel("UY");
    logoLabel->setObjectName("logoLabel");
    layout->addWidget(logoLabel);
    
    // Project name
    projectLabel = new QLabel("");
    projectLabel->setObjectName("projectLabel");
    layout->addWidget(projectLabel, 1);
    
    // Window controls
    QHBoxLayout* controlsLayout = new QHBoxLayout();
    controlsLayout->setSpacing(8);
    
    minimizeBtn = new QPushButton("─");
    minimizeBtn->setObjectName("minimizeBtn");
    minimizeBtn->setFixedSize(30, 30);
    controlsLayout->addWidget(minimizeBtn);
    
    maximizeBtn = new QPushButton("□");
    maximizeBtn->setObjectName("maximizeBtn");
    maximizeBtn->setFixedSize(30, 30);
    controlsLayout->addWidget(maximizeBtn);
    
    closeBtn = new QPushButton("×");
    closeBtn->setObjectName("closeBtn");
    closeBtn->setFixedSize(30, 30);
    controlsLayout->addWidget(closeBtn);
    
    layout->addLayout(controlsLayout);
}

void TitleBar::setupConnections()
{
    connect(minimizeBtn, &QPushButton::clicked, this, &TitleBar::onMinimize);
    connect(maximizeBtn, &QPushButton::clicked, this, &TitleBar::onMaximize);
    connect(closeBtn, &QPushButton::clicked, this, &TitleBar::onClose);
}

void TitleBar::setProjectName(const QString& name)
{
    projectLabel->setText(name.isEmpty() ? "" : "│ " + name);
}

void TitleBar::onMinimize()
{
    QWidget* window = windowHandle() ? nullptr : parentWidget();
    if (window) window->showMinimized();
    else if (parentWidget()) parentWidget()->showMinimized();
    emit minimizeClicked();
}

void TitleBar::onMaximize()
{
    QWidget* window = parentWidget();
    if (!window) return;
    
    if (isMaximized) {
        window->showNormal();
        maximizeBtn->setText("□");
    } else {
        window->showMaximized();
        maximizeBtn->setText("❐");
    }
    isMaximized = !isMaximized;
    emit maximizeClicked();
}

void TitleBar::onClose()
{
    QWidget* window = parentWidget();
    if (window) window->close();
    emit closeClicked();
}

// Enable dragging
void TitleBar::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        QWidget* window = parentWidget();
        if (window) {
            dragPosition = event->globalPosition().toPoint() - window->frameGeometry().topLeft();
            event->accept();
        }
    }
}

void TitleBar::mouseMoveEvent(QMouseEvent* event)
{
    if (event->buttons() & Qt::LeftButton) {
        QWidget* window = parentWidget();
        if (window && !isMaximized) {
            window->move(event->globalPosition().toPoint() - dragPosition);
            event->accept();
        }
    }
}
