/***************************************************************************
 *   Copyright (C) 2005 by A.Bertrand  alainbe@free.fr                    *
 *   Qt6 refactor : OTTreeHistoryView — full HTML, no pagination           *
 ***************************************************************************/
#include <QDebug>
#include <QSqlError>
#include <QDate>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

#include "ottreehistoryview.h"
#include "otutils.h"
#include "otnewtreedlg.h"
#include "otnewpicdlg.h"
#include "otneweventdlg.h"

OTTreeHistoryView::OTTreeHistoryView(int treeId, QWidget* parent)
    : QWidget(parent)
    , m_RecordId(treeId)
    , m_FilterIndex(0)
{
    OTUtils::buildTreeAncestors(m_TreeAncestors, m_RecordId);

    // ── Panneau filtre ───────────────────────────────────────────────────
    m_FilterBox = new QComboBox(this);
    m_FilterBox->addItem(tr("All"),      0);
    m_FilterBox->addItem(tr("Events"),   1);
    m_FilterBox->addItem(tr("Pictures"), 2);

    QHBoxLayout* topLayout = new QHBoxLayout;
    topLayout->addWidget(new QLabel(tr("Show:"), this));
    topLayout->addWidget(m_FilterBox);
    topLayout->addStretch();

    // ── WebEngineView ────────────────────────────────────────────────────
    m_WebView = new QWebEngineView(this);
    m_Channel = new QWebChannel(this);
    m_Bridge  = new OTTreeHistoryBridge(this);
    m_Channel->registerObject("bridge", m_Bridge);
    m_WebView->page()->setWebChannel(m_Channel);

    // ── Layout ───────────────────────────────────────────────────────────
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    mainLayout->addLayout(topLayout);
    mainLayout->addWidget(m_WebView, 1);
    setLayout(mainLayout);

    // ── Connexions ───────────────────────────────────────────────────────
    connect(m_FilterBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this](int idx){ m_FilterIndex = idx; loadPage(); });
    connect(m_Bridge, &OTTreeHistoryBridge::picFullSizeRequested,
            this, &OTTreeHistoryView::onPicFullSize);
    connect(m_Bridge, &OTTreeHistoryBridge::editTreeRequested,
            this, &OTTreeHistoryView::onEditTree);
    connect(m_Bridge, &OTTreeHistoryBridge::newEventRequested,
            this, &OTTreeHistoryView::onNewEvent);
    connect(m_Bridge, &OTTreeHistoryBridge::newPictureRequested,
            this, &OTTreeHistoryView::onNewPicture);

    loadPage();
}

OTTreeHistoryView::~OTTreeHistoryView() {}

void OTTreeHistoryView::dbChangedSlot(bool) { loadPage(); }

void OTTreeHistoryView::loadPage()
{
    m_WebView->setHtml(buildHtml(), QUrl("qrc:/"));
}

// ── SQL helpers ──────────────────────────────────────────────────────────────
QString OTTreeHistoryView::getWhereClause1()
{
    QString result, orStr = " ";
    result = " FROM ttd_events WHERE ";
    for (const OTTreePeriod& p : m_TreeAncestors) {
        QString start  = p.start.toString(Qt::ISODate);
        QString end    = p.end.toString(Qt::ISODate);
        QString treeId = QString::number(p.treeId);
        result += orStr + "("
            "ttd_events.treeId=" + treeId +
            " AND ttd_events.done_date!=\"0000-00-00\""
            " AND ttd_events.done_date<=\"" + end + "\""
            " AND ttd_events.done_date>=\"" + start + "\")";
        orStr = " OR ";
    }
    return result;
}

QString OTTreeHistoryView::getWhereClause2()
{
    QString result, orStr = " ";
    result = " FROM ttd_photos WHERE ";
    for (const OTTreePeriod& p : m_TreeAncestors) {
        QString start  = p.start.toString(Qt::ISODate);
        QString end    = p.end.toString(Qt::ISODate);
        QString treeId = QString::number(p.treeId);
        result += orStr + "(ttd_photos.kind=1 AND ttd_photos.refId=" + treeId +
                  " AND ttd_photos.date<=\"" + end + "\""
                  " AND ttd_photos.date>=\"" + start + "\")";
        orStr = " OR ";
    }
    return result;
}

// ── Génération HTML ──────────────────────────────────────────────────────────
QString OTTreeHistoryView::htmlHeader()
{
    return R"(<!DOCTYPE html>
<html><head>
<meta charset="utf-8">
<script src="qrc:///qtwebchannel/qwebchannel.js"></script>
<style>
  * { box-sizing: border-box; margin: 0; padding: 0; }
  body { font-family: system-ui, sans-serif; font-size: 13px;
         background: #f5f4f0; color: #222; padding: 10px; }

  /* ── Fiche arbre ── */
  .tree-header {
    display: flex; gap: 16px; background: white;
    border: 1px solid #ddd; border-radius: 8px;
    padding: 14px; margin-bottom: 16px; align-items: flex-start;
  }
  .tree-header img {
    width: 120px; height: 120px; object-fit: cover;
    border-radius: 6px; flex-shrink: 0;
  }
  .tree-header .no-img {
    width: 120px; height: 120px; background: #eee;
    border-radius: 6px; display: flex; align-items: center;
    justify-content: center; font-size: 40px; color: #aaa; flex-shrink: 0;
  }
  .tree-header .meta { flex: 1; }
  .tree-header h2 { font-size: 16px; margin-bottom: 6px; }
  .tree-header .field { font-size: 12px; color: #555; margin-bottom: 3px; }
  .tree-header .actions { display: flex; gap: 8px; margin-top: 10px; flex-wrap: wrap; }
  .btn {
    background: #f0eaf8; border: 1px solid #c8b0e8; color: #5B3A8B;
    border-radius: 5px; padding: 5px 12px; font-size: 12px;
    cursor: pointer; font-weight: 600;
  }
  .btn:hover { background: #e0d0f4; }

  /* ── Timeline ── */
  .timeline { position: relative; padding-left: 30px; }
  .timeline::before {
    content: ""; position: absolute; left: 10px; top: 0; bottom: 0;
    width: 2px; background: #d0c8e0;
  }
  .tl-item {
    position: relative; margin-bottom: 14px;
    background: white; border: 1px solid #e0d8cc;
    border-radius: 8px; padding: 10px 12px;
  }
  .tl-item::before {
    content: ""; position: absolute; left: -24px; top: 14px;
    width: 10px; height: 10px; border-radius: 50%;
    border: 2px solid white;
  }
  .tl-item.event::before { background: #7B5CB8; }
  .tl-item.pic::before   { background: #5a9; }
  .tl-item .date  { font-size: 11px; color: #888; margin-bottom: 4px; }
  .tl-item .title { font-weight: 600; font-size: 13px; margin-bottom: 4px; }
  .tl-item .notes { font-size: 12px; color: #555; margin-top: 4px; }
  .tl-item img {
    max-width: 160px; max-height: 120px; object-fit: cover;
    border-radius: 5px; margin-top: 6px; cursor: pointer;
  }
  .empty { color: #999; font-style: italic; padding: 20px; }
</style>
</head>
<body>
<script>
var bridge = null;
new QWebChannel(qt.webChannelTransport, function(ch) {
    bridge = ch.objects.bridge;
});
</script>
)";
}

QString OTTreeHistoryView::htmlFooter()
{
    return "</body></html>";
}

QString OTTreeHistoryView::buildTreeInfoSection()
{
    QString treeIdStr = QString::number(m_RecordId);
    QString sql = "SELECT * FROM ttd_trees WHERE treeId='" + treeIdStr + "'";
    QSqlQuery q;
    if (!q.exec(sql) || !q.next())
        return "<p class='empty'>Tree not found.</p>";

    QString name       = q.value(2).toString().toHtmlEscaped();
    int     speciesId  = q.value(3).toInt();
    QString style, origin, speciesName;
    OTUtils::getStyle(q.value(5).toInt(), style);
    OTUtils::getOrigin(q.value(6).toInt(), origin);
    OTUtils::getSpeciesFullName(speciesId, speciesName);

    QString age;
    int nage = QDate::currentDate().year() - q.value(9).toDate().year();
    nage    += q.value(10).toInt();
    age      = QString::number(nage) + " " + tr("years");

    QString date = q.value(9).toDate().toString(
        QLocale().dateFormat(QLocale::ShortFormat));

    // Image principale
    QString imgHtml;
    QString fileName;
    OTUtils::getLastTreePic(m_RecordId, fileName);
    if (!fileName.isEmpty()) {
        QString path = "file://" + OTUtils::thumbDir + "/thu_" + fileName;
        imgHtml = QString("<img src=\"%1\" alt=\"\">").arg(path);
    } else {
        imgHtml = "<div class=\"no-img\">🌳</div>";
    }

    // Champs optionnels
    QString fields;
    auto addField = [&](const QString& label, const QString& val) {
        if (!val.isEmpty())
            fields += "<div class='field'><b>" + label + "</b> " +
                      val.toHtmlEscaped() + "</div>";
    };
    addField(tr("Species:"),   speciesName);
    addField(tr("Style:"),     style);
    addField(tr("Origin:"),    origin);
    addField(tr("Since:"),     date);
    addField(tr("Age:"),       age);
    addField(tr("Donator:"),   q.value(8).toString());
    addField(tr("Place:"),     q.value(7).toString());
    if (q.value(11).toInt() > 0)
        addField(tr("Price:"), q.value(11).toString());
    addField(tr("Notes:"),     q.value(13).toString());

    return "<div class='tree-header'>"
           + imgHtml +
           "<div class='meta'>"
           "<h2>" + name + "</h2>"
           + fields +
           "<div class='actions'>"
           "<button class='btn' onclick='if(bridge)bridge.editTree()'>"
           + tr("Edit") + "</button>"
           "<button class='btn' onclick='if(bridge)bridge.newEvent()'>"
           + tr("Add event") + "</button>"
           "<button class='btn' onclick='if(bridge)bridge.newPicture()'>"
           + tr("Add picture") + "</button>"
           "</div>"
           "</div>"
           "</div>";
}

QString OTTreeHistoryView::buildTimelineSection()
{
    // Construire la requête selon le filtre
    QString sql;
    switch (m_FilterIndex) {
    default:
    case 0: // all
        sql = "SELECT eventId AS id, 1 AS type, done_date AS thedate "
              + getWhereClause1()
              + " UNION ALL "
              + "SELECT photoId AS id, 2 AS type, date AS thedate "
              + getWhereClause2();
        break;
    case 1: // events only
        sql = "SELECT eventId AS id, 1 AS type, done_date AS thedate "
              + getWhereClause1();
        break;
    case 2: // pics only
        sql = "SELECT photoId AS id, 2 AS type, date AS thedate "
              + getWhereClause2();
        break;
    }
    sql += " ORDER BY thedate ASC";

    QSqlQuery q;
    QString html = "<div class='timeline'>";
    bool any = false;

    if (!q.exec(sql)) {
        qWarning() << "OTTreeHistoryView SQL:" << q.lastError().text();
        return "<p class='empty'>Query error.</p>";
    }

    while (q.next()) {
        any = true;
        int     id   = q.value(0).toInt();
        int     type = q.value(1).toInt();
        QString date = q.value(2).toDate().toString(
            QLocale().dateFormat(QLocale::ShortFormat));

        if (type == 2) {
            // ── Photo ──
            QSqlQuery pq;
            pq.exec("SELECT title, file_name, notes FROM ttd_photos "
                    "WHERE photoId='" + QString::number(id) + "'");
            QString title, fname, notes;
            if (pq.next()) {
                title = pq.value(0).toString().toHtmlEscaped();
                fname = pq.value(1).toString();
                notes = pq.value(2).toString().toHtmlEscaped();
            }
            QString imgHtml;
            if (!fname.isEmpty()) {
                QString path = "file://" + OTUtils::thumbDir + "/thu_" + fname;
                imgHtml = QString(
                    "<img src='%1' alt='' onclick='if(bridge)bridge.picFullSize(%2)'"
                    " title='%3'>")
                    .arg(path).arg(id).arg(tr("Open full size"));
            }
            html += "<div class='tl-item pic'>"
                    "<div class='date'>📷 " + date + "</div>"
                    "<div class='title'>" + title + "</div>"
                    + imgHtml +
                    (notes.isEmpty() ? "" : "<div class='notes'>" + notes + "</div>") +
                    "</div>";
        } else {
            // ── Événement ──
            QSqlQuery eq;
            eq.exec("SELECT event_kind, planned_date, done_date, notes "
                    "FROM ttd_events WHERE eventId='" + QString::number(id) + "'");
            QString kindName, plannedDate, notes;
            if (eq.next()) {
                OTUtils::getEventTypeName(eq.value(0).toInt(), kindName);
                plannedDate = eq.value(1).toDate().toString(
                    QLocale().dateFormat(QLocale::ShortFormat));
                notes = eq.value(3).toString().toHtmlEscaped();
            }
            html += "<div class='tl-item event'>"
                    "<div class='date'>📅 " + tr("Done:") + " " + date
                    + (plannedDate.isEmpty() ? "" : " | " + tr("Planned:") + " " + plannedDate)
                    + "</div>"
                    "<div class='title'>" + kindName.toHtmlEscaped() + "</div>"
                    + (notes.isEmpty() ? "" : "<div class='notes'>" + notes + "</div>") +
                    "</div>";
        }
    }

    if (!any)
        html += "<p class='empty'>" + tr("No records.") + "</p>";

    html += "</div>"; // timeline
    return html;
}

QString OTTreeHistoryView::buildHtml()
{
    return htmlHeader()
           + buildTreeInfoSection()
           + buildTimelineSection()
           + htmlFooter();
}

// ── Slots actions ────────────────────────────────────────────────────────────
void OTTreeHistoryView::onPicFullSize(int picId)
{
    emit picFullSizeNewTabSig(picId);
}

void OTTreeHistoryView::onEditTree()
{
    OTNewTreeDlg dlg(m_RecordId, OTNewTreeDlg::EditTree);
    if (dlg.execAndProceed()) loadPage();
}

void OTTreeHistoryView::onNewEvent()
{
    OTNewEventDlg dlg(0, m_RecordId, this);
    if (dlg.execAndProceed()) loadPage();
}

void OTTreeHistoryView::onNewPicture()
{
    OTNewPicDlg dlg(kTreePicType, m_RecordId, this);
    if (dlg.execAndProceed()) loadPage();
}
