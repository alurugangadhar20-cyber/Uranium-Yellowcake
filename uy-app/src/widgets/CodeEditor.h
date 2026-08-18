#ifndef CODEEDITOR_H
#define CODEEDITOR_H

#include <QWidget>

class CodeEditor : public QWidget
{
    Q_OBJECT
    
public:
    CodeEditor(QWidget* parent = nullptr);
    
private:
    void setupUI();
};

#endif // CODEEDITOR_H
