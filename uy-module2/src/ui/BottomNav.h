#ifndef BOTTOMNAV_H
#define BOTTOMNAV_H

#include <QWidget>

class QPushButton;
class QButtonGroup;

class BottomNav : public QWidget
{
    Q_OBJECT

public:
    explicit BottomNav(QWidget *parent = nullptr);
    
    int currentMode() const;
    void setMode(int mode);

signals:
    void modeSelected(int mode); // 0=CODE, 1=DESIGN, 2=ADD

private slots:
    void onButtonClicked();

private:
    void setupUI();
    void updateButtonStyles();
    
    QPushButton *m_codeButton;
    QPushButton *m_designButton;
    QPushButton *m_addButton;
    QButtonGroup *m_modeGroup;
    
    int m_currentMode;
};

#endif // BOTTOMNAV_H
