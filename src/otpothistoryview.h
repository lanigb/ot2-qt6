/***************************************************************************
 *   Copyright (C) 2005 by A.Bertrand  alainbe@free.fr                    *
 *   Qt6 refactor : OTPotHistoryView now uses QWebEngineView               *
 *   GPL v2 or later                                                       *
 ***************************************************************************/
#ifndef OTPOTHISTORYVIEW_H
#define OTPOTHISTORYVIEW_H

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

#include "otutils.h"

class OTPotHistoryBridge : public QObject
{
    Q_OBJECT
public:
    explicit OTPotHistoryBridge(QObject* parent = nullptr) : QObject(parent) {}
signals:
    void picFullSizeRequested(int picId);
    void openTreeHistoryRequested(int treeId);
    void editPotRequested();
    void newPictureRequested();
public slots:
    void picFullSize      (int picId)  { emit picFullSizeRequested(picId); }
    void openTreeHistory  (int treeId) { emit openTreeHistoryRequested(treeId); }
    void editPot          ()           { emit editPotRequested(); }
    void newPicture       ()           { emit newPictureRequested(); }
};

class OTPotHistoryView : public QWidget
{
    Q_OBJECT
public:
    OTPotHistoryView(int recordId, QWidget* parent = nullptr);
    ~OTPotHistoryView() override;

    bool canPrint()    { return true; }
    int  getRecordId() { return m_RecordId; }
    void buildNavWidget() {}   // conservé pour compatibilité otmainwindow

public slots:
    void loadPage();
    void dbChangedSlot(bool status);

signals:
    void picFullSizeNewTabSig (int picId);
    void treeHistoryNewTabSig (int treeId);

private slots:
    void onPicFullSize      (int picId);
    void onOpenTreeHistory  (int treeId);
    void onEditPot          ();
    void onNewPicture       ();

private:
    QString buildHtml();
    QString htmlHeader();
    QString htmlFooter();
    QString buildPotInfoSection();
    QString buildTimelineSection();

    QString getWhereClause1(); // potevents
    QString getWhereClause2(); // photos

    int             m_RecordId;
    int             m_FilterIndex;

    QComboBox*          m_FilterBox;
    QTemporaryFile*     m_TempFile = nullptr;
    QWebEngineView*     m_WebView;
    QWebChannel*        m_Channel;
    OTPotHistoryBridge* m_Bridge;
};

#endif // OTPOTHISTORYVIEW_H
