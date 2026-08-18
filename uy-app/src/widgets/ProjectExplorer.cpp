#include "widgets/ProjectExplorer.h"
#include <QVBoxLayout>
#include <QHeaderView>

ProjectExplorer::ProjectExplorer(QWidget* parent) : QWidget(parent)
{
    setFixedWidth(250);
    setupUI();
    populateTree();
}

void ProjectExplorer::setupUI()
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(8);
    
    headerLabel = new QLabel("PROJECT");
    headerLabel->setObjectName("panelHeader");
    layout->addWidget(headerLabel);
    
    treeWidget = new QTreeWidget();
    treeWidget->setObjectName("projectTree");
    treeWidget->setHeaderHidden(true);
    treeWidget->setIndentation(16);
    layout->addWidget(treeWidget, 1);
}

void ProjectExplorer::populateTree()
{
    treeWidget->clear();
    
    QTreeWidgetItem* root = new QTreeWidgetItem(treeWidget);
    root->setText(0, "MyProject");
    root->setExpanded(true);
    
    QTreeWidgetItem* src = new QTreeWidgetItem(root);
    src->setText(0, "src");
    src->setExpanded(true);
    
    new QTreeWidgetItem(src, QStringList() << "main.cpp");
    new QTreeWidgetItem(src, QStringList() << "App.cpp");
    new QTreeWidgetItem(src, QStringList() << "Login.cpp");
    
    QTreeWidgetItem* components = new QTreeWidgetItem(src);
    components->setText(0, "components");
    new QTreeWidgetItem(components, QStringList() << "Button.cpp");
    new QTreeWidgetItem(components, QStringList() << "Button.h");
    
    QTreeWidgetItem* assets = new QTreeWidgetItem(root);
    assets->setText(0, "assets");
    
    new QTreeWidgetItem(root, QStringList() << "CMakeLists.txt");
    new QTreeWidgetItem(root, QStringList() << "README.md");
}

void ProjectExplorer::setProjectName(const QString& name)
{
    if (treeWidget->topLevelItemCount() > 0) {
        treeWidget->topLevelItem(0)->setText(0, name);
    }
}
