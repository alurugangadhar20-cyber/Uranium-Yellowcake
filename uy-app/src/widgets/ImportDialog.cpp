#include "widgets/ImportDialog.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

ImportDialog::ImportDialog(QWidget* parent) : QDialog(parent)
{
    setWindowTitle("Import");
    setMinimumSize(500, 400);
    setupUI();
}

void ImportDialog::setupUI()
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(40, 40, 40, 40);
    layout->setSpacing(24);
    
    QLabel* iconLabel = new QLabel("↓");
    iconLabel->setObjectName("importIcon");
    iconLabel->setAlignment(Qt::AlignCenter);
    iconLabel->setStyleSheet("font-size: 48px; color: #FFD700;");
    layout->addWidget(iconLabel);
    
    QLabel* titleLabel = new QLabel("IMPORT ANYTHING");
    titleLabel->setObjectName("importTitle");
    titleLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(titleLabel);
    
    QLabel* descLabel = new QLabel("Drag files here or choose from computer");
    descLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(descLabel);
    
    QPushButton* chooseBtn = new QPushButton("Choose Files");
    chooseBtn->setObjectName("primaryActionBtn");
    chooseBtn->setFixedHeight(44);
    layout->addWidget(chooseBtn);
    
    layout->addStretch();
}
