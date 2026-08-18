#ifndef COMPONENTS_H
#define COMPONENTS_H

#include <QWidget>
#include <QString>

// Forward declarations for reusable UI components
class QPushButton;
class QLineEdit;
class QLabel;
class QComboBox;
class QToolButton;

/**
 * @brief Styled button component for UY application
 */
class UYButton : public QPushButton
{
    Q_OBJECT
    
public:
    enum class Style {
        Primary,
        Secondary,
        Ghost,
        Icon,
        Destructive
    };
    
    explicit UYButton(const QString &text = "", Style style = Style::Primary, QWidget *parent = nullptr);
    void setButtonStyle(Style style);
    
private:
    Style m_style;
};

/**
 * @brief Styled input field component
 */
class UYLineEdit : public QLineEdit
{
    Q_OBJECT
    
public:
    explicit UYLineEdit(QWidget *parent = nullptr);
    
private:
    void applyStyle();
};

/**
 * @brief Styled dropdown/combobox component
 */
class UYComboBox : public QComboBox
{
    Q_OBJECT
    
public:
    explicit UYComboBox(QWidget *parent = nullptr);
    
private:
    void applyStyle();
};

/**
 * @brief Context menu widget
 */
class UYContextMenu : public QWidget
{
    Q_OBJECT
    
public:
    explicit UYContextMenu(QWidget *parent = nullptr);
    void addItem(const QString &text);
    void addSeparator();
    
signals:
    void itemClicked(const QString &text);
    
private:
    QVBoxLayout *m_layout;
};

/**
 * @brief Tooltip widget
 */
class UYTooltip : public QLabel
{
    Q_OBJECT
    
public:
    explicit UYTooltip(QWidget *parent = nullptr);
    void setText(const QString &text);
    void showNear(QWidget *widget);
    
private:
    void applyStyle();
};

#endif // COMPONENTS_H
