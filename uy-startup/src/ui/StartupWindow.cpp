#include "StartupWindow.h"
#include <QFile>
#include <QTextStream>
#include <QApplication>
#include <QMessageBox>
#include <QPushButton>

StartupWindow::StartupWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_isFirstLaunch(false)
{
    setWindowTitle("UY - Uranium Yellowcake");
    setMinimumSize(1440, 900);
    resize(1440, 900);
    
    applyFramelessWindow();
    setupUI();
    setupConnections();
    loadStyleSheet();
    setupMockData();
}

StartupWindow::~StartupWindow()
{
}

void StartupWindow::applyFramelessWindow()
{
    // Set frameless window hint for custom title bar
    setWindowFlags(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground, false);
}

void StartupWindow::setupUI()
{
    // Central widget
    m_centralWidget = new QWidget(this);
    m_centralWidget->setObjectName("centralWidget");
    setCentralWidget(m_centralWidget);
    
    // Main vertical layout
    m_mainLayout = new QVBoxLayout(m_centralWidget);
    m_mainLayout->setContentsMargins(0, 0, 0, 0);
    m_mainLayout->setSpacing(0);
    
    // Title bar
    m_titleBar = new TitleBar(this);
    m_mainLayout->addWidget(m_titleBar);
    
    // Brand header
    m_brandHeader = new BrandHeader(this);
    m_mainLayout->addWidget(m_brandHeader);
    
    // Action panel
    m_actionPanel = new ActionPanel(this);
    m_mainLayout->addWidget(m_actionPanel);
    
    // Recent projects panel
    m_recentProjectsPanel = new RecentProjectsPanel(this);
    m_mainLayout->addWidget(m_recentProjectsPanel, 1);
    
    // Settings button in footer
    QPushButton *settingsButton = new QPushButton("⚙ Settings", this);
    settingsButton->setObjectName("settingsButton");
    settingsButton->setFixedHeight(44);
    settingsButton->setCursor(Qt::PointingHandCursor);
    m_mainLayout->addWidget(settingsButton);
}

void StartupWindow::setupConnections()
{
    connect(m_actionPanel, &ActionPanel::newProjectClicked, this, &StartupWindow::onNewProjectClicked);
    connect(m_actionPanel, &ActionPanel::openProjectClicked, this, &StartupWindow::onOpenProjectClicked);
    connect(m_actionPanel, &ActionPanel::openFolderClicked, this, &StartupWindow::onOpenFolderClicked);
    connect(m_actionPanel, &ActionPanel::importProjectClicked, this, &StartupWindow::onImportProjectClicked);
    
    connect(m_recentProjectsPanel, &RecentProjectsPanel::projectSelected, this, &StartupWindow::onProjectSelected);
    connect(m_recentProjectsPanel, &RecentProjectsPanel::openProjectRequested, this, &StartupWindow::onOpenProjectRequested);
}

void StartupWindow::loadStyleSheet()
{
    QFile styleFile(":/styles/UYStyle.qss");
    if (styleFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream stream(&styleFile);
        QString styleSheet = stream.readAll();
        qApp->setStyleSheet(styleSheet);
        styleFile.close();
    }
}

void StartupWindow::setupMockData()
{
    // Create mock project data
    QList<ProjectItem::ProjectInfo> projects;
    
    projects.append({
        "My Application",
        "C:\\Projects\\MyApplication",
        "Desktop App",
        "2 hours ago"
    });
    
    projects.append({
        "Data Processor",
        "D:\\Development\\DataProcessor",
        "Console App",
        "Yesterday"
    });
    
    projects.append({
        "Web Server",
        "C:\\UY\\Projects\\WebServer",
        "Server App",
        "Aug 15"
    });
    
    projects.append({
        "Game Engine",
        "C:\\Projects\\GameEngine",
        "Game",
        "Aug 10"
    });
    
    projects.append({
        "Mobile App",
        "D:\\Dev\\MobileApp",
        "Mobile App",
        "Aug 5"
    });
    
    m_recentProjectsPanel->setProjects(projects);
    showRecentProjectsState();
}

void StartupWindow::showFirstLaunchState()
{
    m_isFirstLaunch = true;
    m_recentProjectsPanel->showEmptyState(true);
}

void StartupWindow::showRecentProjectsState()
{
    m_isFirstLaunch = false;
    m_recentProjectsPanel->showProjectsState();
}

void StartupWindow::onNewProjectClicked()
{
    QMessageBox::information(this, "New Project", 
        "New Project dialog would open here.\n\n(This is UI-only prototype)");
}

void StartupWindow::onOpenProjectClicked()
{
    QMessageBox::information(this, "Open Project", 
        "Open Project dialog would open here.\n\n(This is UI-only prototype)");
}

void StartupWindow::onOpenFolderClicked()
{
    QMessageBox::information(this, "Open Folder", 
        "Open Folder dialog would open here.\n\n(This is UI-only prototype)");
}

void StartupWindow::onImportProjectClicked()
{
    QMessageBox::information(this, "Import Project", 
        "Import Project dialog would open here.\n\n(This is UI-only prototype)");
}

void StartupWindow::onProjectSelected(const QString &path)
{
    // Project selected - could show preview or details
    qDebug() << "Project selected:" << path;
}

void StartupWindow::onOpenProjectRequested(const QString &path)
{
    QMessageBox::information(this, "Opening Project", 
        QString("Opening project:\n%1\n\n(This is UI-only prototype)").arg(path));
}
