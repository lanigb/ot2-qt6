/****************************************************************************
** Qt FlowLayout example — adapted for OT2
** Originally from Qt documentation examples (BSD license)
****************************************************************************/
#ifndef OTFLOWLAYOUT_H
#define OTFLOWLAYOUT_H

#include <QLayout>
#include <QRect>
#include <QStyle>
#include <QWidgetItem>

class OTFlowLayout : public QLayout
{
public:
    explicit OTFlowLayout(QWidget* parent, int margin = 8, int hSpacing = 8, int vSpacing = 8);
    explicit OTFlowLayout(int margin = 8, int hSpacing = 8, int vSpacing = 8);
    ~OTFlowLayout() override;

    void addItem(QLayoutItem* item) override;
    int  horizontalSpacing() const;
    int  verticalSpacing()   const;
    Qt::Orientations expandingDirections() const override;
    bool hasHeightForWidth()  const override;
    int  heightForWidth(int)  const override;
    int  count()              const override;
    QLayoutItem* itemAt(int index) const override;
    QSize minimumSize()       const override;
    void setGeometry(const QRect& rect) override;
    QSize sizeHint()          const override;
    QLayoutItem* takeAt(int index) override;

private:
    int doLayout(const QRect& rect, bool testOnly) const;
    int smartSpacing(QStyle::PixelMetric pm) const;

    QList<QLayoutItem*> itemList;
    int m_hSpace;
    int m_vSpace;
};
#endif
