#ifndef CATEGORYGRID_H
#define CATEGORYGRID_H

#include <QWidget>
#include <QScrollArea>

#include <QGridLayout>
class CategoryGrid : public QWidget
{
    Q_OBJECT
    
public:
    CategoryGrid(QWidget* parent = nullptr);
    void filterCategories(const QString& searchText);
    
private:
    void setupUI();
    void addCategory(const QString& name, const QString& icon, const QStringList& items);
    
    QScrollArea* scrollArea;
    QWidget* contentWidget;
    QGridLayout* gridLayout;
};

#endif // CATEGORYGRID_H
