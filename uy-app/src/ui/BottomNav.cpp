#include "ui/BottomNav.h"
#include <QHBoxLayout>
#include <QStyle>

BottomNav::BottomNav(QWidget* parent) : QWidget(parent), activeMode(Code)
{
    setFixedHeight(60);
    setupUI();
    updateButtonStates();
}

void BottomNav::setupUI()
{
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addStretch();
    
    codeBtn = new QPushButton("CODE");
    codeBtn->setObjectName("navBtn");
    codeBtn->setFixedSize(120, 44);
    connect(codeBtn, &QPushButton::clicked, this, &BottomNav::onCodeClicked);
    layout->addWidget(codeBtn);
    
    designBtn = new QPushButton("DESIGN");
    designBtn->setObjectName("navBtn");
    designBtn->setFixedSize(120, 44);
    connect(designBtn, &QPushButton::clicked, this, &BottomNav::onDesignClicked);
    layout->addWidget(designBtn);
    
    addBtn = new QPushButton("ADD");
    addBtn->setObjectName("navBtn");
    addBtn->setFixedSize(120, 44);
    connect(addBtn, &QPushButton::clicked, this, &BottomNav::onAddClicked);
    layout->addWidget(addBtn);
    
    layout->addStretch();
}

void BottomNav::updateButtonStates()
{
    codeBtn->setChecked(activeMode == Code);
    designBtn->setChecked(activeMode == Design);
    addBtn->setChecked(activeMode == Add);
    
    codeBtn->setProperty("active", activeMode == Code);
    designBtn->setProperty("active", activeMode == Design);
    addBtn->setProperty("active", activeMode == Add);
    
    style()->unpolish(codeBtn);
    style()->polish(codeBtn);
    style()->unpolish(designBtn);
    style()->polish(designBtn);
    style()->unpolish(addBtn);
    style()->polish(addBtn);
}

void BottomNav::setActiveMode(Mode mode)
{
    if (activeMode != mode) {
        activeMode = mode;
        updateButtonStates();
    }
}

void BottomNav::onCodeClicked()
{
    setActiveMode(Code);
    emit codeSelected();
}

void BottomNav::onDesignClicked()
{
    setActiveMode(Design);
    emit designSelected();
}

void BottomNav::onAddClicked()
{
    setActiveMode(Add);
    emit addSelected();
}
