#include "widgets/PropertiesPanel.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QFormLayout>

PropertiesPanel::PropertiesPanel(QWidget* parent) : QWidget(parent)
{
    setFixedWidth(300);
    setupUI();
}

void PropertiesPanel::setupUI()
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(16);
    
    QLabel* header = new QLabel("PROPERTIES");
    header->setObjectName("panelHeader");
    layout->addWidget(header);
    
    QFormLayout* form = new QFormLayout();
    form->setSpacing(8);
    
    form->addRow(new QLabel("Name:"), new QLabel("main.cpp"));
    form->addRow(new QLabel("Type:"), new QLabel("C++ Source"));
    form->addRow(new QLabel("Location:"), new QLabel("/src/main.cpp"));
    form->addRow(new QLabel("Size:"), new QLabel("4.2 KB"));
    form->addRow(new QLabel("Modified:"), new QLabel("Today, 11:42 PM"));
    
    layout->addLayout(form);
    layout->addStretch();
}
