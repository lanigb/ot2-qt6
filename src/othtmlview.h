/***************************************************************************
 *   Copyright (C) 2005 by A.Bertrand  alainbe@free.fr                    *
 *   Qt6 refactor : OTHtmlView replaces OTListView                        *
 *   GPL v2 or later                                                       *
 ***************************************************************************/
#ifndef OTHTMLVIEW_H
#define OTHTMLVIEW_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QComboBox>
#include <QPushButton>
#include <QSqlQuery>
#include <QWebEngineView>
#include <QWebChannel>
#include <QObject>
#include <QPrinter>

class OTMainWindow;

// ── Bridge C++ ↔ JavaScript ────────────────────────────────────────────────
// Exposé via QWebChannel sous le nom "bridge"
class OTViewBridge : public QObject
{
    Q_OBJECT
public:
    explicit OTViewBridge(QObject* parent = nullptr) : QObject(parent) {}

signals:
    // émis vers C++ depuis JS : action sur un item
    void openTabRequested(const QString& kind, int id);
    void editRequested   (const QString& kind, int id);
    void deleteRequested (const QString& kind, int id);
    void addPicRequested (const QString& kind, int id);
    void addEventRequested(int treeId);
    void closeEventRequested(int eventId);

public slots:
    // appelés depuis JS via qwebchannel.js
    void openTab  (const QString& kind, int id) { emit openTabRequested(kind, id); }
    void edit     (const QString& kind, int id) { emit editRequested(kind, id); }
    void deleteItem(const QString& kind, int id){ emit deleteRequested(kind, id); }
    void addPic   (const QString& kind, int id) { emit addPicRequested(kind, id); }
    void addEvent (int treeId)                  { emit addEventRequested(treeId); }
    void closeEvent(int eventId)                { emit closeEventRequested(eventId); }
};

// ── Classe de base des vues HTML ───────────────────────────────────────────
class OTHtmlView : public QWidget
{
    Q_OBJECT
    friend class OTMainWindow;
public:
    explicit OTHtmlView(QWidget* parent = nullptr);
    virtual ~OTHtmlView();

    virtual bool canPrint() { return false; }
    virtual void doPrint()  {}

    // Accesseurs pour les valeurs du panneau de contrôle
    int  filterIndex() const;
    int  sortIndex()   const;
    bool sortAsc()     const;

public slots:
    virtual void loadPage();
    virtual void dbChangedSlot(bool status);
    virtual void newRecordSlot() {}

protected:
    // ── À surcharger dans les sous-classes ──────────────────────────────
    virtual void   populateFilterBox(QComboBox* box) = 0;
    virtual void   populateSortBox  (QComboBox* box) = 0;
    virtual QString getQuerySentence() = 0;   // SELECT … FROM … WHERE … ORDER BY …
    virtual QString buildCardHtml(const QSqlQuery& q) = 0;  // HTML d'une card
    virtual QString viewKind() const = 0;     // "tree","pic","pot","event"

    // ── Construction HTML ───────────────────────────────────────────────
    QString buildFullHtml();
    QString htmlHeader();
    QString htmlFooter();

    // ── Widgets ─────────────────────────────────────────────────────────
    QComboBox*    m_FilterBox;
    QComboBox*    m_SortBox;
    QPushButton*  m_AscButton;   // ▲ / ▼
    QPushButton*  m_NewButton;
    QWebEngineView* m_WebView;
    QWebChannel*    m_Channel;
    OTViewBridge*   m_Bridge;

    bool m_SortAsc;
};

#endif // OTHTMLVIEW_H
