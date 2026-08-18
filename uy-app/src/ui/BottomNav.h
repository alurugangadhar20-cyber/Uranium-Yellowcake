#ifndef BOTTOMNAV_H
#define BOTTOMNAV_H

#include <QWidget>
#include <QPushButton>

class BottomNav : public QWidget
{
    Q_OBJECT
    
public:
    enum Mode { Code, Design, Add };
    Q_ENUM(Mode)
    
    BottomNav(QWidget* parent = nullptr);
    void setActiveMode(Mode mode);
    Mode currentMode() const { return activeMode; }
    
signals:
    void codeSelected();
    void designSelected();
    void addSelected();
    
private slots:
    void onCodeClicked();
    void onDesignClicked();
    void onAddClicked();
    
private:
    void setupUI();
    void updateButtonStates();
    
    QPushButton* codeBtn;
    QPushButton* designBtn;
    QPushButton* addBtn;
    Mode activeMode;
};

#endif // BOTTOMNAV_H
