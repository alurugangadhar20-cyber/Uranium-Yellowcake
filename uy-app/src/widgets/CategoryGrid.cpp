#include "widgets/CategoryGrid.h"
#include <QVBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QScrollArea>

CategoryGrid::CategoryGrid(QWidget* parent) : QWidget(parent)
{
    setupUI();
    
    // Add categories
    addCategory("Components", "▣", QStringList() << "Button" << "Input" << "Card" << "Navigation");
    addCategory("Layout", "□", QStringList() << "Frame" << "Container" << "Grid" << "Stack");
    addCategory("Assets", "◇", QStringList() << "Images" << "Icons" << "SVG" << "Fonts");
    addCategory("Files", "📄", QStringList() << ".cpp" << ".h" << ".py" << ".json");
    addCategory("Backend", "⚙", QStringList() << "API" << "Controller" << "Service" << "Route");
    addCategory("Database", "🗄", QStringList() << "Table" << "Column" << "Relation" << "Schema");
    addCategory("Import", "↓", QStringList() << "Images" << "Files" << "Projects" << "APIs");
    addCategory("Templates", "★", QStringList() << "Login Page" << "Dashboard" << "Settings");
    addCategory("Plugins", "⊕", QStringList() << "Plugin 1" << "Plugin 2" << "Plugin 3");
}

void CategoryGrid::setupUI()
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    
    scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea->setObjectName("categoryScroll");
    
    contentWidget = new QWidget();
    gridLayout = new QGridLayout(contentWidget);
    gridLayout->setSpacing(16);
    gridLayout->setContentsMargins(8, 8, 8, 8);
    
    scrollArea->setWidget(contentWidget);
    layout->addWidget(scrollArea);
}

void CategoryGrid::addCategory(const QString& name, const QString& icon, const QStringList& items)
{
    int row = gridLayout->rowCount();
    
    QWidget* card = new QWidget();
    card->setObjectName("categoryCard");
    QVBoxLayout* cardLayout = new QVBoxLayout(card);
    cardLayout->setSpacing(8);
    
    QLabel* iconLabel = new QLabel(icon);
    iconLabel->setObjectName("categoryIcon");
    iconLabel->setAlignment(Qt::AlignCenter);
    cardLayout->addWidget(iconLabel);
    
    QLabel* nameLabel = new QLabel(name);
    nameLabel->setObjectName("categoryName");
    nameLabel->setAlignment(Qt::AlignCenter);
    cardLayout->addWidget(nameLabel);
    
    QString itemsText = items.join(", ");
    QLabel* itemsLabel = new QLabel(itemsText);
    itemsLabel->setObjectName("categoryItems");
    itemsLabel->setWordWrap(true);
    itemsLabel->setAlignment(Qt::AlignCenter);
    cardLayout->addWidget(itemsLabel);
    
    gridLayout->addWidget(card, row / 3, row % 3);
}

void CategoryGrid::filterCategories(const QString& searchText)
{
    for (int i = 0; i < gridLayout->count(); ++i) {
        QWidget* widget = gridLayout->itemAt(i)->widget();
        if (widget) {
            bool matches = searchText.isEmpty() || 
                          widget->objectName().contains(searchText, Qt::CaseInsensitive);
            widget->setVisible(matches);
        }
    }
}
