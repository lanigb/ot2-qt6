#include "othtmllistview.h"
#include "otsimplenavwidget.h"
#include "otapplication.h"
#include <QDebug>
#include <QSqlError>
#include <QPushButton>
#include <QHBoxLayout>
#include <QWebEngineSettings>

OTHtmlListView::OTHtmlListView(QWidget* parent)
    : QWidget(parent)
{
    m_WebView = new QWebEngineView(this);
    m_Channel = new QWebChannel(this);
    m_Bridge  = new OTListBridge(this);
    m_Channel->registerObject("bridge", m_Bridge);
    m_WebView->page()->setWebChannel(m_Channel);

    // Autoriser l'accès aux fichiers locaux (images thumbnails)
    m_WebView->settings()->setAttribute(
        QWebEngineSettings::LocalContentCanAccessFileUrls, true);
    m_WebView->settings()->setAttribute(
        QWebEngineSettings::LocalContentCanAccessRemoteUrls, false);

    QVBoxLayout* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);
    lay->addWidget(m_WebView, 1);
    setLayout(lay);

    // Connecter au signal de connexion DB
    OTApplication* otApp = dynamic_cast<OTApplication*>(qApp);
    if (otApp) {
        connect(otApp, SIGNAL(connectionChanged(bool)),
                this,  SLOT(dbChangedSlot(bool)));
    }
}

OTHtmlListView::~OTHtmlListView() {}

void OTHtmlListView::dbChangedSlot(bool status)
{
    if (status) {
        reinitNavWidget();
        loadPage();
    }
}

void OTHtmlListView::loadPage()
{
    if (!m_NavWidget) return;

    delete m_TempFile;
    m_TempFile = new QTemporaryFile(
        QDir::tempPath() + "/ot2list_XXXXXX.html", this);
    m_TempFile->setAutoRemove(true);
    if (m_TempFile->open()) {
        QTextStream out(m_TempFile);
        out.setEncoding(QStringConverter::Utf8);
        out << buildFullHtml();
        m_TempFile->flush();
        QString path = m_TempFile->fileName();
        m_TempFile->close();
        m_WebView->load(QUrl::fromLocalFile(path));
    }
}

QString OTHtmlListView::htmlHeader()
{
    return
        "<!DOCTYPE html>\n"
        "<html lang=\"fr\"><head>\n"
        "<meta charset=\"utf-8\">\n"
        "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">\n"
        "<link rel=\"stylesheet\" "
        "href=\"https://cdn.jsdelivr.net/npm/bootstrap@5.3.3/dist/css/bootstrap.min.css\" "
        "crossorigin=\"anonymous\">\n"
        "<script src=\"qrc:///qtwebchannel/qwebchannel.js\"></script>\n"
        "<style>\n"
        "body{background:#f2f0eb;padding:12px;font-size:13px;}\n"
        ".grid{display:flex;flex-wrap:wrap;gap:12px;align-content:flex-start;}\n"
        ".card{background:white;border:1px solid #ddd;border-radius:8px;"
          "width:200px;overflow:hidden;cursor:pointer;position:relative;"
          "transition:box-shadow .15s,transform .1s;}\n"
        ".card:hover{box-shadow:0 4px 14px rgba(0,0,0,.15);transform:translateY(-2px);}\n"
        ".card img{width:100%;height:130px;object-fit:contain;display:block;background:#f5f5f5;}\n"
        ".card .no-img{width:100%;height:130px;background:#ede8e0;"
          "display:flex;align-items:center;justify-content:center;font-size:36px;color:#bbb;}\n"
        ".card .info{padding:8px;}\n"
        ".card .title{font-weight:600;font-size:13px;margin-bottom:2px;"
          "white-space:nowrap;overflow:hidden;text-overflow:ellipsis;}\n"
        ".card .sub{font-size:11px;color:#666;"
          "white-space:nowrap;overflow:hidden;text-overflow:ellipsis;}\n"
        ".card .actions{display:none;position:absolute;top:4px;right:4px;"
          "flex-direction:column;gap:3px;}\n"
        ".card:hover .actions{display:flex;}\n"
        ".abtn{background:rgba(255,255,255,.92);border:1px solid #ccc;"
          "border-radius:4px;padding:2px 7px;font-size:11px;"
          "cursor:pointer;white-space:nowrap;}\n"
        ".abtn:hover{background:#eef;border-color:#88a;}\n"
        ".abtn.danger:hover{background:#fee;border-color:#a88;}\n"
        ".evt-item{background:white;border:1px solid #ddd;border-left:4px solid #7B5CB8;"
          "border-radius:6px;padding:10px 12px;margin-bottom:8px;"
          "cursor:pointer;position:relative;transition:box-shadow .15s;}\n"
        ".evt-item.done{border-left-color:#3a9a6a;}\n"
        ".evt-item:hover{box-shadow:0 2px 8px rgba(0,0,0,.12);}\n"
        ".evt-actions{display:none;position:absolute;top:8px;right:8px;gap:4px;}\n"
        ".evt-item:hover .evt-actions{display:flex;}\n"
        ".empty{color:#aaa;font-style:italic;padding:20px;text-align:center;}\n"
        "</style></head><body>\n"
        "<script>\n"
        "document.addEventListener('contextmenu',function(e){e.preventDefault();});\n"
        "var bridge=null;\n"
        "new QWebChannel(qt.webChannelTransport,function(ch){"
          "bridge=ch.objects.bridge;});\n"
        "</script>\n"
        "<div class=\"grid\" id=\"container\">\n";
}

QString OTHtmlListView::htmlFooter()
{
    return "</div></body></html>\n";
}

QString OTHtmlListView::buildFullHtml()
{
    QString sql = getQuerySentence();
    if (sql.isEmpty())
        return htmlHeader() + "<p class='empty'>No query.</p>" + htmlFooter();

    QSqlQuery q;
    QString cards;
    if (q.exec(sql)) {
        while (q.next())
            cards += buildCardHtml(q);
    } else {
        qWarning() << "OTHtmlListView SQL:" << q.lastError().text() << sql;
    }
    if (cards.isEmpty())
        cards = "<p class='empty'>No results.</p>";

    return htmlHeader() + cards + htmlFooter();
}
