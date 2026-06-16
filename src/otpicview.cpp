#include <QDebug>
#include <QSqlQuery>
#include <QSqlError>
#include <QHBoxLayout>
#include <QPushButton>
#include <QFile>
#include <QMessageBox>
#include "otpicview.h"
#include "otutils.h"
#include "otmainwindow.h"
#include "otsimplenavwidget.h"
#include "otnewpicdlg.h"
#include "oteditpicdlg.h"

OTPicView::OTPicView(QWidget* parent) : OTHtmlListView(parent)
{
    setupNavWidget();
    connect(m_Bridge, &OTListBridge::openTabRequested, this, &OTPicView::onOpenTab);
    connect(m_Bridge, &OTListBridge::editRequested,    this, &OTPicView::onEdit);
    connect(m_Bridge, &OTListBridge::deleteRequested,  this, &OTPicView::onDelete);
}
OTPicView::~OTPicView() {}

void OTPicView::setupNavWidget()
{
    m_NavWidget = new OTSimpleNavWidget(this);
    m_NavWidget->getWhatBox()->blockSignals(true);
    OTUtils::insertPhotoTypeChoice(m_NavWidget->getWhatBox());
    m_NavWidget->getWhatBox()->blockSignals(false);
    m_NavWidget->getSortBox()->blockSignals(true);
    m_NavWidget->getSortBox()->insertItem((int)kSortPicByTitle,   tr("title"));
    m_NavWidget->getSortBox()->insertItem((int)kSortPicByFileName,tr("file name"));
    m_NavWidget->getSortBox()->insertItem((int)kSortPicByRefName, tr("reference name"));
    m_NavWidget->getSortBox()->insertItem((int)kSortPicByDate,    tr("date"));
    m_NavWidget->getSortBox()->blockSignals(false);
    m_NavWidget->fillValues(OTUtils::picType, OTUtils::picSort,
                            OTUtils::picNum,  OTUtils::picStart, OTUtils::picAsc);
    m_NewButton = new QPushButton(tr("Add a picture"), this);
    QVBoxLayout* lay = qobject_cast<QVBoxLayout*>(layout());
    QHBoxLayout* top = new QHBoxLayout;
    top->addWidget(m_NavWidget, 1);
    top->addWidget(m_NewButton);
    lay->insertLayout(0, top);
    connect(m_NavWidget, SIGNAL(modified()), this, SLOT(loadPage()));
    connect(m_NewButton, &QPushButton::clicked, this, &OTPicView::newRecordSlot);
}

QString OTPicView::getQuerySentence()
{
    int si = m_NavWidget->getSortBox()->currentIndex();
    int fi = m_NavWidget->getWhatBox()->currentIndex();
    QString sel = "SELECT ttd_photos.photoId";
    if (si == kSortPicByRefName) {
        sel += ", CASE ttd_photos.kind ";
        if (fi == kAllPics || fi == kTreePics) sel += "WHEN 1 THEN ttd_trees.name ";
        if (fi == kAllPics || fi == kPotPics)  sel += "WHEN 2 THEN ttd_pots.name ";
        sel += "ELSE ttd_photos.title END AS thename";
    }
    QString from = " FROM ttd_photos";
    if (si == kSortPicByRefName) {
        if (fi == kAllPics || fi == kTreePics)
            from += " LEFT JOIN ttd_trees ON ttd_photos.kind=1 AND ttd_photos.refId=ttd_trees.treeId";
        if (fi == kAllPics || fi == kPotPics)
            from += " LEFT JOIN ttd_pots ON ttd_photos.kind=2 AND ttd_photos.refId=ttd_pots.potId";
    }
    QString where = (fi == kAllPics) ? " WHERE 1"
        : QString(" WHERE ttd_photos.kind=%1").arg(fi);
    QString order;
    switch (si) {
    case kSortPicByTitle:    order = " ORDER BY ttd_photos.title";     break;
    case kSortPicByFileName: order = " ORDER BY ttd_photos.file_name"; break;
    case kSortPicByRefName:  order = " ORDER BY thename";              break;
    case kSortPicByDate:     order = " ORDER BY ttd_photos.date";      break;
    default:                 order = " ORDER BY ttd_photos.title";
    }
    //if (!m_NavWidget->asc()) order += " DESC";
    return sel + from + where + order;
}

QString OTPicView::buildCardHtml(const QSqlQuery& q)
{
    int id = q.value(0).toInt();
    QString title, dateStr, fn;
    QSqlQuery d;
    d.exec("SELECT title,date,file_name FROM ttd_photos WHERE photoId='" + QString::number(id) + "'");
    if (d.next()) {
        title   = d.value(0).toString().toHtmlEscaped();
        dateStr = d.value(1).toDate().toString(QLocale().dateFormat(QLocale::ShortFormat));
        fn      = d.value(2).toString();
    }
    QString imgHtml;
    if (!fn.isEmpty())
        imgHtml = "<img src='ot2img://thumb/thu_" + fn + "' alt=''>";
    else
        imgHtml = "<div class='no-img'>&#128444;</div>";

    return QString(
        "<div class='card' ondblclick='if(bridge)bridge.openTab(%1)'>"
        "%2"
        "<div class='info'>"
        "<div class='title'>%3</div>"
        "<div class='sub'>%4</div>"
        "</div>"
        "<div class='actions'>"
        "<button class='abtn' onclick='event.stopPropagation();if(bridge)bridge.openTab(%1)'>%5</button>"
        "<button class='abtn' onclick='event.stopPropagation();if(bridge)bridge.edit(%1)'>%6</button>"
        "<button class='abtn danger' onclick='event.stopPropagation();if(bridge)bridge.del(%1)'>%7</button>"
        "</div></div>")
        .arg(id).arg(imgHtml).arg(title).arg(dateStr)
        .arg(tr("Full size")).arg(tr("Edit")).arg(tr("Delete"));
}

void OTPicView::newRecordSlot() {
    OTNewPicDlg dlg(kUnknownPicType, 0, 0);
    if (dlg.execAndProceed()) loadPage();
}
void OTPicView::onOpenTab(int id) {
    qWarning() << "OTPicView::onOpenTab called with id:" << id;
    OTUtils::getMainWindow()->picFullSizeNewTab(id);
}
void OTPicView::onEdit(int id) {
    OTEditPicDlg dlg(id);
    if (dlg.execAndProceed()) loadPage();
}
void OTPicView::onDelete(int id) { Q_UNUSED(id); loadPage(); }
