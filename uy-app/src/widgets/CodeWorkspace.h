#ifndef CODEWORKSPACE_H
#define CODEWORKSPACE_H

#include <QWidget>

class ProjectExplorer;
class CodeEditor;
class PropertiesPanel;
class QTabWidget;

class CodeWorkspace : public QWidget
{
    Q_OBJECT
    
public:
    CodeWorkspace(QWidget* parent = nullptr);
    void setProjectName(const QString& name);
    
private:
    void setupUI();
    
    QWidget* leftPanel;
    QWidget* centerPanel;
    QWidget* rightPanel;
    QWidget* bottomPanel;
    
    ProjectExplorer* explorer;
    CodeEditor* editor;
    PropertiesPanel* properties;
    QTabWidget* bottomTabs;
};

#endif // CODEWORKSPACE_H
