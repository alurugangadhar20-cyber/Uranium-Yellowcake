#include "widgets/DesignCanvas.h"
#include <QPainter>
#include <QVBoxLayout>

DesignCanvas::DesignCanvas(QWidget* parent) : QWidget(parent)
{
    setupUI();
}

void DesignCanvas::setupUI()
{
    setMinimumSize(400, 300);
}

void DesignCanvas::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    
    // Dark canvas background
    painter.fillRect(rect(), QColor("#1a1a1a"));
    
    // Draw grid
    painter.setPen(QPen(QColor("#2a2a2a"), 1));
    int gridSize = 20;
    for (int x = 0; x < width(); x += gridSize) {
        painter.drawLine(x, 0, x, height());
    }
    for (int y = 0; y < height(); y += gridSize) {
        painter.drawLine(0, y, width(), y);
    }
    
    // Draw artboard
    QRect artboard(100, 50, 400, 600);
    painter.fillRect(artboard, QColor("#2d2d2d"));
    painter.setPen(QPen(QColor("#FFD700"), 2));
    painter.drawRect(artboard);
    
    // Draw sample UI elements
    painter.setPen(Qt::white);
    painter.drawText(artboard.x() + 20, artboard.y() + 40, "Login");
    
    QRect emailRect(artboard.x() + 20, artboard.y() + 80, 360, 40);
    painter.fillRect(emailRect, QColor("#3d3d3d"));
    painter.setPen(Qt::white);
    painter.drawText(emailRect, Qt::AlignCenter, "Email");
    
    QRect passRect(artboard.x() + 20, artboard.y() + 140, 360, 40);
    painter.fillRect(passRect, QColor("#3d3d3d"));
    painter.setPen(Qt::white);
    painter.drawText(passRect, Qt::AlignCenter, "Password");
    
    QRect btnRect(artboard.x() + 20, artboard.y() + 220, 360, 48);
    painter.fillRect(btnRect, QColor("#FFD700"));
    painter.setPen(Qt::black);
    painter.drawText(btnRect, Qt::AlignCenter, "Login");
}
