#ifndef LAYERSPANEL_H
#define LAYERSPANEL_H

#include <QWidget>
#include <QTreeWidget>
#include <QLabel>

class LayersPanel : public QWidget
{
    Q_OBJECT
    
public:
    LayersPanel(QWidget* parent = nullptr);
    
private:
    void setupUI();
    void populateTree();
    
    QLabel* headerLabel;
    QTreeWidget* treeWidget;
};

#endif // LAYERSPANEL_H
