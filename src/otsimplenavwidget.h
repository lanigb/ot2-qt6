/***************************************************************************
 * OTSimpleNavWidget â€” widget filtre+tri sans pagination pour les vues HTML
 ***************************************************************************/
#ifndef OTSIMPLENAVWIDGET_H
#define OTSIMPLENAVWIDGET_H

#include <QWidget>
#include <QHBoxLayout>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>

class OTSimpleNavWidget : public QWidget
{
    Q_OBJECT
public:
    explicit OTSimpleNavWidget(QWidget* parent = nullptr) : QWidget(parent)
    {
        QHBoxLayout* lay = new QHBoxLayout(this);
        lay->setContentsMargins(4, 4, 4, 4);
        lay->setSpacing(8);

        lay->addWidget(new QLabel(tr("Filter:"), this));
        m_WhatBox = new QComboBox(this);
        lay->addWidget(m_WhatBox, 1);

        lay->addWidget(new QLabel(tr("Sort:"), this));
        m_SortBox = new QComboBox(this);
        lay->addWidget(m_SortBox, 1);

        setLayout(lay);

        connect(m_WhatBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, &OTSimpleNavWidget::modified);
        connect(m_SortBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, &OTSimpleNavWidget::modified);
    }

    QComboBox* getWhatBox() { return m_WhatBox; }
    QComboBox* getSortBox() { return m_SortBox; }

    // CompatibilitÃ© avec l'ancienne interface
    void fillValues(int type, int sort, int /*range*/, int /*start*/, bool /*asc*/) {
        // Bloquer tous les signaux du widget pour éviter de déclencher loadPage()
        // pendant l'initialisation
        blockSignals(true);
        m_WhatBox->blockSignals(true);
        m_SortBox->blockSignals(true);
        if (type >= 0 && type < m_WhatBox->count())
            m_WhatBox->setCurrentIndex(type);
        if (sort >= 0 && sort < m_SortBox->count())
            m_SortBox->setCurrentIndex(sort);
        m_WhatBox->blockSignals(false);
        m_SortBox->blockSignals(false);
        blockSignals(false);
    }

signals:
    void modified();

private:
    QComboBox* m_WhatBox;
    QComboBox* m_SortBox;
};

#endif
