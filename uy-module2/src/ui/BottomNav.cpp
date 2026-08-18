#include "BottomNav.h"

#include <QHBoxLayout>
#include <QPushButton>
#include <QButtonGroup>
#include <QPainter>

BottomNav::BottomNav(QWidget *parent)
    : QWidget(parent)
    , m_codeButton(nullptr)
    , m_designButton(nullptr)
    , m_addButton(nullptr)
    , m_modeGroup(nullptr)
    , m_currentMode(0)
{
    setFixedHeight(60);
    setObjectName("bottomNav");
    setupUI();
}

int BottomNav::currentMode() const
{
    return m_currentMode;
}

void BottomNav::setMode(int mode)
{
    if (mode >= 0 && mode <= 2) {
        m_currentMode = mode;
        updateButtonStyles();
    }
}

void BottomNav::setupUI()
{
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setSpacing(0);
    layout->setContentsMargins(0, 0, 0, 0);
    
    // Create button group for exclusive selection
    m_modeGroup = new QButtonGroup(this);
    m_modeGroup->setExclusive(true);
    
    // CODE Button
    m_codeButton = new QPushButton("CODE");
    m_codeButton->setObjectName("codeButton");
    m_codeButton->setProperty("mode", "code");
    m_codeButton->setCheckable(true);
    m_codeButton->setChecked(true);
    m_modeGroup->addButton(m_codeButton, 0);
    layout->addWidget(m_codeButton);
    
    // DESIGN Button
    m_designButton = new QPushButton("DESIGN");
    m_designButton->setObjectName("designButton");
    m_designButton->setProperty("mode", "design");
    m_designButton->setCheckable(true);
    m_modeGroup->addButton(m_designButton, 1);
    layout->addWidget(m_designButton);
    
    // ADD Button
    m_addButton = new QPushButton("ADD");
    m_addButton->setObjectName("addButton");
    m_addButton->setProperty("mode", "add");
    m_addButton->setCheckable(true);
    m_modeGroup->addButton(m_addButton, 2);
    layout->addWidget(m_addButton);
    
    // Connect button group
    connect(m_modeGroup, QOverload<int>::of(&QButtonGroup::idClicked), this, [this](int id) {
        m_currentMode = id;
        emit modeSelected(id);
        updateButtonStyles();
    });
    
    // Initial style update
    updateButtonStyles();
}

void BottomNav::updateButtonStyles()
{
    // Reset all buttons
    m_codeButton->setChecked(false);
    m_designButton->setChecked(false);
    m_addButton->setChecked(false);
    
    // Set active button
    switch (m_currentMode) {
        case 0:
            m_codeButton->setChecked(true);
            break;
        case 1:
            m_designButton->setChecked(true);
            break;
        case 2:
            m_addButton->setChecked(true);
            break;
    }
}

void BottomNav::onButtonClicked()
{
    // Handled by button group connection
}

void BottomNav::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // Draw top border
    painter.fillRect(0, 0, width(), 1, QColor(45, 45, 45));
}
