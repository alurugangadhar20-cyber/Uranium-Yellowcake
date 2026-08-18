#include "MainWindow.h"
#include "TitleBar.h"
#include "BottomNav.h"
#include "Workspace.h"
#include "DockPanel.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QFile>
#include <QDir>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_titleBar(nullptr)
    , m_bottomNav(nullptr)
    , m_workspaceStack(nullptr)
    , m_codeWorkspace(nullptr)
    , m_designWorkspace(nullptr)
    , m_addWorkspace(nullptr)
    , m_centralWidget(nullptr)
    , m_mainLayout(nullptr)
    , m_projectName("MyProject")
{
    setWindowTitle("UY - Uranium Yellowcake");
    setMinimumSize(1440, 900);
    
    // Remove default window frame for custom title bar
    setWindowFlags(Qt::FramelessWindowHint);
    
    setupUI();
    loadStyleSheet();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setProjectName(const QString &name)
{
    m_projectName = name;
    if (m_titleBar) {
        m_titleBar->setProjectName(name);
    }
}

QString MainWindow::projectName() const
{
    return m_projectName;
}

void MainWindow::setupUI()
{
    m_centralWidget = new QWidget(this);
    setCentralWidget(m_centralWidget);
    
    m_mainLayout = new QVBoxLayout(m_centralWidget);
    m_mainLayout->setSpacing(0);
    m_mainLayout->setContentsMargins(0, 0, 0, 0);
    
    // Title Bar
    m_titleBar = new TitleBar(this);
    m_titleBar->setProjectName(m_projectName);
    m_mainLayout->addWidget(m_titleBar);
    
    // Workspace Stack
    m_workspaceStack = new QStackedWidget();
    m_workspaceStack->setObjectName("workspaceStack");
    
    // Create three workspace modes
    m_codeWorkspace = new Workspace(Workspace::Mode::CODE, this);
    m_designWorkspace = new Workspace(Workspace::Mode::DESIGN, this);
    m_addWorkspace = new Workspace(Workspace::Mode::ADD, this);
    
    m_workspaceStack->addWidget(m_codeWorkspace);
    m_workspaceStack->addWidget(m_designWorkspace);
    m_workspaceStack->addWidget(m_addWorkspace);
    
    m_mainLayout->addWidget(m_workspaceStack, 1);
    
    // Bottom Navigation
    m_bottomNav = new BottomNav(this);
    m_mainLayout->addWidget(m_bottomNav);
    
    // Connect bottom nav to mode switching
    connect(m_bottomNav, &BottomNav::modeSelected, this, &MainWindow::onModeSelected);
    
    // Set initial mode to CODE
    m_workspaceStack->setCurrentIndex(0);
}

void MainWindow::loadStyleSheet()
{
    QFile styleFile(":/styles/UYStyle.qss");
    if (styleFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QString styleSheet = QLatin1String(styleFile.readAll());
        setStyleSheet(styleSheet);
        styleFile.close();
    }
}

void MainWindow::onModeSelected(int mode)
{
    m_workspaceStack->setCurrentIndex(mode);
    emit modeChanged(mode);
}

void MainWindow::updateWorkspaceForMode(int mode)
{
    // This would update workspace content based on mode
    // For UI-only, the stacked widget handles visibility
}
