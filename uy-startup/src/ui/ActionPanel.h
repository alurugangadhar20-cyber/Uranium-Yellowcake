#ifndef ACTIONPANEL_H
#define ACTIONPANEL_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>

class ActionPanel : public QWidget
{
    Q_OBJECT

public:
    explicit ActionPanel(QWidget *parent = nullptr);

signals:
    void newProjectClicked();
    void openProjectClicked();
    void openFolderClicked();
    void importProjectClicked();

private slots:
    void onNewProjectClicked();
    void onOpenProjectClicked();
    void onOpenFolderClicked();
    void onImportProjectClicked();

private:
    void setupUI();
    void setupConnections();
    QPushButton* createPrimaryButton(const QString &text);
    QPushButton* createSecondaryButton(const QString &text);

    QVBoxLayout *m_layout;
    QHBoxLayout *m_primaryActionsLayout;
    QHBoxLayout *m_secondaryActionsLayout;
    
    QPushButton *m_newProjectButton;
    QPushButton *m_openProjectButton;
    QPushButton *m_openFolderButton;
    QPushButton *m_importProjectButton;
};

#endif // ACTIONPANEL_H
