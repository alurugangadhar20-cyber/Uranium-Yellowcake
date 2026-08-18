#ifndef DESIGNWORKSPACE_H
#define DESIGNWORKSPACE_H

#include <QWidget>

class LayersPanel;
class DesignCanvas;
class PropertiesPanel;
class QTabWidget;

class DesignWorkspace : public QWidget
{
    Q_OBJECT
    
public:
    DesignWorkspace(QWidget* parent = nullptr);
    void setProjectName(const QString& name);
    
private:
    void setupUI();
    
    LayersPanel* layersPanel;
    DesignCanvas* canvas;
    PropertiesPanel* propertiesPanel;
};

#endif // DESIGNWORKSPACE_H
