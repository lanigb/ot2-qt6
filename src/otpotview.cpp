#include <QDebug>
#include <QSqlQuery>
#include <QSqlError>
#include <QHBoxLayout>
#include <QPushButton>
#include "otpotview.h"
#include "otutils.h"
#include "otmainwindow.h"
#include "otsimplenavwidget.h"
#include "otnewpotdlg.h"
#include "otnewpicdlg.h"

OTPotView::OTPotView(QWidget* parent) : OTHtmlListView(parent)
{
    setupNavWidget();
    connect(m_Bridge, &OTListBridge::openTabRequested, this, &OTPotView::onOpenTab);
    connect(m_Bridge, &OTListBridge::editRequested,    this, &OTPotView::onEdit);
    connect(m_Bridge, &OTListBridge::deleteRequested,  this, &OTPotView::onDelete);
    connect(m_Bridge, &OTListBridge::addPicRequested,  this, &OTPotView::onAddPic);
}
OTPotView::~OTPotView() {}

void OTPotView::setupNavWidget()
{
    m_NavWidget = new OTSimpleNavWidget(this);
    m_NavWidget->getWhatBox()->blockSignals(true);
    m_NavWidget->getWhatBox()->insertItem((int)kAllPots,   tr("all pots"));
    m_NavWidget->getWhatBox()->insertItem((int)kFreePots,  tr("free pots"));
    m_NavWidget->getWhatBox()->insertItem((int)kInUsePots, tr("in use pots"));
    m_NavWidget->getWhatBox()->blockSignals(false);
    m_NavWidget->getSortBox()->blockSignals(true);
    m_NavWidget->getSortBox()->insertItem((int)kSortPotByName,   tr("name"));
    m_NavWidget->getSortBox()->insertItem((int)kSortPotByPotter, tr("potter"));
    m_NavWidget->getSortBox()->insertItem((int)kSortPotByDate,   tr("date"));
    m_NavWidget->getSortBox()->blockSignals(false);
    m_NavWidget->fillValues(OTUtils::potType, OTUtils::potSort,
                            OTUtils::potNum,  OTUtils::potStart, OTUtils::potAsc);
    m_NewButton = new QPushButton(tr("Add a pot"), this);
    QVBoxLayout* lay = qobject_cast<QVBoxLayout*>(layout());
    QHBoxLayout* top = new QHBoxLayout;
    top->addWidget(m_NavWidget, 1);
    top->addWidget(m_NewButton);
    lay->insertLayout(0, top);
    connect(m_NavWidget, SIGNAL(modified()), this, SLOT(loadPage()));
    connect(m_NewButton, &QPushButton::clicked, this, &OTPotView::newRecordSlot);
}

QString OTPotView::getQuerySentence()
{
    QString from = "FROM ttd_pots";
    QString where;
    switch (m_NavWidget->getWhatBox()->currentIndex()) {
    default:
    case kAllPots:   where = "WHERE 1"; break;
    case kFreePots:
        from  += ",ttd_potevents";
        where  = "WHERE ttd_pots.potId=ttd_potevents.potId "
                 "AND ttd_potevents.end_date='0000-00-00' "
                 "AND ttd_potevents.treeId IS NULL";
        break;
    case kInUsePots:
        from  += ",ttd_potevents";
        where  = "WHERE ttd_pots.potId=ttd_potevents.potId "
                 "AND ttd_potevents.end_date='0000-00-00' "
                 "AND ttd_potevents.treeId IS NOT NULL";
        break;
    }
    QString order;
    switch (m_NavWidget->getSortBox()->currentIndex()) {
    default:
    case kSortPotByName:   order = "ORDER BY ttd_pots.name";   break;
    case kSortPotByPotter: order = "ORDER BY ttd_pots.potter"; break;
    case kSortPotByDate:   order = "ORDER BY ttd_pots.date";   break;
    }
    //if (!m_NavWidget->asc()) order += " DESC";
    return "SELECT ttd_pots.potId " + from + " " + where + " " + order;
}

QString OTPotView::buildCardHtml(const QSqlQuery& q)
{
    int id = q.value(0).toInt();
    QString name, potter, dateStr;
    QSqlQuery d;
    d.exec("SELECT name,potter,date FROM ttd_pots WHERE potId='" + QString::number(id) + "'");
    if (d.next()) {
        name    = d.value(0).toString().toHtmlEscaped();
        potter  = d.value(1).toString().toHtmlEscaped();
        dateStr = d.value(2).toDate().toString(QLocale().dateFormat(QLocale::ShortFormat));
    }
    QString imgHtml;
    QString fn;
    OTUtils::getLastPotPic(id, fn);
    if (!fn.isEmpty())
        imgHtml = "<img src='file://" + OTUtils::thumbDir + "/thu_" + fn + "' alt=''>";
    else
        imgHtml = "<div class='no-img'>&#129332;</div>";

    return QString(
        "<div class='card' ondblclick='if(bridge)bridge.openTab(%1)'>"
        "%2"
        "<div class='info'>"
        "<div class='title'>%3</div>"
        "<div class='sub'>%4</div>"
        "<div class='sub'>%5</div>"
        "</div>"
        "<div class='actions'>"
        "<button class='abtn' onclick='event.stopPropagation();if(bridge)bridge.openTab(%1)'>%6</button>"
        "<button class='abtn' onclick='event.stopPropagation();if(bridge)bridge.edit(%1)'>%7</button>"
        "<button class='abtn' onclick='event.stopPropagation();if(bridge)bridge.addPic(%1)'>%8</button>"
        "<button class='abtn danger' onclick='event.stopPropagation();if(bridge)bridge.del(%1)'>%9</button>"
        "</div></div>")
        .arg(id).arg(imgHtml).arg(name).arg(potter).arg(dateStr)
        .arg(tr("History")).arg(tr("Edit"))
        .arg(tr("Add pic")).arg(tr("Delete"));
}

void OTPotView::newRecordSlot() {
    OTNewPotDlg dlg;
    if (dlg.execAndProceed()) loadPage();
}
void OTPotView::onOpenTab(int id) { OTUtils::getMainWindow()->potHistoryNewTab(id); }
void OTPotView::onEdit(int id) {
    OTNewPotDlg dlg(id);
    if (dlg.execAndProceed()) loadPage();
}
void OTPotView::onDelete(int id) { Q_UNUSED(id); loadPage(); }
void OTPotView::onAddPic(int id) {
    OTNewPicDlg dlg(kPotPicType, id, this);
    if (dlg.execAndProceed()) loadPage();
}
