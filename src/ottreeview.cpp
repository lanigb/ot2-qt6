#include <QDebug>
#include <QSqlQuery>
#include <QSqlError>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include "ottreeview.h"
#include "otutils.h"
#include "otmainwindow.h"
#include "otsimplenavwidget.h"
#include "otnewtreedlg.h"
#include "otnewpicdlg.h"
#include "otneweventdlg.h"

OTTreeView::OTTreeView(QWidget* parent) : OTHtmlListView(parent)
{
    setupNavWidget();
    connect(m_Bridge, &OTListBridge::openTabRequested,  this, &OTTreeView::onOpenTab);
    connect(m_Bridge, &OTListBridge::editRequested,     this, &OTTreeView::onEdit);
    connect(m_Bridge, &OTListBridge::deleteRequested,   this, &OTTreeView::onDelete);
    connect(m_Bridge, &OTListBridge::addPicRequested,   this, &OTTreeView::onAddPic);
    connect(m_Bridge, &OTListBridge::addEventRequested, this, &OTTreeView::onAddEvent);
}
OTTreeView::~OTTreeView() {}

void OTTreeView::setupNavWidget()
{
    m_NavWidget = new OTSimpleNavWidget(this);
    m_NavWidget->getWhatBox()->blockSignals(true);
    OTUtils::insertTreeType(m_NavWidget->getWhatBox());
    m_NavWidget->getWhatBox()->blockSignals(false);
    m_NavWidget->getSortBox()->blockSignals(true);
    m_NavWidget->getSortBox()->insertItem((int)kSortTreeByName,         tr("name"));
    m_NavWidget->getSortBox()->insertItem((int)kSortTreeBySpeciesLName, tr("species (latin name)"));
    m_NavWidget->getSortBox()->insertItem((int)kSortTreeBySpeciesCName, tr("species (common name)"));
    m_NavWidget->getSortBox()->insertItem((int)kSortTreeByDate,         tr("date"));
    m_NavWidget->getSortBox()->blockSignals(false);
    m_NavWidget->fillValues(OTUtils::treeType, OTUtils::treeSort,
                            OTUtils::treeNum,  OTUtils::treeStart, OTUtils::treeAsc);
    m_NewButton = new QPushButton(tr("Add a tree"), this);
    // Ins√©rer navWidget et bouton au-dessus du WebView
    QVBoxLayout* lay = qobject_cast<QVBoxLayout*>(layout());
    QHBoxLayout* top = new QHBoxLayout;
    top->addWidget(m_NavWidget, 1);
    top->addWidget(m_NewButton);
    lay->insertLayout(0, top);
    connect(m_NavWidget, SIGNAL(modified()), this, SLOT(loadPage()));
    connect(m_NewButton, &QPushButton::clicked, this, &OTTreeView::newRecordSlot);
}

void OTTreeView::reinitNavWidget()
{
    // Recharger les types d'arbres depuis la DB
    m_NavWidget->getWhatBox()->blockSignals(true);
    OTUtils::insertTreeType(m_NavWidget->getWhatBox());
    m_NavWidget->getWhatBox()->blockSignals(false);
    // Restaurer la sÈlection sauvegardÈe
    int t = OTUtils::treeType;
    if (t >= 0 && t < m_NavWidget->getWhatBox()->count())
        m_NavWidget->getWhatBox()->setCurrentIndex(t);
}

QString OTTreeView::getQuerySentence()
{
    QString sel = "SELECT ttd_trees.treeId";
    QString from = " FROM ttd_trees";
    int si = m_NavWidget->getSortBox()->currentIndex();
    if (si == kSortTreeBySpeciesLName || si == kSortTreeBySpeciesCName)
        from += ",ttd_species";
    QString where;
    int fi = m_NavWidget->getWhatBox()->currentIndex();
    if (fi == 0) where = " WHERE 1";
    else { QString n; n.setNum(fi+1); where = " WHERE ttd_trees.status=" + n; }
    if (si == kSortTreeBySpeciesLName || si == kSortTreeBySpeciesCName)
        where += " AND ttd_trees.species=ttd_species.speciesId";
    QString order;
    switch (si) {
    default:
    case kSortTreeByName:        order = " ORDER BY ttd_trees.name"; break;
    case kSortTreeBySpeciesLName:order = " ORDER BY ttd_species.genus,ttd_species.species,ttd_species.variety"; break;
    case kSortTreeBySpeciesCName:order = " ORDER BY ttd_species." + OTUtils::lang; break;
    case kSortTreeByDate:        order = " ORDER BY ttd_trees.origin_date"; break;
    }
    //if (!m_NavWidget->asc()) order += " DESC";
    return sel + from + where + order;
}

QString OTTreeView::buildCardHtml(const QSqlQuery& q)
{
    int id = q.value(0).toInt();
    QString name, specName, dateStr;
    QSqlQuery d;
    d.exec("SELECT name,species,origin_date FROM ttd_trees WHERE treeId='" + QString::number(id) + "'");
    if (d.next()) {
        name = d.value(0).toString().toHtmlEscaped();
        int si = m_NavWidget->getSortBox()->currentIndex();
        switch (si) {
        case kSortTreeBySpeciesLName: OTUtils::getSpeciesLatinName (d.value(1).toInt(), specName); break;
        case kSortTreeBySpeciesCName: OTUtils::getSpeciesCommonName(d.value(1).toInt(), specName); break;
        default:                      OTUtils::getSpeciesFullName  (d.value(1).toInt(), specName); break;
        }
        dateStr = d.value(2).toDate().toString(QLocale().dateFormat(QLocale::ShortFormat));
    }
    QString imgHtml;
    QString fn;
    OTUtils::getLastTreePic(id, fn);
    if (!fn.isEmpty())
        imgHtml = "<img src='file://" + OTUtils::thumbDir + "/thu_" + fn + "' alt=''>";
    else
        imgHtml = "<div class='no-img'>&#127795;</div>";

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
        "<button class='abtn' onclick='event.stopPropagation();if(bridge)bridge.addEvent(%1)'>%9</button>"
        "<button class='abtn danger' onclick='event.stopPropagation();if(bridge)bridge.del(%1)'>%10</button>"
        "</div></div>")
        .arg(id).arg(imgHtml).arg(name)
        .arg(specName.toHtmlEscaped()).arg(dateStr)
        .arg(tr("History")).arg(tr("Edit"))
        .arg(tr("Add pic")).arg(tr("Add event")).arg(tr("Delete"));
}

void OTTreeView::newRecordSlot() {
    OTNewTreeDlg dlg(OTNewTreeDlg::NewTree, this);
    if (dlg.execAndProceed()) loadPage();
}
void OTTreeView::onOpenTab(int id) { OTUtils::getMainWindow()->treeHistoryNewTab(id); }
void OTTreeView::onEdit(int id) {
    OTNewTreeDlg dlg(id, OTNewTreeDlg::EditTree);
    if (dlg.execAndProceed()) loadPage();
}
void OTTreeView::onDelete(int id) {
    OTNewTreeDlg dlg(id, OTNewTreeDlg::DeleteTree);
    if (dlg.execAndProceed()) loadPage();
}
void OTTreeView::onAddPic(int id) {
    OTNewPicDlg dlg(kTreePicType, id, this);
    if (dlg.execAndProceed()) loadPage();
}
void OTTreeView::onAddEvent(int id) {
    OTNewEventDlg dlg(0, id, this);
    if (dlg.execAndProceed()) loadPage();
}
