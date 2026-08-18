#include "widgets/WorkspaceStack.h"
#include "widgets/CodeWorkspace.h"
#include "widgets/DesignWorkspace.h"
#include "widgets/AddWorkspace.h"

WorkspaceStack::WorkspaceStack(QWidget* parent) : QWidget(parent)
{
    setupUI();
}

void WorkspaceStack::setupUI()
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    
    stack = new QStackedWidget();
    
    codeWorkspace = new CodeWorkspace();
    designWorkspace = new DesignWorkspace();
    addWorkspace = new AddWorkspace();
    
    stack->addWidget(codeWorkspace);
    stack->addWidget(designWorkspace);
    stack->addWidget(addWorkspace);
    
    layout->addWidget(stack);
}

void WorkspaceStack::setCurrentMode(Mode mode)
{
    switch (mode) {
        case Code:
            stack->setCurrentIndex(0);
            break;
        case Design:
            stack->setCurrentIndex(1);
            break;
        case Add:
            stack->setCurrentIndex(2);
            break;
    }
}

void WorkspaceStack::loadProject(const QString& projectName)
{
    codeWorkspace->setProjectName(projectName);
    designWorkspace->setProjectName(projectName);
    addWorkspace->setProjectName(projectName);
}
