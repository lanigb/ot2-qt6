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
    m_WebView->setHtml(buildHtml(), QUrl("qrc:/"));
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
    return R"(<!DOCTYPE html>
<html><head>
<meta charset="utf-8">
<script src="qrc:///qtwebchannel/qwebchannel.js"></script>
<style>
  * { box-sizing: border-box; margin: 0; padding: 0; }
  body { font-family: system-ui, sans-serif; font-size: 13px;
         background: #f5f4f0; color: #222; padding: 10px; }
  .pot-header {
    display: flex; gap: 16px; background: white;
    border: 1px solid #ddd; border-radius: 8px;
    padding: 14px; margin-bottom: 16px; align-items: flex-start;
  }
  .pot-header img {
    width: 120px; height: 120px; object-fit: cover;
    border-radius: 6px; flex-shrink: 0;
  }
  .pot-header .no-img {
    width: 120px; height: 120px; background: #eee; border-radius: 6px;
    display: flex; align-items: center; justify-content: center;
    font-size: 40px; color: #aaa; flex-shrink: 0;
  }
  .pot-header .meta { flex: 1; }
  .pot-header h2 { font-size: 16px; margin-bottom: 6px; }
  .pot-header .field { font-size: 12px; color: #555; margin-bottom: 3px; }
  .pot-header .actions { display: flex; gap: 8px; margin-top: 10px; flex-wrap: wrap; }
  .btn {
    background: #eaf4ea; border: 1px solid #a0c8a0; color: #2a6e2a;
    border-radius: 5px; padding: 5px 12px; font-size: 12px;
    cursor: pointer; font-weight: 600;
  }
  .btn:hover { background: #d0ead0; }
  .timeline { position: relative; padding-left: 30px; }
  .timeline::before {
    content: ""; position: absolute; left: 10px; top: 0; bottom: 0;
    width: 2px; background: #c8d8c8;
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
  .tl-item.potevent::before { background: #5a8a5a; }
  .tl-item.pic::before      { background: #5a9; }
  .tl-item .date  { font-size: 11px; color: #888; margin-bottom: 4px; }
  .tl-item .title { font-weight: 600; font-size: 13px; margin-bottom: 4px; }
  .tl-item .sub   { font-size: 12px; color: #555; margin-top: 3px; }
  .tl-item img {
    max-width: 160px; max-height: 120px; object-fit: cover;
    border-radius: 5px; margin-top: 6px; cursor: pointer;
  }
  .tree-link { color: #5B3A8B; cursor: pointer; text-decoration: underline; }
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
        QString path = "file://" + OTUtils::thumbDir + "/thu_" + fileName;
        imgHtml = QString("<img src='%1' alt=''>").arg(path);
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

    return "<div class='pot-header'>"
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
                    (notes.isEmpty() ? "" : "<div class='sub'>" + notes + "</div>") +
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

            QString content = "<div class='date'>🪴 " + period + "</div>";
            if (!treeLink.isEmpty())
                content += "<div class='sub'>" + tr("Tree:") + " " + treeLink + "</div>";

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
