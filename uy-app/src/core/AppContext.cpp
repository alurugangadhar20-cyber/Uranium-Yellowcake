#include "core/AppContext.h"

AppContext* AppContext::s_instance = nullptr;

AppContext::AppContext(QObject* parent) : QObject(parent)
{
    // Initialize with mock data for demonstration
    recentProjects << ProjectInfo{"My Application", "C:\\Projects\\MyApplication", "2 hours ago", "Desktop App"};
    recentProjects << ProjectInfo{"Web Dashboard", "D:\\Development\\Dashboard", "Yesterday", "Web App"};
    recentProjects << ProjectInfo{"Mobile App", "C:\\UY\\Projects\\MobileApp", "Aug 15", "Mobile App"};
    recentProjects << ProjectInfo{"API Service", "C:\\Projects\\APIService", "3 days ago", "Backend"};
    recentProjects << ProjectInfo{"Test Project", "D:\\Tests\\TestProject", "Last week", "Test Suite"};
}

AppContext* AppContext::instance()
{
    if (!s_instance) {
        s_instance = new AppContext();
    }
    return s_instance;
}

void AppContext::addProject(const ProjectInfo& project)
{
    // Add to beginning of list
    recentProjects.prepend(project);
    // Keep only last 10 projects
    if (recentProjects.size() > 10) {
        recentProjects.removeLast();
    }
}

void AppContext::clearProjects()
{
    recentProjects.clear();
}
