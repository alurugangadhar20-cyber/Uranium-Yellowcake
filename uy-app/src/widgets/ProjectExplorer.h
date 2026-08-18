#ifndef PROJECTEXPLORER_H
#define PROJECTEXPLORER_H

#include <QWidget>
#include <QTreeWidget>
#include <QLabel>

class ProjectExplorer : public QWidget
{
    Q_OBJECT
    
public:
    ProjectExplorer(QWidget* parent = nullptr);
    void setProjectName(const QString& name);
    
private:
    void setupUI();
    void populateTree();
    
    QLabel* headerLabel;
    QTreeWidget* treeWidget;
};

#endif // PROJECTEXPLORER_H
