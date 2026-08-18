#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QVBoxLayout>

class TitleBar;
class StartupScreen;
class BottomNav;
class WorkspaceStack;
class AppContext;

class MainWindow : public QMainWindow
{
    Q_OBJECT
    
public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();
    
private slots:
    void showStartupScreen();
    void openProject(const QString& projectName);
    void switchToCode();
    void switchToDesign();
    void switchToAdd();
    
private:
    void setupUI();
    void setupConnections();
    
    QWidget* centralWidget;
    QVBoxLayout* mainLayout;
    TitleBar* titleBar;
    QStackedWidget* contentStack;
    StartupScreen* startupScreen;
    WorkspaceStack* workspaceStack;
    BottomNav* bottomNav;
    AppContext* appContext;
};

#endif // MAINWINDOW_H
