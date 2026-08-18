#ifndef PROPERTIESPANEL_H
#define PROPERTIESPANEL_H

#include <QWidget>

class PropertiesPanel : public QWidget
{
    Q_OBJECT
    
public:
    PropertiesPanel(QWidget* parent = nullptr);
    
private:
    void setupUI();
};

#endif // PROPERTIESPANEL_H
