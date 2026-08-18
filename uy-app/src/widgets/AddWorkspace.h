#ifndef ADDWORKSPACE_H
#define ADDWORKSPACE_H

#include <QWidget>
#include <QLineEdit>
#include <QLabel>

class CategoryGrid;
class SearchBox;

class AddWorkspace : public QWidget
{
    Q_OBJECT
    
public:
    AddWorkspace(QWidget* parent = nullptr);
    void setProjectName(const QString& name);
    
private slots:
    void onSearchTextChanged(const QString& text);
    
private:
    void setupUI();
    
    QLabel* headerLabel;
    QLabel* subHeaderLabel;
    SearchBox* searchBox;
    CategoryGrid* categoryGrid;
};

#endif // ADDWORKSPACE_H
