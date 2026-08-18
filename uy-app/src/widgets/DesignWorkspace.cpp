#include "widgets/DesignWorkspace.h"
#include "widgets/LayersPanel.h"
#include "widgets/DesignCanvas.h"
#include "widgets/PropertiesPanel.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSplitter>

DesignWorkspace::DesignWorkspace(QWidget* parent) : QWidget(parent)
{
    setupUI();
}

void DesignWorkspace::setupUI()
{
    QHBoxLayout* mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    
    QSplitter* hSplitter = new QSplitter(Qt::Horizontal);
    
    // Left - Layers Panel
    layersPanel = new LayersPanel();
    hSplitter->addWidget(layersPanel);
    
    // Center - Canvas
    canvas = new DesignCanvas();
    hSplitter->addWidget(canvas);
    
    // Right - Properties
    propertiesPanel = new PropertiesPanel();
    hSplitter->addWidget(propertiesPanel);
    
    hSplitter->setStretchFactor(0, 0);
    hSplitter->setStretchFactor(1, 1);
    hSplitter->setStretchFactor(2, 0);
    hSplitter->setSizes(QList<int>() << 280 << 900 << 320);
    
    mainLayout->addWidget(hSplitter);
}

void DesignWorkspace::setProjectName(const QString& name)
{
    Q_UNUSED(name);
    // Could update canvas title or layers
}
