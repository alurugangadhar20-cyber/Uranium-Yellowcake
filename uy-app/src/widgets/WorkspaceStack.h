#ifndef WORKSPACESTACK_H
#define WORKSPACESTACK_H

#include <QWidget>
#include <QStackedWidget>
#include <QVBoxLayout>

class CodeWorkspace;
class DesignWorkspace;
class AddWorkspace;

class WorkspaceStack : public QWidget
{
    Q_OBJECT
    
public:
    enum Mode { Code, Design, Add };
    Q_ENUM(Mode)
    
    WorkspaceStack(QWidget* parent = nullptr);
    void setCurrentMode(Mode mode);
    void loadProject(const QString& projectName);
    
private:
    void setupUI();
    
    QStackedWidget* stack;
    CodeWorkspace* codeWorkspace;
    DesignWorkspace* designWorkspace;
    AddWorkspace* addWorkspace;
};

#endif // WORKSPACESTACK_H
