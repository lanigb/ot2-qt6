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
    delete m_TempFile;
    m_TempFile = new QTemporaryFile(
        QDir::tempPath() + "/ot2_XXXXXX.html", this);
    m_TempFile->setAutoRemove(true);
    if (m_TempFile->open()) {
        QTextStream out(m_TempFile);
        out << buildHtml();
        m_TempFile->flush();
        m_TempFile->close();
        m_WebView->load(QUrl::fromLocalFile(m_TempFile->fileName()));
    }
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
    return R"DELIM(<!DOCTYPE html>
<html lang="fr"><head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<link rel="stylesheet" href="https://cdn.jsdelivr.net/npm/bootstrap@5.3.3/dist/css/bootstrap.min.css" crossorigin="anonymous">
<script src="qrc:///qtwebchannel/qwebchannel.js"></script>
<style>
body{background:#f2f0eb;padding:12px;font-size:13px;}
.header-card{background:white;border-radius:10px;border:1px solid #ddd;padding:16px;margin-bottom:18px;box-shadow:0 1px 4px rgba(0,0,0,.07);}
.header-card img.main-pic{width:100%;max-height:420px;object-fit:contain;border-radius:8px;display:block;}
.header-card .no-img{width:100%;height:180px;background:#ede8e0;border-radius:8px;display:flex;align-items:center;justify-content:center;font-size:48px;color:#bbb;}
.header-card h2{font-size:17px;font-weight:700;margin-bottom:8px;}
.field{font-size:12px;color:#555;margin-bottom:4px;}
.field b{color:#333;}
.btn-ot{background:#f0eaf8;border:1px solid #c8b0e8;color:#5B3A8B;border-radius:6px;padding:5px 14px;font-size:12px;font-weight:600;cursor:pointer;}
.btn-ot:hover{background:#e0d0f4;}
.tl-line{border-left:3px solid #c8b8e8;padding-left:16px;}
.tl-item{background:white;border:1px solid #e8e4de;border-radius:8px;padding:10px 12px;margin-bottom:12px;box-shadow:0 1px 3px rgba(0,0,0,.04);}
.tl-date{font-size:11px;color:#999;font-weight:500;margin-bottom:4px;}
.tl-title{font-weight:600;font-size:13px;color:#222;margin-bottom:4px;}
.tl-notes{font-size:12px;color:#666;margin-top:4px;}
.tl-img{width:100%;max-height:33vh;object-fit:contain;border-radius:6px;cursor:pointer;border:1px solid #ddd;display:block;margin-top:8px;transition:transform .15s,box-shadow .15s;}
.tl-img:hover{transform:scale(1.02);box-shadow:0 3px 10px rgba(0,0,0,.2);}
.tree-link{color:#5B3A8B;cursor:pointer;text-decoration:underline;}
.empty{color:#aaa;font-style:italic;padding:20px 0;text-align:center;}
</style></head><body>
<script>
document.addEventListener('contextmenu',function(e){e.preventDefault();});
var bridge=null;
new QWebChannel(qt.webChannelTransport,function(ch){bridge=ch.objects.bridge;});
</script>
)DELIM";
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
        QString path = "file://" + OTUtils::imDir + "/" + fileName;
        imgHtml = QString("<img class=\"main-pic\" src=\"%1\" alt=\"\">").arg(path);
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

    return "<div class='header-card'>"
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
                QString path = "file://" + OTUtils::imDir + "/" + fname;
                imgHtml = QString(
                    "<img class='tl-img' src='%1' alt='' onclick='if(bridge)bridge.picFullSize(%2)'"
                    " title='%3'>")
                    .arg(path).arg(id).arg(tr("Open full size"));
            }
            html += "<div class='tl-item pic'>"
                    "<div class='tl-date'>📷 " + date + "</div>"
                    "<div class='tl-title'>" + title + "</div>"
                    + imgHtml +
                    (notes.isEmpty() ? "" : "<div class='tl-notes'>" + notes + "</div>") +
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
                    "<div class='tl-date'>📅 " + tr("Done:") + " " + date
                    + (plannedDate.isEmpty() ? "" : " | " + tr("Planned:") + " " + plannedDate)
                    + "</div>"
                    "<div class='tl-title'>" + kindName.toHtmlEscaped() + "</div>"
                    + (notes.isEmpty() ? "" : "<div class='tl-notes'>" + notes + "</div>") +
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
