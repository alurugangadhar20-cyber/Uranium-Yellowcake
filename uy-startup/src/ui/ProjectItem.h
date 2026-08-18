#ifndef PROJECTITEM_H
#define PROJECTITEM_H

#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

class ProjectItem : public QWidget
{
    Q_OBJECT

public:
    struct ProjectInfo {
        QString name;
        QString path;
        QString type;
        QString lastOpened;
    };
    
    explicit ProjectItem(const ProjectInfo &info, QWidget *parent = nullptr);
    
    void setProjectInfo(const ProjectInfo &info);
    ProjectInfo projectInfo() const;
    void setSelected(bool selected);
    bool isSelected() const;

signals:
    void clicked();
    void openClicked(const QString &path);

private slots:
    void onOpenClicked();

private:
    void setupUI();
    void updateAppearance();

    QHBoxLayout *m_mainLayout;
    QVBoxLayout *m_infoLayout;
    
    QLabel *m_iconLabel;
    QLabel *m_nameLabel;
    QLabel *m_pathLabel;
    QLabel *m_typeLabel;
    QLabel *m_lastOpenedLabel;
    QPushButton *m_openButton;
    
    ProjectInfo m_projectInfo;
    bool m_selected;
};

#endif // PROJECTITEM_H
