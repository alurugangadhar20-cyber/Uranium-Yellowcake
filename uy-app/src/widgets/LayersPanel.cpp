#include "widgets/LayersPanel.h"
#include <QVBoxLayout>

LayersPanel::LayersPanel(QWidget* parent) : QWidget(parent)
{
    setFixedWidth(280);
    setupUI();
    populateTree();
}

void LayersPanel::setupUI()
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(8);
    
    headerLabel = new QLabel("LAYERS");
    headerLabel->setObjectName("panelHeader");
    layout->addWidget(headerLabel);
    
    treeWidget = new QTreeWidget();
    treeWidget->setObjectName("layersTree");
    treeWidget->setHeaderHidden(true);
    treeWidget->setIndentation(16);
    layout->addWidget(treeWidget, 1);
}

void LayersPanel::populateTree()
{
    treeWidget->clear();
    
    QTreeWidgetItem* login = new QTreeWidgetItem(treeWidget);
    login->setText(0, "Login");
    login->setExpanded(true);
    
    new QTreeWidgetItem(login, QStringList() << "Logo");
    new QTreeWidgetItem(login, QStringList() << "Email Input");
    new QTreeWidgetItem(login, QStringList() << "Password Input");
    new QTreeWidgetItem(login, QStringList() << "Login Button");
    
    QTreeWidgetItem* components = new QTreeWidgetItem(treeWidget);
    components->setText(0, "Components");
    new QTreeWidgetItem(components, QStringList() << "Button");
    new QTreeWidgetItem(components, QStringList() << "Input");
}
