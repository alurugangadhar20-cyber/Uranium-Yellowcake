#ifndef RECENTPROJECTSPANEL_H
#define RECENTPROJECTSPANEL_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QListWidget>
#include <QLabel>
#include "ProjectItem.h"

class RecentProjectsPanel : public QWidget
{
    Q_OBJECT

public:
    explicit RecentProjectsPanel(QWidget *parent = nullptr);
    
    void setProjects(const QList<ProjectItem::ProjectInfo> &projects);
    QList<ProjectItem::ProjectInfo> projects() const;
    void clearProjects();
    void showEmptyState(bool isFirstLaunch = false);
    void showNoResultsState();
    void showProjectsState();

signals:
    void projectSelected(const QString &path);
    void openProjectRequested(const QString &path);
    void searchTextChanged(const QString &text);

private slots:
    void onSearchTextChanged(const QString &text);
    void onProjectClicked(int index);
    void onProjectOpenClicked(const QString &path);
    void updateProjectSelection(int index);

private:
    void setupUI();
    void createProjectItems();
    void filterProjects(const QString &searchText);

    QVBoxLayout *m_layout;
    QLabel *m_titleLabel;
    QLineEdit *m_searchBox;
    QListWidget *m_projectListWidget;
    QLabel *m_emptyStateLabel;
    QLabel *m_firstLaunchLabel;
    QLabel *m_noResultsLabel;
    QWidget *m_emptyStateWidget;
    QWidget *m_noResultsWidget;
    
    QList<ProjectItem::ProjectInfo> m_projects;
    QList<ProjectItem::ProjectInfo> m_filteredProjects;
    int m_selectedIndex;
};

#endif // RECENTPROJECTSPANEL_H
