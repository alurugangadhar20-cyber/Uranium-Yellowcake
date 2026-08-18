#ifndef BRANDHEADER_H
#define BRANDHEADER_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>

class BrandHeader : public QWidget
{
    Q_OBJECT

public:
    explicit BrandHeader(QWidget *parent = nullptr);
    
    void setLogoText(const QString &text);
    void setProductName(const QString &name);
    void setSubtitle(const QString &subtitle);

private:
    void setupUI();

    QVBoxLayout *m_layout;
    QLabel *m_logoLabel;
    QLabel *m_productNameLabel;
    QLabel *m_subtitleLabel;
};

#endif // BRANDHEADER_H
