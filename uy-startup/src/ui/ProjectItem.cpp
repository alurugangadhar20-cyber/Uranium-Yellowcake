#include "ProjectItem.h"
#include <QMouseEvent>

ProjectItem::ProjectItem(const ProjectInfo &info, QWidget *parent)
    : QWidget(parent)
    , m_projectInfo(info)
    , m_selected(false)
{
    setObjectName("ProjectItem");
    setupUI();
    updateAppearance();
}

void ProjectItem::setupUI()
{
    m_mainLayout = new QHBoxLayout(this);
    m_mainLayout->setContentsMargins(16, 12, 16, 12);
    m_mainLayout->setSpacing(16);
    
    // Icon (diamond symbol)
    m_iconLabel = new QLabel("◇", this);
    m_iconLabel->setStyleSheet("color: #FFD700; font-size: 18px;");
    m_iconLabel->setFixedWidth(24);
    
    // Info layout (name, path, type)
    m_infoLayout = new QVBoxLayout();
    m_infoLayout->setSpacing(4);
    
    m_nameLabel = new QLabel(m_projectInfo.name, this);
    m_nameLabel->setObjectName("projectNameLabel");
    
    m_pathLabel = new QLabel(m_projectInfo.path, this);
    m_pathLabel->setObjectName("projectPathLabel");
    
    QHBoxLayout *m_metaLayout = new QHBoxLayout();
    m_metaLayout->setSpacing(8);
    
    m_typeLabel = new QLabel(m_projectInfo.type, this);
    m_typeLabel->setObjectName("projectTypeLabel");
    
    m_lastOpenedLabel = new QLabel(m_projectInfo.lastOpened, this);
    m_lastOpenedLabel->setObjectName("lastOpenedLabel");
    
    m_metaLayout->addWidget(m_typeLabel);
    m_metaLayout->addStretch();
    m_metaLayout->addWidget(m_lastOpenedLabel);
    
    m_infoLayout->addWidget(m_nameLabel);
    m_infoLayout->addWidget(m_pathLabel);
    m_infoLayout->addLayout(m_metaLayout);
    
    // Open button (hidden by default, shown on selection)
    m_openButton = new QPushButton("Open", this);
    m_openButton->setObjectName("openButton");
    m_openButton->setVisible(false);
    m_openButton->setFixedWidth(70);
    
    m_mainLayout->addWidget(m_iconLabel);
    m_mainLayout->addLayout(m_infoLayout, 1);
    m_mainLayout->addWidget(m_openButton);
    
    connect(m_openButton, &QPushButton::clicked, this, &ProjectItem::onOpenClicked);
}

void ProjectItem::updateAppearance()
{
    m_openButton->setVisible(m_selected);
    
    if (m_selected) {
        setStyleSheet("#ProjectItem { background-color: #252525; border: 1px solid #FFD700; border-radius: 6px; }");
        m_iconLabel->setStyleSheet("color: #FFD700; font-size: 18px; font-weight: bold;");
    } else {
        setStyleSheet("#ProjectItem { background-color: transparent; border: 1px solid transparent; border-radius: 6px; }");
        m_iconLabel->setStyleSheet("color: #FFD700; font-size: 18px;");
    }
}

void ProjectItem::setProjectInfo(const ProjectInfo &info)
{
    m_projectInfo = info;
    m_nameLabel->setText(info.name);
    m_pathLabel->setText(info.path);
    m_typeLabel->setText(info.type);
    m_lastOpenedLabel->setText(info.lastOpened);
}

ProjectItem::ProjectInfo ProjectItem::projectInfo() const
{
    return m_projectInfo;
}

void ProjectItem::setSelected(bool selected)
{
    m_selected = selected;
    updateAppearance();
}

bool ProjectItem::isSelected() const
{
    return m_selected;
}

void ProjectItem::onOpenClicked()
{
    emit openClicked(m_projectInfo.path);
}

void ProjectItem::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        emit clicked();
    }
    QWidget::mousePressEvent(event);
}

void ProjectItem::enterEvent(QEnterEvent *event)
{
    if (!m_selected) {
        setStyleSheet("#ProjectItem { background-color: #2A2A2A; border: 1px solid #404040; border-radius: 6px; }");
    }
    QWidget::enterEvent(event);
}

void ProjectItem::leaveEvent(QEvent *event)
{
    if (!m_selected) {
        setStyleSheet("#ProjectItem { background-color: transparent; border: 1px solid transparent; border-radius: 6px; }");
    }
    QWidget::leaveEvent(event);
}
