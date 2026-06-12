#include "otflowlayout.h"
#include <QWidget>

OTFlowLayout::OTFlowLayout(QWidget* parent, int margin, int hSpacing, int vSpacing)
    : QLayout(parent), m_hSpace(hSpacing), m_vSpace(vSpacing)
{
    setContentsMargins(margin, margin, margin, margin);
}

OTFlowLayout::OTFlowLayout(int margin, int hSpacing, int vSpacing)
    : m_hSpace(hSpacing), m_vSpace(vSpacing)
{
    setContentsMargins(margin, margin, margin, margin);
}

OTFlowLayout::~OTFlowLayout()
{
    QLayoutItem* item;
    while ((item = takeAt(0))) delete item;
}

void OTFlowLayout::addItem(QLayoutItem* item) { itemList.append(item); }
int  OTFlowLayout::count() const { return itemList.size(); }

QLayoutItem* OTFlowLayout::itemAt(int index) const
{ return itemList.value(index); }

QLayoutItem* OTFlowLayout::takeAt(int index)
{
    if (index >= 0 && index < itemList.size())
        return itemList.takeAt(index);
    return nullptr;
}

int OTFlowLayout::horizontalSpacing() const
{
    if (m_hSpace >= 0) return m_hSpace;
    return smartSpacing(QStyle::PM_LayoutHorizontalSpacing);
}

int OTFlowLayout::verticalSpacing() const
{
    if (m_vSpace >= 0) return m_vSpace;
    return smartSpacing(QStyle::PM_LayoutVerticalSpacing);
}

Qt::Orientations OTFlowLayout::expandingDirections() const { return {}; }
bool OTFlowLayout::hasHeightForWidth()  const { return true; }

int OTFlowLayout::heightForWidth(int width) const
{ return doLayout(QRect(0, 0, width, 0), true); }

void OTFlowLayout::setGeometry(const QRect& rect)
{
    QLayout::setGeometry(rect);
    doLayout(rect, false);
}

QSize OTFlowLayout::sizeHint()    const { return minimumSize(); }
QSize OTFlowLayout::minimumSize() const
{
    QSize size;
    for (const QLayoutItem* item : itemList)
        size = size.expandedTo(item->minimumSize());
    const QMargins margins = contentsMargins();
    size += QSize(margins.left() + margins.right(),
                  margins.top()  + margins.bottom());
    return size;
}

int OTFlowLayout::doLayout(const QRect& rect, bool testOnly) const
{
    int left, top, right, bottom;
    getContentsMargins(&left, &top, &right, &bottom);
    QRect effectiveRect = rect.adjusted(+left, +top, -right, -bottom);
    int x = effectiveRect.x();
    int y = effectiveRect.y();
    int lineHeight = 0;

    for (QLayoutItem* item : itemList) {
        const QWidget* wid = item->widget();
        int spaceX = horizontalSpacing();
        if (spaceX == -1)
            spaceX = wid->style()->layoutSpacing(
                QSizePolicy::PushButton, QSizePolicy::PushButton, Qt::Horizontal);
        int spaceY = verticalSpacing();
        if (spaceY == -1)
            spaceY = wid->style()->layoutSpacing(
                QSizePolicy::PushButton, QSizePolicy::PushButton, Qt::Vertical);

        int nextX = x + item->sizeHint().width() + spaceX;
        if (nextX - spaceX > effectiveRect.right() && lineHeight > 0) {
            x = effectiveRect.x();
            y = y + lineHeight + spaceY;
            nextX = x + item->sizeHint().width() + spaceX;
            lineHeight = 0;
        }
        if (!testOnly)
            item->setGeometry(QRect(QPoint(x, y), item->sizeHint()));
        x = nextX;
        lineHeight = qMax(lineHeight, item->sizeHint().height());
    }
    return y + lineHeight - rect.y() + bottom;
}

int OTFlowLayout::smartSpacing(QStyle::PixelMetric pm) const
{
    QObject* parent = this->parent();
    if (!parent) return -1;
    if (parent->isWidgetType())
        return static_cast<QWidget*>(parent)->style()->pixelMetric(pm, nullptr,
               static_cast<QWidget*>(parent));
    return static_cast<QLayout*>(parent)->spacing();
}
