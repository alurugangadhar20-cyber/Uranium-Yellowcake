#include "ui/StartupScreen.h"
#include "core/AppContext.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>

StartupScreen::StartupScreen(QWidget* parent) : QWidget(parent), isFirstLaunch(false)
{
    setupUI();
    setupConnections();
    loadRecentProjects();
}

void StartupScreen::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(60, 40, 60, 40);
    mainLayout->setSpacing(30);
    
    // Branding
    logoLabel = new QLabel("UY");
    logoLabel->setObjectName("logoLabel");
    logoLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(logoLabel);
    
    titleLabel = new QLabel("Uranium Yellowcake");
    titleLabel->setObjectName("titleLabel");
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);
    
    subtitleLabel = new QLabel("Visual Development Environment");
    subtitleLabel->setObjectName("subtitleLabel");
    subtitleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(subtitleLabel);
    
    mainLayout->addSpacing(20);
    
    // Primary actions
    QHBoxLayout* primaryActionsLayout = new QHBoxLayout();
    primaryActionsLayout->setSpacing(20);
    
    newProjectBtn = new QPushButton("New Project");
    newProjectBtn->setObjectName("primaryActionBtn");
    newProjectBtn->setFixedSize(200, 50);
    primaryActionsLayout->addWidget(newProjectBtn);
    
    openProjectBtn = new QPushButton("Open Project");
    openProjectBtn->setObjectName("secondaryActionBtn");
    openProjectBtn->setFixedSize(200, 50);
    primaryActionsLayout->addWidget(openProjectBtn);
    
    primaryActionsLayout->addStretch();
    mainLayout->addLayout(primaryActionsLayout);
    
    // Secondary actions
    QHBoxLayout* secondaryActionsLayout = new QHBoxLayout();
    secondaryActionsLayout->setSpacing(16);
    
    openFolderBtn = new QPushButton("Open Folder");
    openFolderBtn->setObjectName("linkBtn");
    openFolderBtn->setFixedHeight(36);
    secondaryActionsLayout->addWidget(openFolderBtn);
    
    importProjectBtn = new QPushButton("Import Project");
    importProjectBtn->setObjectName("linkBtn");
    importProjectBtn->setFixedHeight(36);
    secondaryActionsLayout->addWidget(importProjectBtn);
    
    secondaryActionsLayout->addStretch();
    mainLayout->addLayout(secondaryActionsLayout);
    
    mainLayout->addSpacing(20);
    
    // Recent projects section
    recentLabel = new QLabel("Recent Projects");
    recentLabel->setObjectName("sectionLabel");
    mainLayout->addWidget(recentLabel);
    
    // Search box
    searchBox = new QLineEdit();
    searchBox->setObjectName("searchBox");
    searchBox->setPlaceholderText("Search projects...");
    searchBox->setFixedHeight(36);
    mainLayout->addWidget(searchBox);
    
    // Project list
    projectList = new QListWidget();
    projectList->setObjectName("projectList");
    projectList->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    projectList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    mainLayout->addWidget(projectList, 1);
    
    // Settings
    QHBoxLayout* footerLayout = new QHBoxLayout();
    settingsBtn = new QPushButton("Settings");
    settingsBtn->setObjectName("settingsBtn");
    settingsBtn->setFixedHeight(32);
    footerLayout->addWidget(settingsBtn);
    footerLayout->addStretch();
    mainLayout->addLayout(footerLayout);
}

void StartupScreen::setupConnections()
{
    connect(newProjectBtn, &QPushButton::clicked, this, &StartupScreen::onNewProject);
    connect(openProjectBtn, &QPushButton::clicked, this, &StartupScreen::onOpenProject);
    connect(openFolderBtn, &QPushButton::clicked, this, &StartupScreen::onOpenFolder);
    connect(importProjectBtn, &QPushButton::clicked, this, &StartupScreen::onImportProject);
    connect(projectList, &QListWidget::itemDoubleClicked, this, &StartupScreen::onProjectDoubleClicked);
    connect(searchBox, &QLineEdit::textChanged, this, &StartupScreen::onSearchTextChanged);
}

void StartupScreen::loadRecentProjects()
{
    AppContext* ctx = AppContext::instance();
    QList<ProjectInfo> projects = ctx->getRecentProjects();
    
    if (projects.isEmpty()) {
        updateFirstLaunchState();
        return;
    }
    
    projectList->clear();
    for (const auto& project : projects) {
        QListWidgetItem* item = new QListWidgetItem();
        
        QWidget* itemWidget = new QWidget();
        QVBoxLayout* layout = new QVBoxLayout(itemWidget);
        layout->setContentsMargins(12, 8, 12, 8);
        layout->setSpacing(4);
        
        QLabel* nameLabel = new QLabel(project.name);
        nameLabel->setObjectName("projectNameLabel");
        layout->addWidget(nameLabel);
        
        QLabel* pathLabel = new QLabel(project.path);
        pathLabel->setObjectName("projectPathLabel");
        layout->addWidget(pathLabel);
        
        QHBoxLayout* metaLayout = new QHBoxLayout();
        metaLayout->addStretch();
        
        QLabel* typeLabel = new QLabel(project.type);
        typeLabel->setObjectName("projectTypeLabel");
        metaLayout->addWidget(typeLabel);
        
        QLabel* timeLabel = new QLabel(project.lastOpened);
        timeLabel->setObjectName("projectTimeLabel");
        metaLayout->addWidget(timeLabel);
        
        layout->addLayout(metaLayout);
        itemWidget->setLayout(layout);
        
        item->setSizeHint(itemWidget->sizeHint());
        projectList->addItem(item);
        projectList->setItemWidget(item, itemWidget);
    }
}

void StartupScreen::updateFirstLaunchState()
{
    isFirstLaunch = true;
    projectList->setVisible(false);
    searchBox->setVisible(false);
    recentLabel->setText("Create your first project");
}

void StartupScreen::onNewProject()
{
    emit projectOpened("New Project");
}

void StartupScreen::onOpenProject()
{
    emit openProjectRequested();
}

void StartupScreen::onOpenFolder()
{
    emit openFolderRequested();
}

void StartupScreen::onImportProject()
{
    emit importProjectRequested();
}

void StartupScreen::onProjectDoubleClicked(QListWidgetItem* item)
{
    QWidget* widget = projectList->itemWidget(item);
    if (widget) {
        QLabel* nameLabel = widget->findChild<QLabel*>("projectNameLabel");
        if (nameLabel) {
            emit projectOpened(nameLabel->text());
        }
    }
}

void StartupScreen::onSearchTextChanged(const QString& text)
{
    for (int i = 0; i < projectList->count(); ++i) {
        QListWidgetItem* item = projectList->item(i);
        QWidget* widget = projectList->itemWidget(item);
        if (widget) {
            QLabel* nameLabel = widget->findChild<QLabel*>("projectNameLabel");
            if (nameLabel) {
                bool matches = nameLabel->text().contains(text, Qt::CaseInsensitive);
                item->setHidden(!matches);
            }
        }
    }
}
