#ifndef OTEVENTVIEW_H
#define OTEVENTVIEW_H
#include "othtmllistview.h"
#include "otutils.h"
class OTEventView : public OTHtmlListView
{
    Q_OBJECT
public:
    explicit OTEventView(QWidget* parent = nullptr);
    ~OTEventView() override;
    bool canPrint() override { return true; }
public slots:
    void newRecordSlot() override;
protected:
    void    setupNavWidget()   override;
    QString getQuerySentence() override;
    QString buildCardHtml(const QSqlQuery& q) override;
private slots:
    void onOpenTab    (int id);
    void onEdit       (int id);
    void onDelete     (int id);
    void onCloseEvent (int id);
};
#endif
