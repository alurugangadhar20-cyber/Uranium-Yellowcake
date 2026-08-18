#include "widgets/SearchBox.h"
#include <QPainter>

SearchBox::SearchBox(QWidget* parent) : QLineEdit(parent)
{
    setObjectName("searchBox");
    setFixedHeight(44);
}

void SearchBox::paintEvent(QPaintEvent* event)
{
    QLineEdit::paintEvent(event);
    // Custom styling handled via stylesheet
}
