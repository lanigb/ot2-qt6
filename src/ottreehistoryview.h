/***************************************************************************
 *   Copyright (C) 2005 by A.Bertrand  alainbe@free.fr                    *
 *   Qt6 refactor : OTTreeHistoryView now uses QWebEngineView              *
 *   GPL v2 or later                                                       *
 ***************************************************************************/
#ifndef OTTREEHISTORYVIEW_H
#define OTTREEHISTORYVIEW_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QComboBox>
#include <QWebEngineView>
#include <QWebChannel>
#include <QSqlQuery>
#include <QTemporaryFile>
#include <QDir>
#include <QTextStream>
#include <QList>

#include "otutils.h"

class OTTreeHistoryBridge : public QObject
{
    Q_OBJECT
public:
    explicit OTTreeHistoryBridge(QObject* parent = nullptr) : QObject(parent) {}
signals:
    void picFullSizeRequested(int picId);
    void editTreeRequested();
    void newEventRequested();
    void newPictureRequested();
public slots:
    void picFullSize (int picId) { emit picFullSizeRequested(picId); }
    void editTree    ()          { emit editTreeRequested(); }
    void newEvent    ()          { emit newEventRequested(); }
    void newPicture  ()          { emit newPictureRequested(); }
};

class OTTreeHistoryView : public QWidget
{
    Q_OBJECT
public:
    OTTreeHistoryView(int treeId, QWidget* parent = nullptr);
    ~OTTreeHistoryView() override;

    bool canPrint() { return true; }
    int  getRecordId() { return m_RecordId; }
    void buildNavWidget() {}   // conservé pour compatibilité otmainwindow

public slots:
    void loadPage();
    void dbChangedSlot(bool status);

signals:
    void picFullSizeNewTabSig(int picId);

private slots:
    void onPicFullSize(int picId);
    void onEditTree();
    void onNewEvent();
    void onNewPicture();

private:
    QString buildHtml();
    QString htmlHeader();
    QString htmlFooter();
    QString buildTreeInfoSection();
    QString buildTimelineSection();

    // SQL helpers (repris de l'ancienne implémentation)
    QString getWhereClause1();
    QString getWhereClause2();

    int               m_RecordId;
    int               m_FilterIndex;   // 0=all, 1=events, 2=pics
    QList<OTTreePeriod> m_TreeAncestors;

    QComboBox*       m_FilterBox;
    QTemporaryFile*  m_TempFile = nullptr;
    QWebEngineView*  m_WebView;
    QWebChannel*     m_Channel;
    OTTreeHistoryBridge* m_Bridge;
};

#endif // OTTREEHISTORYVIEW_H
