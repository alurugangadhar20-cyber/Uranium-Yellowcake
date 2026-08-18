#ifndef STARTUPWINDOW_H
#define STARTUPWINDOW_H

#include <QMainWindow>
#include <QVBoxLayout>
#include "TitleBar.h"
#include "BrandHeader.h"
#include "ActionPanel.h"
#include "RecentProjectsPanel.h"

class StartupWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit StartupWindow(QWidget *parent = nullptr);
    ~StartupWindow();
    
    void loadStyleSheet();
    void setupMockData();
    void showFirstLaunchState();
    void showRecentProjectsState();

private slots:
    void onNewProjectClicked();
    void onOpenProjectClicked();
    void onOpenFolderClicked();
    void onImportProjectClicked();
    void onProjectSelected(const QString &path);
    void onOpenProjectRequested(const QString &path);

private:
    void setupUI();
    void setupConnections();
    void applyFramelessWindow();

    QWidget *m_centralWidget;
    QVBoxLayout *m_mainLayout;
    
    TitleBar *m_titleBar;
    BrandHeader *m_brandHeader;
    ActionPanel *m_actionPanel;
    RecentProjectsPanel *m_recentProjectsPanel;
    
    bool m_isFirstLaunch;
};

#endif // STARTUPWINDOW_H
