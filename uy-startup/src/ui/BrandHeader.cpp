#include "BrandHeader.h"

BrandHeader::BrandHeader(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("BrandHeader");
    setFixedHeight(140);
    
    setupUI();
}

void BrandHeader::setupUI()
{
    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(20, 20, 20, 20);
    m_layout->setSpacing(8);
    m_layout->setAlignment(Qt::AlignCenter);
    
    // Logo label (UY)
    m_logoLabel = new QLabel("UY", this);
    m_logoLabel->setObjectName("logoLabel");
    m_logoLabel->setAlignment(Qt::AlignCenter);
    
    // Product name label
    m_productNameLabel = new QLabel("Uranium Yellowcake", this);
    m_productNameLabel->setObjectName("productNameLabel");
    m_productNameLabel->setAlignment(Qt::AlignCenter);
    
    // Subtitle label
    m_subtitleLabel = new QLabel("Visual Development Environment", this);
    m_subtitleLabel->setObjectName("subtitleLabel");
    m_subtitleLabel->setAlignment(Qt::AlignCenter);
    
    m_layout->addWidget(m_logoLabel);
    m_layout->addWidget(m_productNameLabel);
    m_layout->addWidget(m_subtitleLabel);
}

void BrandHeader::setLogoText(const QString &text)
{
    m_logoLabel->setText(text);
}

void BrandHeader::setProductName(const QString &name)
{
    m_productNameLabel->setText(name);
}

void BrandHeader::setSubtitle(const QString &subtitle)
{
    m_subtitleLabel->setText(subtitle);
}
