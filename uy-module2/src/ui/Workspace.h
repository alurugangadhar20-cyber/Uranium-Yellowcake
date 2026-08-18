#ifndef WORKSPACE_H
#define WORKSPACE_H

#include <QWidget>

class DockPanel;
class QSplitter;
class QTabWidget;

class Workspace : public QWidget
{
    Q_OBJECT

public:
    enum class Mode {
        CODE = 0,
        DESIGN = 1,
        ADD = 2
    };
    
    explicit Workspace(Mode mode, QWidget *parent = nullptr);
    
    Mode currentMode() const;
    void setMode(Mode mode);

signals:
    void panelCollapsed(const QString &panelName);
    void panelExpanded(const QString &panelName);

private:
    void setupUI();
    void createCodeWorkspace();
    void createDesignWorkspace();
    void createAddWorkspace();
    void setupMockTabs(QTabWidget *tabWidget);
    void setupMockPanels();
    
    Mode m_mode;
    QSplitter *m_mainSplitter;
    QSplitter *m_contentSplitter;
    
    // Panels
    DockPanel *m_leftPanel;
    DockPanel *m_rightPanel;
    DockPanel *m_bottomPanel;
    
    QTabWidget *m_editorTabs;
    QWidget *m_canvasWidget;
};

#endif // WORKSPACE_H
