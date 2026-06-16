/***************************************************************************
 * OTImageProvider — QWebEngineUrlSchemeHandler pour les images OT2
 *
 * Scheme : ot2img://
 * URLs :
 *   ot2img://thumb/<filename>   → thumbDir/<filename>  (vignette)
 *   ot2img://full/<filename>    → imDir/<filename>     (pleine taille)
 *   ot2img://pic/<photoId>      → pleine taille via DB (futur blob)
 *   ot2img://thu/<photoId>      → vignette via DB      (futur blob)
 ***************************************************************************/
#ifndef OTIMAGEPROVIDER_H
#define OTIMAGEPROVIDER_H

#include <QWebEngineUrlSchemeHandler>
#include <QDebug>
#include "otutils.h"
#include <QWebEngineUrlRequestJob>
#include <QFile>
#include <QBuffer>
#include <QMimeDatabase>
#include <QSqlQuery>

class OTImageProvider : public QWebEngineUrlSchemeHandler
{
    Q_OBJECT
public:
    explicit OTImageProvider(QObject* parent = nullptr)
        : QWebEngineUrlSchemeHandler(parent) {}

    void requestStarted(QWebEngineUrlRequestJob* job) override
    {
        QUrl url = job->requestUrl();
        QString host = url.host();     // "thumb", "full", "pic", "thu"
        QString path = url.path();     // "/filename.jpg" ou "/123"
        if (path.startsWith('/')) path = path.mid(1);
        qWarning() << "OTImageProvider request:" << url.toString();

        QByteArray data;
        QString mimeType = guessMime(path);

        if (host == "thumb") {
            // ot2img://thumb/thu_photo.jpg
            data = readFile(OTUtils::thumbDir + (OTUtils::thumbDir.endsWith("/") ? "" : "/") + path);
        } else if (host == "full") {
            // ot2img://full/photo.jpg
            data = readFile(OTUtils::imDir + (OTUtils::imDir.endsWith("/") ? "" : "/") + path);
        } else if (host == "pic") {
            // ot2img://pic/123  → futur : SELECT blob FROM ttd_photos WHERE photoId=123
            // Pour l'instant : récupérer le nom de fichier via SQL
            data = readPicFromDb(path.toInt(), false, mimeType);
        } else if (host == "thu") {
            // ot2img://thu/123  → futur : SELECT thumb_blob FROM ttd_photos WHERE photoId=123
            data = readPicFromDb(path.toInt(), true, mimeType);
        } else {
            job->fail(QWebEngineUrlRequestJob::UrlNotFound);
            return;
        }

        if (data.isEmpty()) {
            job->fail(QWebEngineUrlRequestJob::UrlNotFound);
            return;
        }

        QBuffer* buf = new QBuffer(job);
        buf->setData(data);
        buf->open(QBuffer::ReadOnly);
        job->reply(mimeType.toUtf8(), buf);
    }

private:
    static QByteArray readFile(const QString& path) {
        QFile f(path);
        if (!f.open(QFile::ReadOnly)) return {};
        return f.readAll();
    }

    static QByteArray readPicFromDb(int photoId, bool thumb, QString& mimeType) {
        // Phase 1 : fichier disque via nom stocké en DB
        QSqlQuery q;
        q.exec(QString("SELECT file_name FROM ttd_photos WHERE photoId='%1'")
               .arg(photoId));
        if (!q.next()) return {};
        QString fname = q.value(0).toString();
        mimeType = guessMime(fname);
        QString path = thumb
            ? (OTUtils::thumbDir + (OTUtils::thumbDir.endsWith("/")?"":"/") + "thu_" + fname)
            : (OTUtils::imDir + (OTUtils::imDir.endsWith("/")?"":"/") + fname);
        return readFile(path);
        // Phase 2 (futur blobs) :
        // q.exec("SELECT thumb_data FROM ttd_photos WHERE photoId=...");
        // return q.value(0).toByteArray();
    }

    static QString guessMime(const QString& fname) {
        QMimeDatabase db;
        auto t = db.mimeTypeForFile(fname);
        return t.name().isEmpty() ? "image/jpeg" : t.name();
    }
};

// Enregistrer le scheme au démarrage (avant QApplication)
// Appeler OTImageProvider::registerScheme() dans main()
#include <QWebEngineUrlScheme>
inline void OTRegisterImageScheme() {
    QWebEngineUrlScheme scheme("ot2img");
    scheme.setFlags(
        QWebEngineUrlScheme::SecureScheme |
        QWebEngineUrlScheme::LocalScheme  |
        QWebEngineUrlScheme::LocalAccessAllowed |
        QWebEngineUrlScheme::CorsEnabled |
        QWebEngineUrlScheme::ContentSecurityPolicyIgnored
    );
    QWebEngineUrlScheme::registerScheme(scheme);
}

#endif // OTIMAGEPROVIDER_H
