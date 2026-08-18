#include "ui/MainWindow.h"
#include "ui/TitleBar.h"
#include "ui/StartupScreen.h"
#include "ui/BottomNav.h"
#include "widgets/WorkspaceStack.h"
#include "core/AppContext.h"
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent)
{
    setWindowFlags(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setMinimumSize(1440, 900);
    
    appContext = AppContext::instance();
    
    setupUI();
    setupConnections();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    
    // Title bar
    titleBar = new TitleBar(this);
    mainLayout->addWidget(titleBar);
    
    // Content stack
    contentStack = new QStackedWidget();
    
    startupScreen = new StartupScreen();
    workspaceStack = new WorkspaceStack();
    
    contentStack->addWidget(startupScreen);
    contentStack->addWidget(workspaceStack);
    
    mainLayout->addWidget(contentStack, 1);
    
    // Bottom navigation
    bottomNav = new BottomNav();
    mainLayout->addWidget(bottomNav);
    
    // Start with startup screen
    contentStack->setCurrentIndex(0);
    bottomNav->setVisible(false);
}

void MainWindow::setupConnections()
{
    connect(startupScreen, &StartupScreen::projectOpened, this, &MainWindow::openProject);
    connect(bottomNav, &BottomNav::codeSelected, this, &MainWindow::switchToCode);
    connect(bottomNav, &BottomNav::designSelected, this, &MainWindow::switchToDesign);
    connect(bottomNav, &BottomNav::addSelected, this, &MainWindow::switchToAdd);
}

void MainWindow::showStartupScreen()
{
    contentStack->setCurrentIndex(0);
    bottomNav->setVisible(false);
    titleBar->setProjectName("");
}

void MainWindow::openProject(const QString& projectName)
{
    appContext->setCurrentProject(projectName);
    titleBar->setProjectName(projectName);
    workspaceStack->loadProject(projectName);
    contentStack->setCurrentIndex(1);
    bottomNav->setVisible(true);
    bottomNav->setActiveMode(BottomNav::Code);
}

void MainWindow::switchToCode()
{
    workspaceStack->setCurrentMode(WorkspaceStack::Code);
}

void MainWindow::switchToDesign()
{
    workspaceStack->setCurrentMode(WorkspaceStack::Design);
}

void MainWindow::switchToAdd()
{
    workspaceStack->setCurrentMode(WorkspaceStack::Add);
}
