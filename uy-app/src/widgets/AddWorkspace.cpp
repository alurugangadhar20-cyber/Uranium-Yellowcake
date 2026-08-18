#include "widgets/AddWorkspace.h"
#include "widgets/SearchBox.h"
#include "widgets/CategoryGrid.h"
#include <QVBoxLayout>

AddWorkspace::AddWorkspace(QWidget* parent) : QWidget(parent)
{
    setupUI();
}

void AddWorkspace::setupUI()
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(60, 40, 60, 40);
    layout->setSpacing(24);
    
    // Header
    headerLabel = new QLabel("ADD");
    headerLabel->setObjectName("addHeaderLabel");
    headerLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(headerLabel);
    
    subHeaderLabel = new QLabel("What do you want to add?");
    subHeaderLabel->setObjectName("addSubHeaderLabel");
    subHeaderLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(subHeaderLabel);
    
    layout->addSpacing(20);
    
    // Search box - the primary interaction
    searchBox = new SearchBox();
    searchBox->setPlaceholderText("Search components, files, assets...");
    connect(searchBox, &SearchBox::textChanged, this, &AddWorkspace::onSearchTextChanged);
    layout->addWidget(searchBox);
    
    layout->addSpacing(20);
    
    // Category grid
    categoryGrid = new CategoryGrid();
    layout->addWidget(categoryGrid, 1);
}

void AddWorkspace::setProjectName(const QString& name)
{
    Q_UNUSED(name);
}

void AddWorkspace::onSearchTextChanged(const QString& text)
{
    categoryGrid->filterCategories(text);
}
