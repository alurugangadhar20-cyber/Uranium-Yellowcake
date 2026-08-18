#include "Workspace.h"
#include "DockPanel.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include <QTabWidget>
#include <QTextEdit>
#include <QLabel>
#include <QListWidget>
#include <QTreeWidget>
#include <QGraphicsView>
#include <QGraphicsScene>

Workspace::Workspace(Mode mode, QWidget *parent)
    : QWidget(parent)
    , m_mode(mode)
    , m_mainSplitter(nullptr)
    , m_contentSplitter(nullptr)
    , m_leftPanel(nullptr)
    , m_rightPanel(nullptr)
    , m_bottomPanel(nullptr)
    , m_editorTabs(nullptr)
    , m_canvasWidget(nullptr)
{
    setObjectName("workspace");
    setupUI();
}

Workspace::Mode Workspace::currentMode() const
{
    return m_mode;
}

void Workspace::setMode(Mode mode)
{
    if (m_mode != mode) {
        m_mode = mode;
        // Clear and recreate UI for new mode
        QLayout *layout = this->layout();
        if (layout) {
            QLayoutItem *item;
            while ((item = layout->takeAt()) != nullptr) {
                delete item->widget();
                delete item;
            }
        }
        setupUI();
    }
}

void Workspace::setupUI()
{
    switch (m_mode) {
        case Mode::CODE:
            createCodeWorkspace();
            break;
        case Mode::DESIGN:
            createDesignWorkspace();
            break;
        case Mode::ADD:
            createAddWorkspace();
            break;
    }
}

void Workspace::createCodeWorkspace()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    
    m_mainSplitter = new QSplitter(Qt::Horizontal, this);
    m_mainSplitter->setObjectName("mainSplitter");
    
    // Left Panel - Project Explorer
    m_leftPanel = new DockPanel("Explorer", DockPanel::Position::Left, this);
    m_leftPanel->setFixedWidth(250);
    
    QTreeWidget *treeWidget = new QTreeWidget(m_leftPanel);
    treeWidget->setHeaderHidden(true);
    treeWidget->setStyleSheet("background: transparent; color: #CCCCCC;");
    
    QTreeWidgetItem *root = new QTreeWidgetItem(treeWidget, QStringList() << "MyProject");
    root->addChild(new QTreeWidgetItem(QStringList() << "src"));
    root->addChild(new QTreeWidgetItem(QStringList() << "include"));
    root->addChild(new QTreeWidgetItem(QStringList() << "resources"));
    root->addChild(new QTreeWidgetItem(QStringList() << "CMakeLists.txt"));
    root->addChild(new QTreeWidgetItem(QStringList() << "README.md"));
    root->setExpanded(true);
    
    QVBoxLayout *leftLayout = new QVBoxLayout(m_leftPanel->contentArea());
    leftLayout->addWidget(treeWidget);
    
    m_mainSplitter->addWidget(m_leftPanel);
    
    // Center - Editor Area
    m_contentSplitter = new QSplitter(Qt::Vertical, this);
    m_contentSplitter->setObjectName("contentSplitter");
    
    // Editor Tabs
    m_editorTabs = new QTabWidget();
    m_editorTabs->setObjectName("editorTabs");
    m_editorTabs->setTabsClosable(true);
    m_editorTabs->setMovable(true);
    m_editorTabs->setDocumentMode(true);
    
    setupMockTabs(m_editorTabs);
    
    m_contentSplitter->addWidget(m_editorTabs);
    
    // Bottom Panel - Terminal/Output
    m_bottomPanel = new DockPanel("Terminal", DockPanel::Position::Bottom, this);
    m_bottomPanel->setFixedHeight(150);
    
    QTextEdit *terminal = new QTextEdit(m_bottomPanel);
    terminal->setPlainText("UY Terminal v1.0\nReady...\n");
    terminal->setReadOnly(true);
    terminal->setStyleSheet("background: #1a1a1a; color: #00ff00; font-family: monospace;");
    
    QVBoxLayout *bottomLayout = new QVBoxLayout(m_bottomPanel->contentArea());
    bottomLayout->addWidget(terminal);
    
    m_contentSplitter->addWidget(m_bottomPanel);
    
    m_mainSplitter->addWidget(m_contentSplitter);
    
    // Right Panel - Properties
    m_rightPanel = new DockPanel("Properties", DockPanel::Position::Right, this);
    m_rightPanel->setFixedWidth(280);
    
    QListWidget *propList = new QListWidget(m_rightPanel);
    propList->addItem("File: main.cpp");
    propList->addItem("Language: C++");
    propList->addItem("Encoding: UTF-8");
    propList->addItem("Lines: 156");
    propList->addItem("Modified: No");
    propList->setStyleSheet("background: transparent; color: #CCCCCC; border: none;");
    
    QVBoxLayout *rightLayout = new QVBoxLayout(m_rightPanel->contentArea());
    rightLayout->addWidget(propList);
    
    m_mainSplitter->addWidget(m_rightPanel);
    
    mainLayout->addWidget(m_mainSplitter);
    
    // Set splitter sizes
    m_mainSplitter->setSizes({250, 940, 280});
    m_contentSplitter->setSizes({600, 150});
}

void Workspace::createDesignWorkspace()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    
    m_mainSplitter = new QSplitter(Qt::Horizontal, this);
    m_mainSplitter->setObjectName("mainSplitter");
    
    // Left Panel - Layers
    m_leftPanel = new DockPanel("Layers", DockPanel::Position::Left, this);
    m_leftPanel->setFixedWidth(250);
    
    QTreeWidget *layersTree = new QTreeWidget(m_leftPanel);
    layersTree->setHeaderHidden(true);
    layersTree->setStyleSheet("background: transparent; color: #CCCCCC;");
    
    QTreeWidgetItem *layerRoot = new QTreeWidgetItem(layersTree, QStringList() << "Main Window");
    layerRoot->addChild(new QTreeWidgetItem(QStringList() << "Title Bar"));
    layerRoot->addChild(new QTreeWidgetItem(QStringList() << "Content Area"));
    QTreeWidgetItem *contentArea = layerRoot->child(1);
    contentArea->addChild(new QTreeWidgetItem(QStringList() << "Button"));
    contentArea->addChild(new QTreeWidgetItem(QStringList() << "Label"));
    contentArea->addChild(new QTreeWidgetItem(QStringList() << "Input Field"));
    layerRoot->setExpanded(true);
    
    QVBoxLayout *leftLayout = new QVBoxLayout(m_leftPanel->contentArea());
    leftLayout->addWidget(layersTree);
    
    m_mainSplitter->addWidget(m_leftPanel);
    
    // Center - Canvas
    m_contentSplitter = new QSplitter(Qt::Vertical, this);
    m_contentSplitter->setObjectName("contentSplitter");
    
    m_canvasWidget = new QWidget();
    m_canvasWidget->setObjectName("designCanvas");
    
    QGraphicsView *canvasView = new QGraphicsView(m_canvasWidget);
    canvasView->setScene(new QGraphicsScene());
    canvasView->setRenderHint(QPainter::Antialiasing);
    canvasView->setStyleSheet("background: #252525; border: none;");
    
    // Add some mock shapes to the canvas
    QGraphicsScene *scene = canvasView->scene();
    scene->addRect(100, 100, 200, 50, QPen(QColor("#FFD700")), QBrush(QColor("#3a3a3a")));
    scene->addText("Design Canvas")->setDefaultTextColor(QColor("#CCCCCC"));
    
    QVBoxLayout *canvasLayout = new QVBoxLayout(m_canvasWidget);
    canvasLayout->addWidget(canvasView);
    
    m_contentSplitter->addWidget(m_canvasWidget);
    
    // Bottom Panel - Assets
    m_bottomPanel = new DockPanel("Assets", DockPanel::Position::Bottom, this);
    m_bottomPanel->setFixedHeight(150);
    
    QListWidget *assetList = new QListWidget(m_bottomPanel);
    assetList->addItem("📁 icons/");
    assetList->addItem("🖼️ background.png");
    assetList->addItem("🎨 palette.json");
    assetList->addItem("🔤 fonts/");
    assetList->setViewMode(QListWidget::IconMode);
    assetList->setFlow(QListWidget::LeftToRight);
    assetList->setStyleSheet("background: transparent; color: #CCCCCC;");
    
    QHBoxLayout *bottomLayout = new QHBoxLayout(m_bottomPanel->contentArea());
    bottomLayout->addWidget(assetList);
    
    m_contentSplitter->addWidget(m_bottomPanel);
    
    m_mainSplitter->addWidget(m_contentSplitter);
    
    // Right Panel - Properties
    m_rightPanel = new DockPanel("Properties", DockPanel::Position::Right, this);
    m_rightPanel->setFixedWidth(280);
    
    QTreeWidget *propTree = new QTreeWidget(m_rightPanel);
    propTree->setColumnCount(2);
    propTree->setHeaderLabels({"Property", "Value"});
    propTree->addTopLevelItem(new QTreeWidgetItem(QStringList() << "X" << "100"));
    propTree->addTopLevelItem(new QTreeWidgetItem(QStringList() << "Y" << "100"));
    propTree->addTopLevelItem(new QTreeWidgetItem(QStringList() << "Width" << "200"));
    propTree->addTopLevelItem(new QTreeWidgetItem(QStringList() << "Height" << "50"));
    propTree->addTopLevelItem(new QTreeWidgetItem(QStringList() << "Fill" << "#3a3a3a"));
    propTree->addTopLevelItem(new QTreeWidgetItem(QStringList() << "Stroke" << "#FFD700"));
    propTree->setStyleSheet("background: transparent; color: #CCCCCC;");
    
    QVBoxLayout *rightLayout = new QVBoxLayout(m_rightPanel->contentArea());
    rightLayout->addWidget(propTree);
    
    m_mainSplitter->addWidget(m_rightPanel);
    
    mainLayout->addWidget(m_mainSplitter);
    
    m_mainSplitter->setSizes({250, 940, 280});
    m_contentSplitter->setSizes({600, 150});
}

void Workspace::createAddWorkspace()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    
    m_mainSplitter = new QSplitter(Qt::Horizontal, this);
    m_mainSplitter->setObjectName("mainSplitter");
    
    // Left Panel - Components Library
    m_leftPanel = new DockPanel("Components", DockPanel::Position::Left, this);
    m_leftPanel->setFixedWidth(280);
    
    QTreeWidget *componentsTree = new QTreeWidget(m_leftPanel);
    componentsTree->setHeaderHidden(true);
    componentsTree->setStyleSheet("background: transparent; color: #CCCCCC;");
    
    QTreeWidgetItem *uiGroup = new QTreeWidgetItem(componentsTree, QStringList() << "🧩 UI Components");
    uiGroup->addChild(new QTreeWidgetItem(QStringList() << "Button"));
    uiGroup->addChild(new QTreeWidgetItem(QStringList() << "Input"));
    uiGroup->addChild(new QTreeWidgetItem(QStringList() << "Label"));
    uiGroup->addChild(new QTreeWidgetItem(QStringList() << "Panel"));
    
    QTreeWidgetItem *layoutGroup = new QTreeWidgetItem(componentsTree, QStringList() << "📐 Layout");
    layoutGroup->addChild(new QTreeWidgetItem(QStringList() << "HBox"));
    layoutGroup->addChild(new QTreeWidgetItem(QStringList() << "VBox"));
    layoutGroup->addChild(new QTreeWidgetItem(QStringList() << "Grid"));
    
    QTreeWidgetItem *dataGroup = new QTreeWidgetItem(componentsTree, QStringList() << "📊 Data");
    dataGroup->addChild(new QTreeWidgetItem(QStringList() << "Table"));
    dataGroup->addChild(new QTreeWidgetItem(QStringList() << "Chart"));
    dataGroup->addChild(new QTreeWidgetItem(QStringList() << "List"));
    
    componentsTree->expandAll();
    
    QVBoxLayout *leftLayout = new QVBoxLayout(m_leftPanel->contentArea());
    leftLayout->addWidget(componentsTree);
    
    m_mainSplitter->addWidget(m_leftPanel);
    
    // Center - Search & Preview
    m_contentSplitter = new QSplitter(Qt::Vertical, this);
    m_contentSplitter->setObjectName("contentSplitter");
    
    QWidget *searchWidget = new QWidget();
    QVBoxLayout *searchLayout = new QVBoxLayout(searchWidget);
    
    QLabel *searchTitle = new QLabel("Search Components & Assets");
    searchTitle->setStyleSheet("color: #FFFFFF; font-size: 18px; font-weight: bold;");
    searchTitle->setAlignment(Qt::AlignCenter);
    
    QLineEdit *searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("🔍 Search...");
    searchEdit->setFixedHeight(40);
    searchEdit->setStyleSheet(R"(
        QLineEdit {
            background: #2a2a2a;
            color: #FFFFFF;
            border: 1px solid #444444;
            border-radius: 8px;
            padding: 0 15px;
            font-size: 14px;
        }
        QLineEdit:focus {
            border: 1px solid #FFD700;
        }
    )");
    
    searchLayout->addStretch();
    searchLayout->addWidget(searchTitle);
    searchLayout->addWidget(searchEdit);
    searchLayout->addStretch();
    
    m_contentSplitter->addWidget(searchWidget);
    
    // Bottom Panel - Recent Imports
    m_bottomPanel = new DockPanel("Recent", DockPanel::Position::Bottom, this);
    m_bottomPanel->setFixedHeight(150);
    
    QListWidget *recentList = new QListWidget(m_bottomPanel);
    recentList->addItem("📦 Imported: Qt Widgets");
    recentList->addItem("📦 Imported: Material Icons");
    recentList->addItem("📦 Imported: Custom Button");
    recentList->setStyleSheet("background: transparent; color: #CCCCCC;");
    
    QHBoxLayout *bottomLayout = new QHBoxLayout(m_bottomPanel->contentArea());
    bottomLayout->addWidget(recentList);
    
    m_contentSplitter->addWidget(m_bottomPanel);
    
    m_mainSplitter->addWidget(m_contentSplitter);
    
    // Right Panel - Import Options
    m_rightPanel = new DockPanel("Import", DockPanel::Position::Right, this);
    m_rightPanel->setFixedWidth(280);
    
    QListWidget *importList = new QListWidget(m_rightPanel);
    importList->addItem("📁 Import File...");
    importList->addItem("📂 Import Folder...");
    importList->addItem("🔗 Import from Git...");
    importList->addItem("🌐 Import Package...");
    importList->setStyleSheet("background: transparent; color: #CCCCCC; border: none;");
    
    QVBoxLayout *rightLayout = new QVBoxLayout(m_rightPanel->contentArea());
    rightLayout->addWidget(importList);
    
    m_mainSplitter->addWidget(m_rightPanel);
    
    mainLayout->addWidget(m_mainSplitter);
    
    m_mainSplitter->setSizes({280, 880, 280});
    m_contentSplitter->setSizes({600, 150});
}

void Workspace::setupMockTabs(QTabWidget *tabWidget)
{
    // Mock file tabs
    QTextEdit *mainCpp = new QTextEdit();
    mainCpp->setPlainText(R"(#include <QApplication>
#include "MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    MainWindow window;
    window.show();
    
    return app.exec();
})");
    mainCpp->setStyleSheet("background: #1e1e1e; color: #d4d4d4; font-family: 'Consolas', monospace; font-size: 13px;");
    tabWidget->addTab(mainCpp, "main.cpp");
    
    QTextEdit *mainwindowCpp = new QTextEdit();
    mainwindowCpp->setPlainText("// MainWindow implementation");
    mainwindowCpp->setStyleSheet("background: #1e1e1e; color: #d4d4d4; font-family: 'Consolas', monospace; font-size: 13px;");
    tabWidget->addTab(mainwindowCpp, "MainWindow.cpp");
    
    QTextEdit *mainwindowH = new QTextEdit();
    mainwindowH->setPlainText("// MainWindow header");
    mainwindowH->setStyleSheet("background: #1e1e1e; color: #d4d4d4; font-family: 'Consolas', monospace; font-size: 13px;");
    tabWidget->addTab(mainwindowH, "MainWindow.h");
    
    // Add button
    QPushButton *addTabBtn = new QPushButton("+");
    addTabBtn->setFixedSize(28, 28);
    addTabBtn->setStyleSheet(R"(
        QPushButton {
            background: transparent;
            color: #888888;
            border: none;
            font-size: 16px;
        }
        QPushButton:hover {
            color: #FFD700;
            background: #2a2a2a;
        }
    )");
    QWidget *addTabWidget = new QWidget();
    QHBoxLayout *addLayout = new QHBoxLayout(addTabWidget);
    addLayout->addWidget(addTabBtn);
    addLayout->setContentsMargins(5, 0, 5, 0);
    // Note: Adding as a tab requires custom tab widget, simplified here
}

void Workspace::setupMockPanels()
{
    // Panels are created in each workspace method
}
