/***************************************************************************
 * OTHtmlListView — base class for the 4 main list tabs (HTML + WebEngine)
 * Replaces OTListView for OTTreeView, OTPicView, OTPotView, OTEventView
 ***************************************************************************/
#ifndef OTHTMLLISTVIEW_H
#define OTHTMLLISTVIEW_H

#include <QWidget>
#include <QVBoxLayout>
#include <QWebEngineView>
#include <QWebChannel>
#include <QSqlQuery>
#include <QTemporaryFile>
#include <QApplication>
#include "otsimplenavwidget.h"
#include <QDir>
#include <QTextStream>

class OTSimpleNavWidget;
class QPushButton;

// ── Bridge JS ↔ C++ ─────────────────────────────────────────────────────────
class OTListBridge : public QObject
{
    Q_OBJECT
public:
    explicit OTListBridge(QObject* parent = nullptr) : QObject(parent) {}
signals:
    void openTabRequested(int id);
    void editRequested   (int id);
    void deleteRequested (int id);
    void addPicRequested (int id);
    void addEventRequested(int id);
    void closeEventRequested(int id);
public slots:
    void openTab  (int id) { emit openTabRequested(id); }
    void edit     (int id) { emit editRequested(id); }
    void del      (int id) { emit deleteRequested(id); }
    void addPic   (int id) { emit addPicRequested(id); }
    void addEvent (int id) { emit addEventRequested(id); }
    void closeEvt (int id) { emit closeEventRequested(id); }
};

// ── Classe de base ───────────────────────────────────────────────────────────
class OTHtmlListView : public QWidget
{
    Q_OBJECT
public:
    explicit OTHtmlListView(QWidget* parent = nullptr);
    ~OTHtmlListView() override;

    virtual bool canPrint() { return false; }
    virtual void buildNavWidget() {}   // compatibilité otmainwindow

public slots:
    virtual void loadPage();
    virtual void dbChangedSlot(bool);
    virtual void reinitNavWidget() {}  ///< recharge les combobox apr�s connexion DB
    virtual void newRecordSlot() {}

protected:
    // ── À surcharger ───────────────────────────────────────────────────────
    virtual void   setupNavWidget()  = 0;   // initialise m_NavWidget
    virtual QString getQuerySentence() = 0;
    virtual QString buildCardHtml(const QSqlQuery& q) = 0;

    // ── Génération HTML ────────────────────────────────────────────────────
    QString buildFullHtml();
    QString htmlHeader();
    QString htmlFooter();

    // ── Widgets ────────────────────────────────────────────────────────────
    OTSimpleNavWidget*   m_NavWidget  = nullptr;
    QPushButton*         m_NewButton  = nullptr;
    QWebEngineView*      m_WebView    = nullptr;
    QWebChannel*         m_Channel   = nullptr;
    OTListBridge*        m_Bridge    = nullptr;
    QTemporaryFile*      m_TempFile  = nullptr;
};

#endif
