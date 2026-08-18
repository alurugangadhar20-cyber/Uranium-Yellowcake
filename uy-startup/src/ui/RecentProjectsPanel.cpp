#include "RecentProjectsPanel.h"
#include <QScrollArea>

RecentProjectsPanel::RecentProjectsPanel(QWidget *parent)
    : QWidget(parent)
    , m_selectedIndex(-1)
{
    setObjectName("RecentProjectsPanel");
    setupUI();
}

void RecentProjectsPanel::setupUI()
{
    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0);
    
    // Title
    m_titleLabel = new QLabel("Recent Projects", this);
    m_titleLabel->setObjectName("recentProjectsTitle");
    m_layout->addWidget(m_titleLabel);
    
    // Search box
    m_searchBox = new QLineEdit(this);
    m_searchBox->setObjectName("searchBox");
    m_searchBox->setPlaceholderText("Search projects...");
    m_searchBox->setFixedHeight(40);
    m_layout->addWidget(m_searchBox);
    
    // Project list widget (using QListWidget to host custom widgets)
    m_projectListWidget = new QListWidget(this);
    m_projectListWidget->setObjectName("projectListWidget");
    m_projectListWidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_projectListWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    m_layout->addWidget(m_projectListWidget, 1);
    
    // Empty state widget
    m_emptyStateWidget = new QWidget(this);
    QVBoxLayout *emptyLayout = new QVBoxLayout(m_emptyStateWidget);
    emptyLayout->setAlignment(Qt::AlignCenter);
    
    m_emptyStateLabel = new QLabel("No recent projects", m_emptyStateWidget);
    m_emptyStateLabel->setObjectName("emptyStateLabel");
    m_emptyStateLabel->setAlignment(Qt::AlignCenter);
    
    m_firstLaunchLabel = new QLabel("Create your first UY project", m_emptyStateWidget);
    m_firstLaunchLabel->setObjectName("firstLaunchLabel");
    m_firstLaunchLabel->setAlignment(Qt::AlignCenter);
    
    emptyLayout->addWidget(m_emptyStateLabel);
    emptyLayout->addWidget(m_firstLaunchLabel);
    
    m_emptyStateWidget->setVisible(false);
    m_layout->addWidget(m_emptyStateWidget);
    
    // No results widget
    m_noResultsWidget = new QWidget(this);
    QVBoxLayout *noResultsLayout = new QVBoxLayout(m_noResultsWidget);
    noResultsLayout->setAlignment(Qt::AlignCenter);
    
    m_noResultsLabel = new QLabel("No projects found\n\nTry another search.", m_noResultsWidget);
    m_noResultsLabel->setObjectName("noResultsLabel");
    m_noResultsLabel->setAlignment(Qt::AlignCenter);
    
    noResultsLayout->addWidget(m_noResultsLabel);
    
    m_noResultsWidget->setVisible(false);
    m_layout->addWidget(m_noResultsWidget);
    
    // Connections
    connect(m_searchBox, &QLineEdit::textChanged, this, &RecentProjectsPanel::onSearchTextChanged);
    connect(m_projectListWidget, &QListWidget::currentRowChanged, this, &RecentProjectsPanel::updateProjectSelection);
}

void RecentProjectsPanel::setProjects(const QList<ProjectItem::ProjectInfo> &projects)
{
    m_projects = projects;
    m_filteredProjects = projects;
    createProjectItems();
    showProjectsState();
}

QList<ProjectItem::ProjectInfo> RecentProjectsPanel::projects() const
{
    return m_projects;
}

void RecentProjectsPanel::clearProjects()
{
    m_projects.clear();
    m_filteredProjects.clear();
    m_projectListWidget->clear();
}

void RecentProjectsPanel::showEmptyState(bool isFirstLaunch)
{
    m_projectListWidget->setVisible(false);
    m_noResultsWidget->setVisible(false);
    m_emptyStateWidget->setVisible(true);
    m_firstLaunchLabel->setVisible(isFirstLaunch);
    
    if (isFirstLaunch) {
        m_emptyStateLabel->setText("No recent projects");
    } else {
        m_emptyStateLabel->setText("No recent projects");
    }
}

void RecentProjectsPanel::showNoResultsState()
{
    m_projectListWidget->setVisible(false);
    m_emptyStateWidget->setVisible(false);
    m_noResultsWidget->setVisible(true);
}

void RecentProjectsPanel::showProjectsState()
{
    m_projectListWidget->setVisible(true);
    m_emptyStateWidget->setVisible(false);
    m_noResultsWidget->setVisible(false);
}

void RecentProjectsPanel::createProjectItems()
{
    m_projectListWidget->clear();
    
    for (int i = 0; i < m_filteredProjects.size(); ++i) {
        const auto &info = m_filteredProjects[i];
        
        // Create a container widget for the project item
        QWidget *itemWidget = new QWidget();
        QHBoxLayout *itemLayout = new QHBoxLayout(itemWidget);
        itemLayout->setContentsMargins(16, 12, 16, 12);
        itemLayout->setSpacing(16);
        
        // Icon
        QLabel *iconLabel = new QLabel("◇");
        iconLabel->setStyleSheet("color: #FFD700; font-size: 18px;");
        iconLabel->setFixedWidth(24);
        
        // Info layout
        QVBoxLayout *infoLayout = new QVBoxLayout();
        infoLayout->setSpacing(4);
        
        QLabel *nameLabel = new QLabel(info.name);
        nameLabel->setObjectName("projectNameLabel");
        
        QLabel *pathLabel = new QLabel(info.path);
        pathLabel->setObjectName("projectPathLabel");
        
        QHBoxLayout *metaLayout = new QHBoxLayout();
        metaLayout->setSpacing(8);
        
        QLabel *typeLabel = new QLabel(info.type);
        typeLabel->setObjectName("projectTypeLabel");
        
        QLabel *lastOpenedLabel = new QLabel(info.lastOpened);
        lastOpenedLabel->setObjectName("lastOpenedLabel");
        
        metaLayout->addWidget(typeLabel);
        metaLayout->addStretch();
        metaLayout->addWidget(lastOpenedLabel);
        
        infoLayout->addWidget(nameLabel);
        infoLayout->addWidget(pathLabel);
        infoLayout->addLayout(metaLayout);
        
        // Open button
        QPushButton *openButton = new QPushButton("Open");
        openButton->setObjectName("openButton");
        openButton->setVisible(false);
        openButton->setFixedWidth(70);
        
        itemLayout->addWidget(iconLabel);
        itemLayout->addLayout(infoLayout, 1);
        itemLayout->addWidget(openButton);
        
        // Store index in widget property
        itemWidget->setProperty("itemIndex", i);
        
        // Connect open button
        connect(openButton, &QPushButton::clicked, [this, info]() {
            emit openProjectRequested(info.path);
        });
        
        // Create list item
        QListWidgetItem *listItem = new QListWidgetItem(m_projectListWidget);
        listItem->setSizeHint(itemWidget->sizeHint());
        m_projectListWidget->addItem(listItem);
        m_projectListWidget->setItemWidget(listItem, itemWidget);
    }
}

void RecentProjectsPanel::filterProjects(const QString &searchText)
{
    m_filteredProjects.clear();
    
    if (searchText.isEmpty()) {
        m_filteredProjects = m_projects;
    } else {
        for (const auto &project : m_projects) {
            if (project.name.contains(searchText, Qt::CaseInsensitive) ||
                project.path.contains(searchText, Qt::CaseInsensitive) ||
                project.type.contains(searchText, Qt::CaseInsensitive)) {
                m_filteredProjects.append(project);
            }
        }
    }
    
    if (m_filteredProjects.isEmpty()) {
        showNoResultsState();
    } else {
        createProjectItems();
        showProjectsState();
    }
    
    emit searchTextChanged(searchText);
}

void RecentProjectsPanel::onSearchTextChanged(const QString &text)
{
    filterProjects(text);
}

void RecentProjectsPanel::onProjectClicked(int index)
{
    if (index >= 0 && index < m_filteredProjects.size()) {
        emit projectSelected(m_filteredProjects[index].path);
    }
}

void RecentProjectsPanel::onProjectOpenClicked(const QString &path)
{
    emit openProjectRequested(path);
}

void RecentProjectsPanel::updateProjectSelection(int index)
{
    m_selectedIndex = index;
    
    // Update all items to hide/show open button based on selection
    for (int i = 0; i < m_projectListWidget->count(); ++i) {
        QWidget *itemWidget = m_projectListWidget->itemWidget(m_projectListWidget->item(i));
        if (itemWidget) {
            QPushButton *openBtn = itemWidget->findChild<QPushButton*>("openButton");
            QLabel *iconLbl = itemWidget->findChild<QLabel*>();
            
            if (openBtn && iconLbl) {
                if (i == index) {
                    openBtn->setVisible(true);
                    itemWidget->setStyleSheet("#ProjectItem { background-color: #252525; border: 1px solid #FFD700; border-radius: 6px; }");
                    iconLbl->setStyleSheet("color: #FFD700; font-size: 18px; font-weight: bold;");
                } else {
                    openBtn->setVisible(false);
                    itemWidget->setStyleSheet("#ProjectItem { background-color: transparent; border: 1px solid transparent; border-radius: 6px; }");
                    iconLbl->setStyleSheet("color: #FFD700; font-size: 18px;");
                }
            }
        }
    }
    
    if (index >= 0 && index < m_filteredProjects.size()) {
        emit projectSelected(m_filteredProjects[index].path);
    }
}
