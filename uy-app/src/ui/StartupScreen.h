#ifndef STARTUPSCREEN_H
#define STARTUPSCREEN_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QListWidget>
#include <QLineEdit>

class StartupScreen : public QWidget
{
    Q_OBJECT
    
public:
    StartupScreen(QWidget* parent = nullptr);
    
signals:
    void projectOpened(const QString& projectName);
    void newProjectRequested();
    void openProjectRequested();
    void openFolderRequested();
    void importProjectRequested();
    
private slots:
    void onNewProject();
    void onOpenProject();
    void onOpenFolder();
    void onImportProject();
    void onProjectDoubleClicked(QListWidgetItem* item);
    void onSearchTextChanged(const QString& text);
    
private:
    void setupUI();
    void setupConnections();
    void loadRecentProjects();
    void updateFirstLaunchState();
    
    QLabel* logoLabel;
    QLabel* titleLabel;
    QLabel* subtitleLabel;
    
    QPushButton* newProjectBtn;
    QPushButton* openProjectBtn;
    QPushButton* openFolderBtn;
    QPushButton* importProjectBtn;
    
    QLabel* recentLabel;
    QLineEdit* searchBox;
    QListWidget* projectList;
    
    QPushButton* settingsBtn;
    
    bool isFirstLaunch;
};

#endif // STARTUPSCREEN_H
