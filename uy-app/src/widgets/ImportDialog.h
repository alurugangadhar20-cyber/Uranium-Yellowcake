#ifndef IMPORTDIALOG_H
#define IMPORTDIALOG_H

#include <QDialog>

class ImportDialog : public QDialog
{
    Q_OBJECT
    
public:
    ImportDialog(QWidget* parent = nullptr);
    
private:
    void setupUI();
};

#endif // IMPORTDIALOG_H
