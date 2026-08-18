#ifndef DESIGNCANVAS_H
#define DESIGNCANVAS_H

#include <QWidget>

class DesignCanvas : public QWidget
{
    Q_OBJECT
    
public:
    DesignCanvas(QWidget* parent = nullptr);
    
protected:
    void paintEvent(QPaintEvent* event) override;
    
private:
    void setupUI();
};

#endif // DESIGNCANVAS_H
