#ifndef TITLEBAR_H
#define TITLEBAR_H

#include <QWidget>
#include <QString>

class QLabel;
class QPushButton;
class QLineEdit;

class TitleBar : public QWidget
{
    Q_OBJECT

public:
    explicit TitleBar(QWidget *parent = nullptr);
    
    void setProjectName(const QString &name);
    QString projectName() const;

signals:
    void minimizeClicked();
    void maximizeClicked();
    void closeClicked();
    void searchTextChanged(const QString &text);

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    void setupUI();
    
    QLabel *m_logoLabel;
    QLabel *m_projectLabel;
    QLineEdit *m_searchEdit;
    QPushButton *m_notifyButton;
    QPushButton *m_minimizeButton;
    QPushButton *m_maximizeButton;
    QPushButton *m_closeButton;
    
    bool m_mousePressed;
    QPoint m_mousePos;
};

#endif // TITLEBAR_H
