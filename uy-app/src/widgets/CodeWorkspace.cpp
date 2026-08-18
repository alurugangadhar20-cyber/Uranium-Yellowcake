#include "widgets/CodeWorkspace.h"
#include "widgets/ProjectExplorer.h"
#include "widgets/CodeEditor.h"
#include "widgets/PropertiesPanel.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSplitter>
#include <QTabWidget>
#include <QLabel>

CodeWorkspace::CodeWorkspace(QWidget* parent) : QWidget(parent)
{
    setupUI();
}

void CodeWorkspace::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    
    // Main horizontal splitter
    QSplitter* hSplitter = new QSplitter(Qt::Horizontal);
    hSplitter->setObjectName("workspaceSplitter");
    
    // Left panel - Project Explorer
    explorer = new ProjectExplorer();
    hSplitter->addWidget(explorer);
    
    // Center panel - Code Editor
    editor = new CodeEditor();
    hSplitter->addWidget(editor);
    
    // Right panel - Properties
    properties = new PropertiesPanel();
    hSplitter->addWidget(properties);
    
    hSplitter->setStretchFactor(0, 0);
    hSplitter->setStretchFactor(1, 1);
    hSplitter->setStretchFactor(2, 0);
    hSplitter->setSizes(QList<int>() << 250 << 800 << 300);
    
    mainLayout->addWidget(hSplitter, 1);
    
    // Bottom panel - Terminal, Output, Problems
    bottomTabs = new QTabWidget();
    bottomTabs->setObjectName("bottomTabs");
    bottomTabs->setFixedHeight(200);
    bottomTabs->setTabPosition(QTabWidget::North);
    
    QLabel* terminalLabel = new QLabel("Terminal content placeholder");
    QLabel* outputLabel = new QLabel("Output content placeholder");
    QLabel* problemsLabel = new QLabel("Problems content placeholder");
    QLabel* debugLabel = new QLabel("Debug Console content placeholder");
    
    bottomTabs->addTab(terminalLabel, "TERMINAL");
    bottomTabs->addTab(outputLabel, "OUTPUT");
    bottomTabs->addTab(problemsLabel, "PROBLEMS");
    bottomTabs->addTab(debugLabel, "DEBUG CONSOLE");
    
    mainLayout->addWidget(bottomTabs);
}

void CodeWorkspace::setProjectName(const QString& name)
{
    explorer->setProjectName(name);
}
