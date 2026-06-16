/***************************************************************************
 * OTFullSizePicView — Qt6 HTML version
 ***************************************************************************/
#ifndef OTFULLSIZEPICVIEW_H
#define OTFULLSIZEPICVIEW_H

#include <QWidget>
#include <QWebEngineView>
#include <QWebChannel>
#include <QTemporaryFile>
#include <QDir>
#include <QTextStream>
#include <QSqlQuery>

class OTFullSizeBridge : public QObject
{
    Q_OBJECT
public:
    explicit OTFullSizeBridge(QObject* parent = nullptr) : QObject(parent) {}
signals:
    void editRequested();
    void deleteRequested();
public slots:
    void edit()   { emit editRequested(); }
    void del()    { emit deleteRequested(); }
};

class OTFullSizePicView : public QWidget
{
    Q_OBJECT
public:
    OTFullSizePicView(int recordId, QWidget* parent = nullptr);
    ~OTFullSizePicView() override;
    int  getRecordId() { return m_RecordId; }
    void update()      { loadPage(); }

public slots:
    void picEditSlot();
    void picDelSlot();

private:
    void    loadPage();
    QString buildHtml();

    int                 m_RecordId;
    QWebEngineView*     m_WebView;
    QWebChannel*        m_Channel;
    OTFullSizeBridge*   m_Bridge;
    QTemporaryFile*     m_TempFile = nullptr;
};

#endif
