#ifndef APPCONTEXT_H
#define APPCONTEXT_H

#include <QObject>
#include <QString>
#include <QList>

struct ProjectInfo {
    QString name;
    QString path;
    QString lastOpened;
    QString type;
};

class AppContext : public QObject
{
    Q_OBJECT
    
public:
    static AppContext* instance();
    
    bool hasProjects() const { return !recentProjects.isEmpty(); }
    QList<ProjectInfo> getRecentProjects() const { return recentProjects; }
    void addProject(const ProjectInfo& project);
    void clearProjects();
    
    QString getCurrentProject() const { return currentProject; }
    void setCurrentProject(const QString& project) { currentProject = project; }
    
private:
    AppContext(QObject* parent = nullptr);
    static AppContext* s_instance;
    
    QList<ProjectInfo> recentProjects;
    QString currentProject;
};

#endif // APPCONTEXT_H
