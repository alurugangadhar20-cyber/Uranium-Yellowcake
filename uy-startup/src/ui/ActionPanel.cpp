#include "ActionPanel.h"

ActionPanel::ActionPanel(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("ActionPanel");
    
    setupUI();
    setupConnections();
}

void ActionPanel::setupUI()
{
    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(20, 10, 20, 10);
    m_layout->setSpacing(16);
    
    // Primary actions row (New Project, Open Project)
    m_primaryActionsLayout = new QHBoxLayout();
    m_primaryActionsLayout->setSpacing(12);
    m_primaryActionsLayout->setAlignment(Qt::AlignCenter);
    
    m_newProjectButton = createPrimaryButton("New Project");
    m_openProjectButton = createPrimaryButton("Open Project");
    
    m_primaryActionsLayout->addWidget(m_newProjectButton);
    m_primaryActionsLayout->addWidget(m_openProjectButton);
    
    // Secondary actions row (Open Folder, Import Project)
    m_secondaryActionsLayout = new QHBoxLayout();
    m_secondaryActionsLayout->setSpacing(12);
    m_secondaryActionsLayout->setAlignment(Qt::AlignCenter);
    
    m_openFolderButton = createSecondaryButton("Open Folder");
    m_importProjectButton = createSecondaryButton("Import Project");
    
    m_secondaryActionsLayout->addWidget(m_openFolderButton);
    m_secondaryActionsLayout->addWidget(m_importProjectButton);
    
    m_layout->addLayout(m_primaryActionsLayout);
    m_layout->addLayout(m_secondaryActionsLayout);
}

void ActionPanel::setupConnections()
{
    connect(m_newProjectButton, &QPushButton::clicked, this, &ActionPanel::onNewProjectClicked);
    connect(m_openProjectButton, &QPushButton::clicked, this, &ActionPanel::onOpenProjectClicked);
    connect(m_openFolderButton, &QPushButton::clicked, this, &ActionPanel::onOpenFolderClicked);
    connect(m_importProjectButton, &QPushButton::clicked, this, &ActionPanel::onImportProjectClicked);
}

QPushButton* ActionPanel::createPrimaryButton(const QString &text)
{
    QPushButton *button = new QPushButton(text, this);
    button->setObjectName("primaryButton");
    return button;
}

QPushButton* ActionPanel::createSecondaryButton(const QString &text)
{
    QPushButton *button = new QPushButton(text, this);
    button->setObjectName("secondaryButton");
    return button;
}

void ActionPanel::onNewProjectClicked()
{
    emit newProjectClicked();
}

void ActionPanel::onOpenProjectClicked()
{
    emit openProjectClicked();
}

void ActionPanel::onOpenFolderClicked()
{
    emit openFolderClicked();
}

void ActionPanel::onImportProjectClicked()
{
    emit importProjectClicked();
}
