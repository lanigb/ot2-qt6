/***************************************************************************
 *   Copyright (C) 2005 by A.Bertrand  alainbe@free.fr                    *
 *   Qt6 refactor : OTHtmlView replaces OTListView                        *
 ***************************************************************************/
#include "othtmlview.h"
#include <QDebug>
#include <QSqlQuery>
#include <QSqlError>
#include <QLabel>

OTHtmlView::OTHtmlView(QWidget* parent)
    : QWidget(parent)
    , m_SortAsc(true)
{
    // ── Panneau de contrôle ──────────────────────────────────────────────
    QHBoxLayout* ctrlLayout = new QHBoxLayout;
    ctrlLayout->setContentsMargins(4, 4, 4, 4);
    ctrlLayout->setSpacing(6);

    QLabel* filterLabel = new QLabel(tr("Filter:"), this);
    m_FilterBox = new QComboBox(this);
    QLabel* sortLabel = new QLabel(tr("Sort:"), this);
    m_SortBox   = new QComboBox(this);
    m_AscButton = new QPushButton("▲", this);
    m_AscButton->setFixedWidth(30);
    m_AscButton->setToolTip(tr("Toggle sort order"));
    m_NewButton = new QPushButton(tr("New"), this);

    ctrlLayout->addWidget(filterLabel);
    ctrlLayout->addWidget(m_FilterBox, 1);
    ctrlLayout->addWidget(sortLabel);
    ctrlLayout->addWidget(m_SortBox, 1);
    ctrlLayout->addWidget(m_AscButton);
    ctrlLayout->addStretch();
    ctrlLayout->addWidget(m_NewButton);

    // ── WebEngineView ────────────────────────────────────────────────────
    m_WebView = new QWebEngineView(this);
    m_Channel = new QWebChannel(this);
    m_Bridge  = new OTViewBridge(this);
    m_Channel->registerObject("bridge", m_Bridge);
    m_WebView->page()->setWebChannel(m_Channel);

    // ── Layout principal ─────────────────────────────────────────────────
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    mainLayout->addLayout(ctrlLayout);
    mainLayout->addWidget(m_WebView, 1);
    setLayout(mainLayout);

    // ── Connexions internes ───────────────────────────────────────────────
    connect(m_FilterBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &OTHtmlView::loadPage);
    connect(m_SortBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &OTHtmlView::loadPage);
    connect(m_AscButton, &QPushButton::clicked, this, [this]() {
        m_SortAsc = !m_SortAsc;
        m_AscButton->setText(m_SortAsc ? "▲" : "▼");
        loadPage();
    });
    connect(m_NewButton, &QPushButton::clicked,
            this, &OTHtmlView::newRecordSlot);

    // Remplir les combobox (méthodes virtuelles des sous-classes)
    // appelé après construction complète via loadPage() initial
}

OTHtmlView::~OTHtmlView() {}

int  OTHtmlView::filterIndex() const { return m_FilterBox->currentIndex(); }
int  OTHtmlView::sortIndex()   const { return m_SortBox->currentIndex(); }
bool OTHtmlView::sortAsc()     const { return m_SortAsc; }

void OTHtmlView::loadPage()
{
    m_WebView->setHtml(buildFullHtml(), QUrl("qrc:/"));
}

void OTHtmlView::dbChangedSlot(bool)
{
    loadPage();
}

// ── Génération HTML ──────────────────────────────────────────────────────
QString OTHtmlView::htmlHeader()
{
    return R"(<!DOCTYPE html>
<html><head>
<meta charset="utf-8">
<script src="qrc:///qtwebchannel/qwebchannel.js"></script>
<style>
  * { box-sizing: border-box; margin: 0; padding: 0; }
  body {
    font-family: system-ui, sans-serif;
    font-size: 13px;
    background: #f4f4f4;
    color: #222;
    padding: 10px;
  }
  .grid {
    display: flex;
    flex-wrap: wrap;
    gap: 12px;
  }
  .card {
    background: white;
    border: 1px solid #ddd;
    border-radius: 8px;
    width: 180px;
    overflow: hidden;
    cursor: pointer;
    transition: box-shadow 0.15s, transform 0.1s;
    position: relative;
  }
  .card:hover {
    box-shadow: 0 4px 14px rgba(0,0,0,0.15);
    transform: translateY(-2px);
  }
  .card img {
    width: 100%;
    height: 120px;
    object-fit: cover;
    display: block;
    background: #eee;
  }
  .card .no-img {
    width: 100%;
    height: 120px;
    background: #e8e8e8;
    display: flex;
    align-items: center;
    justify-content: center;
    font-size: 32px;
    color: #aaa;
  }
  .card .info {
    padding: 8px;
  }
  .card .title {
    font-weight: 600;
    font-size: 13px;
    margin-bottom: 2px;
    white-space: nowrap;
    overflow: hidden;
    text-overflow: ellipsis;
  }
  .card .sub {
    font-size: 11px;
    color: #666;
    white-space: nowrap;
    overflow: hidden;
    text-overflow: ellipsis;
  }
  .card .actions {
    display: none;
    position: absolute;
    top: 4px; right: 4px;
    flex-direction: column;
    gap: 3px;
  }
  .card:hover .actions { display: flex; }
  .btn {
    background: rgba(255,255,255,0.92);
    border: 1px solid #ccc;
    border-radius: 4px;
    padding: 2px 6px;
    font-size: 11px;
    cursor: pointer;
    white-space: nowrap;
  }
  .btn:hover { background: #eef; border-color: #88a; }
  .btn.danger:hover { background: #fee; border-color: #a88; }
  /* Événements : layout liste plutôt que cards */
  .event-card {
    background: white;
    border: 1px solid #ddd;
    border-left: 4px solid #5a9;
    border-radius: 6px;
    padding: 10px 12px;
    margin-bottom: 8px;
    cursor: pointer;
    transition: box-shadow 0.15s;
    position: relative;
  }
  .event-card.todo { border-left-color: #e96; }
  .event-card.done { border-left-color: #6a9; }
  .event-card:hover { box-shadow: 0 2px 8px rgba(0,0,0,0.12); }
  .event-card .actions { display: none; position: absolute; top: 8px; right: 8px; flex-direction: row; gap: 4px; }
  .event-card:hover .actions { display: flex; }
  .empty { color: #999; font-style: italic; padding: 20px; }
</style>
</head>
<body>
<script>
var bridge = null;
new QWebChannel(qt.webChannelTransport, function(channel) {
    bridge = channel.objects.bridge;
});
function act(fn, kind, id) {
    if (!bridge) return;
    fn.call(bridge, kind, id);
}
</script>
<div class="grid" id="container">
)";
}

QString OTHtmlView::htmlFooter()
{
    return "</div></body></html>";
}

QString OTHtmlView::buildFullHtml()
{
    // Peupler les combobox si vide (premier appel)
    if (m_FilterBox->count() == 0) populateFilterBox(m_FilterBox);
    if (m_SortBox->count()   == 0) populateSortBox  (m_SortBox);

    QString sql = getQuerySentence();
    if (sql.isEmpty()) return htmlHeader() + "<p class='empty'>No query.</p>" + htmlFooter();

    QSqlQuery q;
    QString cards;
    if (q.exec(sql)) {
        while (q.next())
            cards += buildCardHtml(q);
    } else {
        qWarning() << "OTHtmlView::buildFullHtml SQL error:" << q.lastError().text();
    }

    if (cards.isEmpty())
        cards = "<p class='empty'>No results.</p>";

    return htmlHeader() + cards + htmlFooter();
}
