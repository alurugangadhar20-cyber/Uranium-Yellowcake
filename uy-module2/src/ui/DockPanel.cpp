#include "DockPanel.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QPainter>
#include <QMouseEvent>

DockPanel::DockPanel(const QString &title, Position position, QWidget *parent)
    : QWidget(parent)
    , m_titleLabel(nullptr)
    , m_collapseButton(nullptr)
    , m_closeButton(nullptr)
    , m_floatButton(nullptr)
    , m_contentWidget(nullptr)
    , m_contentLayout(nullptr)
    , m_position(position)
    , m_collapsed(false)
    , m_floating(false)
    , m_mouseOver(false)
{
    setObjectName("dockPanel");
    setupUI();
    setTitle(title);
}

QString DockPanel::title() const
{
    return m_titleLabel ? m_titleLabel->text() : QString();
}

void DockPanel::setTitle(const QString &title)
{
    if (m_titleLabel) {
        m_titleLabel->setText(title);
    }
}

DockPanel::Position DockPanel::position() const
{
    return m_position;
}

bool DockPanel::isCollapsed() const
{
    return m_collapsed;
}

void DockPanel::setCollapsed(bool collapsed)
{
    if (m_collapsed != collapsed) {
        m_collapsed = collapsed;
        updateVisualState();
        emit collapseToggled(collapsed);
    }
}

bool DockPanel::isFloating() const
{
    return m_floating;
}

void DockPanel::setFloating(bool floating)
{
    if (m_floating != floating) {
        m_floating = floating;
        updateVisualState();
        emit floatToggled(floating);
    }
}

QWidget* DockPanel::contentArea() const
{
    return m_contentWidget;
}

void DockPanel::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    
    // Header
    QWidget *headerWidget = new QWidget(this);
    headerWidget->setObjectName("panelHeader");
    QHBoxLayout *headerLayout = new QHBoxLayout(headerWidget);
    headerLayout->setSpacing(8);
    headerLayout->setContentsMargins(10, 8, 10, 8);
    
    // Title
    m_titleLabel = new QLabel("Panel");
    m_titleLabel->setObjectName("panelTitle");
    m_titleLabel->setStyleSheet("color: #FFFFFF; font-weight: bold; font-size: 13px;");
    headerLayout->addWidget(m_titleLabel);
    
    // Spacer
    headerLayout->addStretch();
    
    // Float Button
    m_floatButton = new QPushButton("❐");
    m_floatButton->setObjectName("floatButton");
    m_floatButton->setFixedSize(22, 22);
    m_floatButton->setToolTip("Float Panel");
    connect(m_floatButton, &QPushButton::clicked, this, &DockPanel::onFloatClicked);
    headerLayout->addWidget(m_floatButton);
    
    // Collapse Button
    m_collapseButton = new QPushButton("▲");
    m_collapseButton->setObjectName("collapseButton");
    m_collapseButton->setFixedSize(22, 22);
    m_collapseButton->setToolTip("Collapse Panel");
    connect(m_collapseButton, &QPushButton::clicked, this, &DockPanel::onCollapseClicked);
    headerLayout->addWidget(m_collapseButton);
    
    // Close Button
    m_closeButton = new QPushButton("×");
    m_closeButton->setObjectName("closeButton");
    m_closeButton->setFixedSize(22, 22);
    m_closeButton->setToolTip("Close Panel");
    connect(m_closeButton, &QPushButton::clicked, this, &DockPanel::onCloseClicked);
    headerLayout->addWidget(m_closeButton);
    
    mainLayout->addWidget(headerWidget);
    
    // Content Area
    m_contentWidget = new QWidget(this);
    m_contentWidget->setObjectName("panelContent");
    m_contentLayout = new QVBoxLayout(m_contentWidget);
    m_contentLayout->setSpacing(5);
    m_contentLayout->setContentsMargins(10, 10, 10, 10);
    
    mainLayout->addWidget(m_contentWidget, 1);
    
    updateVisualState();
}

void DockPanel::updateVisualState()
{
    // Update collapse button icon
    if (m_collapsed) {
        m_collapseButton->setText("▼");
        m_contentWidget->setVisible(false);
    } else {
        m_collapseButton->setText("▲");
        m_contentWidget->setVisible(true);
    }
    
    // Update float button icon
    if (m_floating) {
        m_floatButton->setText("❐");
    } else {
        m_floatButton->setText("❐");
    }
    
    // Adjust size based on state
    if (m_collapsed) {
        // When collapsed, only show header
        setMaximumHeight(headerWidget()->sizeHint().height() + 20);
    } else {
        setMaximumHeight(QWIDGETSIZE_MAX);
    }
}

void DockPanel::onCollapseClicked()
{
    setCollapsed(!m_collapsed);
}

void DockPanel::onCloseClicked()
{
    emit closeRequested();
    setHidden(true);
}

void DockPanel::onFloatClicked()
{
    setFloating(!m_floating);
}

void DockPanel::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // Background
    QColor bgColor = m_mouseOver ? QColor(32, 32, 32) : QColor(28, 28, 28);
    painter.fillRect(rect(), bgColor);
    
    // Border highlight on hover
    if (m_mouseOver) {
        QPen pen(QColor("#FFD700"), 1);
        painter.setPen(pen);
        painter.drawRect(rect().adjusted(0, 0, -1, -1));
    }
    
    // Bottom border
    painter.fillRect(0, height() - 1, width(), 1, QColor(45, 45, 45));
}

void DockPanel::enterEvent(QEnterEvent *event)
{
    m_mouseOver = true;
    update();
    QWidget::enterEvent(event);
}

void DockPanel::leaveEvent(QEvent *event)
{
    m_mouseOver = false;
    update();
    QWidget::leaveEvent(event);
}
