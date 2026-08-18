#ifndef SEARCHBOX_H
#define SEARCHBOX_H

#include <QWidget>
#include <QLineEdit>

class SearchBox : public QLineEdit
{
    Q_OBJECT
    
public:
    SearchBox(QWidget* parent = nullptr);
    
protected:
    void paintEvent(QPaintEvent* event) override;
};

#endif // SEARCHBOX_H
