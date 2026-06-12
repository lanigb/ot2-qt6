#include <QDebug>
#include <QSqlQuery>
#include <QSqlError>
#include <QDate>
#include <QHBoxLayout>
#include <QPushButton>
#include <QMessageBox>
#include <QCoreApplication>
#include "oteventview.h"
#include "otutils.h"
#include "otmainwindow.h"
#include "otsimplenavwidget.h"
#include "otneweventdlg.h"
#include "otupdatetreehistoryevent.h"

OTEventView::OTEventView(QWidget* parent) : OTHtmlListView(parent)
{
    setupNavWidget();
    connect(m_Bridge, &OTListBridge::openTabRequested,   this, &OTEventView::onOpenTab);
    connect(m_Bridge, &OTListBridge::editRequested,      this, &OTEventView::onEdit);
    connect(m_Bridge, &OTListBridge::deleteRequested,    this, &OTEventView::onDelete);
    connect(m_Bridge, &OTListBridge::closeEventRequested,this, &OTEventView::onCloseEvent);
}
OTEventView::~OTEventView() {}

void OTEventView::setupNavWidget()
{
    m_NavWidget = new OTSimpleNavWidget(this);
    m_NavWidget->getWhatBox()->blockSignals(true);
    m_NavWidget->getWhatBox()->insertItem((int)kAllEvents,      tr("all events"));
    m_NavWidget->getWhatBox()->insertItem((int)kTodoEvents,     tr("to do events"));
    m_NavWidget->getWhatBox()->insertItem((int)kDoneEvents,     tr("done events"));
    m_NavWidget->getWhatBox()->insertItem((int)kImminentEvents, tr("imminent events"));
    m_NavWidget->getWhatBox()->blockSignals(false);
    m_NavWidget->getSortBox()->blockSignals(true);
    m_NavWidget->getSortBox()->insertItem((int)kSortEventByTreeName,    tr("name"));
    m_NavWidget->getSortBox()->insertItem((int)kSortEventBySpeciesLName,tr("species (latin name)"));
    m_NavWidget->getSortBox()->insertItem((int)kSortEventBySpeciesCName,tr("species (common name)"));
    m_NavWidget->getSortBox()->insertItem((int)kSortEventByDate,        tr("date"));
    m_NavWidget->getSortBox()->blockSignals(false);
    m_NavWidget->fillValues(OTUtils::eventType, OTUtils::eventSort,
                            OTUtils::eventNum,  OTUtils::eventStart, OTUtils::eventAsc);
    m_NewButton = new QPushButton(tr("Add an event"), this);
    QVBoxLayout* lay = qobject_cast<QVBoxLayout*>(layout());
    QHBoxLayout* top = new QHBoxLayout;
    top->addWidget(m_NavWidget, 1);
    top->addWidget(m_NewButton);
    lay->insertLayout(0, top);
    connect(m_NavWidget, SIGNAL(modified()), this, SLOT(loadPage()));
    connect(m_NewButton, &QPushButton::clicked, this, &OTEventView::newRecordSlot);
}

QString OTEventView::getQuerySentence()
{
    int si = m_NavWidget->getSortBox()->currentIndex();
    int fi = m_NavWidget->getWhatBox()->currentIndex();

    QString from = "FROM ttd_events";
    switch (si) {
    default:
    case kSortEventByTreeName:
        from += " LEFT JOIN ttd_trees ON ttd_events.treeId=ttd_trees.treeId"; break;
    case kSortEventBySpeciesLName:
    case kSortEventBySpeciesCName:
        from += " LEFT JOIN ttd_trees ON ttd_events.treeId=ttd_trees.treeId"
                " LEFT JOIN ttd_species ON ttd_trees.species=ttd_species.speciesId"; break;
    case kSortEventByDate: break;
    }

    QString where;
    switch (fi) {
    default:
    case kAllEvents:      where = "WHERE 1"; break;
    case kTodoEvents:     where = "WHERE ttd_events.done_date='0000-00-00'"; break;
    case kDoneEvents:     where = "WHERE ttd_events.done_date!='0000-00-00'"; break;
    case kImminentEvents: {
        QDate d = QDate::currentDate().addMonths(1);
        where = "WHERE (ttd_events.done_date='0000-00-00'"
                " AND ttd_events.planned_date<='" + d.toString(Qt::ISODate) + "')"; break;
    }
    }

    int kind = 0;  // eventKind filter removed with OTNavWidget
    if (kind > 0) { QString k; k.setNum(kind); where += " AND ttd_events.event_kind=" + k; }

    QString order;
    switch (si) {
    default:
    case kSortEventByTreeName:    order = "ORDER BY ttd_trees.name"; break;
    case kSortEventBySpeciesLName:order = "ORDER BY ttd_species.genus,ttd_species.species,ttd_species.variety"; break;
    case kSortEventBySpeciesCName:order = "ORDER BY ttd_species." + OTUtils::lang; break;
    case kSortEventByDate:
        order = (fi == kDoneEvents) ? "ORDER BY ttd_events.done_date"
                                    : "ORDER BY ttd_events.planned_date"; break;
    }
    //if (!m_NavWidget->asc()) order += " DESC";
    return "SELECT ttd_events.eventId " + from + " " + where + " " + order;
}

QString OTEventView::buildCardHtml(const QSqlQuery& q)
{
    int id = q.value(0).toInt();
    QString kindName, treeName, plannedStr, doneStr, notes;
    QSqlQuery d;
    d.exec("SELECT event_kind,planned_date,done_date,notes,treeId FROM ttd_events"
           " WHERE eventId='" + QString::number(id) + "'");
    bool isDone = false;
    if (d.next()) {
        OTUtils::getEventTypeName(d.value(0).toInt(), kindName);
        plannedStr = d.value(1).toDate().toString(QLocale().dateFormat(QLocale::ShortFormat));
        QDate done = d.value(2).toDate();
        isDone = done.isValid() && done.year() > 1;
        if (isDone) doneStr = done.toString(QLocale().dateFormat(QLocale::ShortFormat));
        notes = d.value(3).toString().toHtmlEscaped();
        OTUtils::getTreeName(d.value(4).toInt(), treeName);
    }

    QString css = isDone ? "evt-item done" : "evt-item";
    QString dateInfo = isDone
        ? tr("Done: ") + doneStr
        : tr("Planned: ") + plannedStr;

    QString closeBtn;
    if (!isDone)
        closeBtn = QString("<button class='abtn' onclick='event.stopPropagation();"
                           "if(bridge)bridge.closeEvt(%1)'>%2</button>")
                   .arg(id).arg(tr("Close"));

    return QString(
        "<div class='%1'>"
        "<strong>%2</strong> &mdash; <em>%3</em>"
        "<div style='font-size:12px;color:#555;margin-top:3px'>%4</div>"
        "<div style='font-size:11px;color:#888;margin-top:2px'>%5</div>"
        "<div class='evt-actions'>"
        "<button class='abtn' onclick='event.stopPropagation();if(bridge)bridge.openTab(%6)'>%7</button>"
        "<button class='abtn' onclick='event.stopPropagation();if(bridge)bridge.edit(%6)'>%8</button>"
        "%9"
        "<button class='abtn danger' onclick='event.stopPropagation();if(bridge)bridge.del(%6)'>%10</button>"
        "</div></div>")
        .arg(css)
        .arg(treeName.toHtmlEscaped())
        .arg(kindName.toHtmlEscaped())
        .arg(dateInfo)
        .arg(notes)
        .arg(id)
        .arg(tr("Tree history"))
        .arg(tr("Edit"))
        .arg(closeBtn)
        .arg(tr("Delete"));
}

void OTEventView::newRecordSlot() {
    OTNewEventDlg dlg;
    if (dlg.execAndProceed()) loadPage();
}
void OTEventView::onOpenTab(int id) {
    int treeId = OTUtils::getEventTarget(id);
    if (treeId > 0) OTUtils::getMainWindow()->treeHistoryNewTab(treeId);
}
void OTEventView::onEdit(int id) {
    OTNewEventDlg dlg(id);
    if (dlg.execAndProceed()) loadPage();
}
void OTEventView::onDelete(int id) {
    int r = QMessageBox::warning(this, "", tr("Do you really want to suppress this event?"),
                                 QMessageBox::Yes, QMessageBox::No);
    if (r == QMessageBox::Yes) {
        int targetId = OTUtils::getEventTarget(id);
        QSqlQuery q;
        q.exec(QString("DELETE FROM ttd_events WHERE eventId='%1'").arg(id));
        OTDeleteTreeEventEvent* ev = new OTDeleteTreeEventEvent(id, targetId);
        QCoreApplication::postEvent(OTUtils::getMainWindow(), ev);
        loadPage();
    }
}
void OTEventView::onCloseEvent(int id) {
    QDate today = QDate::currentDate();
    int r = QMessageBox::question(this, tr("Confirm"),
        tr("Close this event with today's date (%1)?")
            .arg(today.toString(QLocale().dateFormat(QLocale::ShortFormat))),
        QMessageBox::Yes, QMessageBox::No);
    if (r == QMessageBox::Yes) {
        QSqlQuery q;
        q.exec(QString("UPDATE ttd_events SET done_date='%1' WHERE eventId='%2'")
               .arg(today.toString(Qt::ISODate)).arg(id));
        loadPage();
    }
}
