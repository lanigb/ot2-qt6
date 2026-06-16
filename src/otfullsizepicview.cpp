#include "otfullsizepicview.h"
#include "otutils.h"
#include "oteditpicdlg.h"
#include "otmainwindow.h"
#include "otpicupdateevent.h"
#include "otexceptions.h"
#include <QDebug>
#include <QSqlError>
#include <QFile>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QCoreApplication>

OTFullSizePicView::OTFullSizePicView(int recordId, QWidget* parent)
    : QWidget(parent)
    , m_RecordId(recordId)
{
    m_WebView = new QWebEngineView(this);
    m_Channel = new QWebChannel(this);
    m_Bridge  = new OTFullSizeBridge(this);
    m_Channel->registerObject("bridge", m_Bridge);
    m_WebView->page()->setWebChannel(m_Channel);

    QVBoxLayout* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->addWidget(m_WebView);
    setLayout(lay);

    connect(m_Bridge, &OTFullSizeBridge::editRequested,   this, &OTFullSizePicView::picEditSlot);
    connect(m_Bridge, &OTFullSizeBridge::deleteRequested, this, &OTFullSizePicView::picDelSlot);
    connect(m_WebView, &QWebEngineView::loadFinished, this, [](bool ok){
        qWarning() << "OTFullSizePicView loadFinished:" << ok;
    });

    loadPage();
}

OTFullSizePicView::~OTFullSizePicView() {}

void OTFullSizePicView::loadPage()
{
    delete m_TempFile;
    m_TempFile = new QTemporaryFile(
        QDir::tempPath() + "/ot2pic_XXXXXX.html", this);
    m_TempFile->setAutoRemove(true);
    m_WebView->setHtml(buildHtml(), QUrl("ot2img://localhost/"));
    delete m_TempFile;
    m_TempFile = nullptr;
}

QString OTFullSizePicView::buildHtml()
{
    QSqlQuery q;
    q.exec("SELECT * FROM ttd_photos WHERE photoId='" +
           QString::number(m_RecordId) + "'");
    if (!q.next())
        return "<html><body><p>Photo not found.</p></body></html>";

    // Champs
    int    kind     = q.value(1).toInt();
    int    refId    = q.value(2).toInt();
    QString title   = q.value(3).toString().toHtmlEscaped();
    QString date    = q.value(4).toDate().toString(
        QLocale().dateFormat(QLocale::ShortFormat));
    QString notes   = q.value(5).toString().toHtmlEscaped().replace("\n","<br>");
    QString fname   = q.value(6).toString();
    QString refName;
    OTUtils::getPicRefName(kind, refId, refName);

    // imDir se termine déjà par "/" (ex: "/home/.../images/")
    QString imgPath = "ot2img://full/" + fname;
    qWarning() << "OTFullSizePicView imgPath:" << imgPath;
    qWarning() << "OTUtils::imDir:" << OTUtils::imDir;
    qWarning() << "fname:" << fname;
    // S'assurer qu'il n'y a pas de double slash
    imgPath.replace("///", "//");

    return
        "<!DOCTYPE html><html lang='fr'><head>"
        "<meta charset='utf-8'>"
        "<meta name='viewport' content='width=device-width,initial-scale=1'>"
        "<link rel='stylesheet' "
        "href='https://cdn.jsdelivr.net/npm/bootstrap@5.3.3/dist/css/bootstrap.min.css' "
        "crossorigin='anonymous'>"
        "<script src='qrc:///qtwebchannel/qwebchannel.js'></script>"
        "<style>"
        "body{background:#f2f0eb;padding:16px;font-size:13px;}"
        ".pic-card{background:white;border-radius:10px;border:1px solid #ddd;"
          "padding:16px;box-shadow:0 1px 4px rgba(0,0,0,.07);}"
        ".pic-card img{width:100%;max-height:70vh;object-fit:contain;"
          "border-radius:6px;display:block;margin-bottom:14px;background:#f5f5f5;}"
        ".field{font-size:12px;color:#555;margin-bottom:5px;}"
        ".field b{color:#333;}"
        ".actions{display:flex;gap:10px;margin-top:14px;}"
        ".btn-ot{background:#f0eaf8;border:1px solid #c8b0e8;color:#5B3A8B;"
          "border-radius:6px;padding:6px 16px;font-size:12px;font-weight:600;cursor:pointer;}"
        ".btn-ot:hover{background:#e0d0f4;}"
        ".btn-danger{background:#fee;border:1px solid #a88;color:#a00;"
          "border-radius:6px;padding:6px 16px;font-size:12px;font-weight:600;cursor:pointer;}"
        ".btn-danger:hover{background:#fcc;}"
        ".notes{background:#fafaf8;border:1px solid #e8e4de;border-radius:6px;"
          "padding:10px;font-size:12px;color:#444;margin-top:8px;line-height:1.5;}"
        "</style></head><body>"
        "<script>"
        "document.addEventListener('contextmenu',function(e){e.preventDefault();});"
        "var bridge=null;"
        "new QWebChannel(qt.webChannelTransport,function(ch){bridge=ch.objects.bridge;});"
        "</script>"
        "<div class='pic-card'>"
        "<img src='" + imgPath + "' alt=''>"
        "<h5 class='mb-2'>" + title + "</h5>"
        "<div class='field'><b>" + tr("Reference:") + "</b> " + refName.toHtmlEscaped() + "</div>"
        "<div class='field'><b>" + tr("Date:") + "</b> " + date + "</div>"
        "<div class='field'><b>" + tr("File:") + "</b> " + fname.toHtmlEscaped() + "</div>"
        + (notes.isEmpty() ? "" :
           "<div class='notes'>" + notes + "</div>") +
        "<div class='actions'>"
        "<button class='btn-ot' onclick='if(bridge)bridge.edit()'>" + tr("Edit") + "</button>"
        "<button class='btn-danger' onclick='if(bridge)bridge.del()'>" + tr("Delete") + "</button>"
        "</div>"
        "</div>"
        "</body></html>";
}

void OTFullSizePicView::picEditSlot()
{
    OTEditPicDlg dlg(m_RecordId);
    if (dlg.execAndProceed()) loadPage();
}

void OTFullSizePicView::picDelSlot()
{
    int r = QMessageBox::warning(this, "",
        tr("Do you really want to suppress this picture?"),
        QMessageBox::Yes, QMessageBox::No);
    if (r != QMessageBox::Yes) return;

    QString s, fileName, path;
    int tId; TPicType picType;
    OTUtils::getPicTargetAndType(m_RecordId, tId, picType);

    QSqlQuery q;
    q.exec("SELECT file_name FROM ttd_photos WHERE photoId='" +
           QString::number(m_RecordId) + "'");
    if (!q.next()) return;

    fileName = q.value(0).toString();
    try {
        path = OTUtils::thumbDir + "/thu_" + fileName;
        if (!QFile::remove(path)) throw fileException();
        path = OTUtils::imDir + "/" + fileName;
        if (!QFile::remove(path)) throw fileException();
        q.exec("DELETE FROM ttd_photos WHERE photoId='" +
               QString::number(m_RecordId) + "'");
        QMessageBox::information(this, "",
            tr("This picture has been removed."), QMessageBox::Ok);
        OTPicDeleteEvent* e = new OTPicDeleteEvent(m_RecordId, tId, picType);
        QCoreApplication::postEvent(OTUtils::getMainWindow(), e);
    } catch (...) {
        QMessageBox::warning(this, tr("Error"),
            tr("A file read/write error has occurred.\n"
               "Check that the picture and thumbnail files exist "
               "and that you have write permission to them.\n"
               "The picture has not been deleted from the database."));
    }
}
