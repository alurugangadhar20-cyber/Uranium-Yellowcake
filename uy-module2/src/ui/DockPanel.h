#ifndef DOCKPANEL_H
#define DOCKPANEL_H

#include <QWidget>
#include <QString>

class QLabel;
class QPushButton;
class QVBoxLayout;

class DockPanel : public QWidget
{
    Q_OBJECT

public:
    enum class Position {
        Left,
        Right,
        Bottom
    };
    
    explicit DockPanel(const QString &title, Position position = Position::Left, QWidget *parent = nullptr);
    
    QString title() const;
    void setTitle(const QString &title);
    
    Position position() const;
    
    bool isCollapsed() const;
    void setCollapsed(bool collapsed);
    
    bool isFloating() const;
    void setFloating(bool floating);
    
    QWidget* contentArea() const;

signals:
    void collapseToggled(bool collapsed);
    void closeRequested();
    void floatToggled(bool floating);

protected:
    void paintEvent(QPaintEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;

private slots:
    void onCollapseClicked();
    void onCloseClicked();
    void onFloatClicked();

private:
    void setupUI();
    void updateVisualState();
    
    QLabel *m_titleLabel;
    QPushButton *m_collapseButton;
    QPushButton *m_closeButton;
    QPushButton *m_floatButton;
    QWidget *m_contentWidget;
    QVBoxLayout *m_contentLayout;
    
    Position m_position;
    bool m_collapsed;
    bool m_floating;
    bool m_mouseOver;
};

#endif // DOCKPANEL_H
