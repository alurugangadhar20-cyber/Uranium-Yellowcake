#ifndef TITLEBAR_H
#define TITLEBAR_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QMouseEvent>

class TitleBar : public QWidget
{
    Q_OBJECT
    
public:
    TitleBar(QWidget* parent = nullptr);
    void setProjectName(const QString& name);
    
signals:
    void minimizeClicked();
    void maximizeClicked();
    void closeClicked();
    
private slots:
    void onMinimize();
    void onMaximize();
    void onClose();
    
private:
    void setupUI();
    void setupConnections();
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    
    QLabel* logoLabel;
    QLabel* projectLabel;
    QPushButton* minimizeBtn;
    QPushButton* maximizeBtn;
    QPushButton* closeBtn;
    
    bool isMaximized;
    QPoint dragPosition;
};

#endif // TITLEBAR_H
