#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QString>

class TitleBar;
class BottomNav;
class Workspace;
class DockPanel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void setProjectName(const QString &name);
    QString projectName() const;

signals:
    void modeChanged(int mode); // 0=CODE, 1=DESIGN, 2=ADD

private slots:
    void onModeSelected(int mode);
    void updateWorkspaceForMode(int mode);

private:
    void setupUI();
    void loadStyleSheet();

    TitleBar *m_titleBar;
    BottomNav *m_bottomNav;
    QStackedWidget *m_workspaceStack;
    Workspace *m_codeWorkspace;
    Workspace *m_designWorkspace;
    Workspace *m_addWorkspace;
    
    QWidget *m_centralWidget;
    QVBoxLayout *m_mainLayout;
    
    QString m_projectName;
    
    // Dock panels
    QList<DockPanel*> m_panels;
};

#endif // MAINWINDOW_H
