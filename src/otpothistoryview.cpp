/***************************************************************************
 *   Copyright (C) 2005 by A.Bertrand  alainbe@free.fr                    *
 *   Qt6 refactor : OTPotHistoryView — full HTML, no pagination            *
 ***************************************************************************/
#include <QDebug>
#include <QSqlError>
#include <QDate>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

#include "otpothistoryview.h"
#include "otutils.h"
#include "otnewpotdlg.h"
#include "otnewpicdlg.h"

OTPotHistoryView::OTPotHistoryView(int recordId, QWidget* parent)
    : QWidget(parent)
    , m_RecordId(recordId)
    , m_FilterIndex(0)
{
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
    m_Bridge  = new OTPotHistoryBridge(this);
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
    connect(m_Bridge, &OTPotHistoryBridge::picFullSizeRequested,
            this, &OTPotHistoryView::onPicFullSize);
    connect(m_Bridge, &OTPotHistoryBridge::openTreeHistoryRequested,
            this, &OTPotHistoryView::onOpenTreeHistory);
    connect(m_Bridge, &OTPotHistoryBridge::editPotRequested,
            this, &OTPotHistoryView::onEditPot);
    connect(m_Bridge, &OTPotHistoryBridge::newPictureRequested,
            this, &OTPotHistoryView::onNewPicture);

    loadPage();
}

OTPotHistoryView::~OTPotHistoryView() {}

void OTPotHistoryView::dbChangedSlot(bool) { loadPage(); }

void OTPotHistoryView::loadPage()
{
    // �crire dans un fichier temporaire pour autoriser l'acc�s aux fichiers locaux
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
QString OTPotHistoryView::getWhereClause1()
{
    return "FROM ttd_potevents WHERE ttd_potevents.potId="
           + QString::number(m_RecordId);
}

QString OTPotHistoryView::getWhereClause2()
{
    return "FROM ttd_photos WHERE ttd_photos.refId="
           + QString::number(m_RecordId)
           + " AND ttd_photos.kind=2";
}

// ── HTML ─────────────────────────────────────────────────────────────────────
QString OTPotHistoryView::htmlHeader()
{
    return QString(R"DELIM(<!DOCTYPE html>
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
.btn-ot{background:#eaf4ea;border:1px solid #a0c8a0;color:#2a6e2a;border-radius:6px;padding:5px 14px;font-size:12px;font-weight:600;cursor:pointer;}
.btn-ot:hover{background:#d0ead0;}
.tl-line{border-left:3px solid #a8d8a8;padding-left:16px;}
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
)DELIM");
}

QString OTPotHistoryView::htmlFooter()
{
    return "</body></html>";
}

QString OTPotHistoryView::buildPotInfoSection()
{
    QString potIdStr = QString::number(m_RecordId);
    QString sql = "SELECT * FROM ttd_pots WHERE potId='" + potIdStr + "'";
    QSqlQuery q;
    if (!q.exec(sql) || !q.next())
        return "<p class='empty'>Pot not found.</p>";

    QString name   = q.value(2).toString().toHtmlEscaped();
    QString date   = q.value(11).toDate().toString(
        QLocale().dateFormat(QLocale::ShortFormat));

    // Image
    QString imgHtml;
    QString fileName;
    OTUtils::getLastPotPic(m_RecordId, fileName);
    if (!fileName.isEmpty()) {
        QString path = "file://" + OTUtils::imDir + "/" + fileName;
        imgHtml = QString("<img class='main-pic' src='%1' alt=''>").arg(path);
    } else {
        imgHtml = "<div class='no-img'>🪴</div>";
    }

    // Champs
    QString fields;
    auto addField = [&](const QString& label, const QString& val) {
        if (!val.isEmpty())
            fields += "<div class='field'><b>" + label + "</b> " +
                      val.toHtmlEscaped() + "</div>";
    };
    addField(tr("Potter:"),  q.value(13).toString());
    addField(tr("Origin:"),  q.value(12).toString());
    addField(tr("Color:"),   q.value(9).toString());
    addField(tr("Date:"),    date);
    addField(tr("Length:"),  q.value(3).toString());
    addField(tr("Width:"),   q.value(4).toString());
    addField(tr("Depth:"),   q.value(5).toString());
    addField(tr("Volume:"),  q.value(6).toString());
    if (q.value(10).toInt() > 0)
        addField(tr("Price:"), q.value(10).toString());
    if (q.value(8).toBool())
        fields += "<div class='field'>✓ " + tr("Drainage holes") + "</div>";
    addField(tr("Notes:"),   q.value(14).toString());

    return "<div class='header-card'>"
           + imgHtml +
           "<div class='meta'>"
           "<h2>" + name + "</h2>"
           + fields +
           "<div class='actions'>"
           "<button class='btn' onclick='if(bridge)bridge.editPot()'>"
           + tr("Edit") + "</button>"
           "<button class='btn' onclick='if(bridge)bridge.newPicture()'>"
           + tr("Add picture") + "</button>"
           "</div>"
           "</div>"
           "</div>";
}

QString OTPotHistoryView::buildTimelineSection()
{
    QString sql;
    switch (m_FilterIndex) {
    default:
    case 0:
        sql = "SELECT potEventId AS id, 1 AS type, start_date AS thedate "
              + getWhereClause1()
              + " UNION ALL "
              + "SELECT photoId AS id, 2 AS type, date AS thedate "
              + getWhereClause2();
        break;
    case 1:
        sql = "SELECT potEventId AS id, 1 AS type, start_date AS thedate "
              + getWhereClause1();
        break;
    case 2:
        sql = "SELECT photoId AS id, 2 AS type, date AS thedate "
              + getWhereClause2();
        break;
    }
    sql += " ORDER BY thedate ASC";

    QSqlQuery q;
    QString html = "<div class='timeline'>";
    bool any = false;

    if (!q.exec(sql)) {
        qWarning() << "OTPotHistoryView SQL:" << q.lastError().text();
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
            // ── Pot event ──
            QSqlQuery pq;
            pq.exec("SELECT start_date, end_date, treeId FROM ttd_potevents "
                    "WHERE potEventId='" + QString::number(id) + "'");
            QString startDate, endDate, treeName, treeLink;
            int     treeId = 0;
            if (pq.next()) {
                startDate = pq.value(0).toDate().toString(
                    QLocale().dateFormat(QLocale::ShortFormat));
                endDate   = pq.value(1).toDate().toString(
                    QLocale().dateFormat(QLocale::ShortFormat));
                treeId = pq.value(2).toInt();
                if (treeId > 0) {
                    OTUtils::getTreeName(treeId, treeName);
                    treeLink = QString(
                        "<span class='tree-link' "
                        "onclick='if(bridge)bridge.openTreeHistory(%1)'>%2</span>")
                        .arg(treeId)
                        .arg(treeName.toHtmlEscaped());
                }
            }

            QString period;
            if (!endDate.isEmpty() && endDate != "00/00/0000")
                period = tr("From") + " " + startDate + " " + tr("to") + " " + endDate;
            else
                period = tr("Since") + " " + startDate;

            QString content = "<div class='tl-date'>🪴 " + period + "</div>";
            if (!treeLink.isEmpty())
                content += "<div class='tl-notes'>" + tr("Tree:") + " " + treeLink + "</div>";

            html += "<div class='tl-item potevent'>" + content + "</div>";
        }
    }

    if (!any)
        html += "<p class='empty'>" + tr("No records.") + "</p>";

    html += "</div>";
    return html;
}

QString OTPotHistoryView::buildHtml()
{
    return htmlHeader()
           + buildPotInfoSection()
           + buildTimelineSection()
           + htmlFooter();
}

// ── Slots actions ────────────────────────────────────────────────────────────
void OTPotHistoryView::onPicFullSize(int picId)
{
    emit picFullSizeNewTabSig(picId);
}

void OTPotHistoryView::onOpenTreeHistory(int treeId)
{
    emit treeHistoryNewTabSig(treeId);
}

void OTPotHistoryView::onEditPot()
{
    OTNewPotDlg dlg(m_RecordId);
    if (dlg.execAndProceed()) loadPage();
}

void OTPotHistoryView::onNewPicture()
{
    OTNewPicDlg dlg(kPotPicType, m_RecordId, this);
    if (dlg.execAndProceed()) loadPage();
}
