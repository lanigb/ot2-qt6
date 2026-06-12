#ifndef OTTREEVIEW_H
#define OTTREEVIEW_H
#include "othtmllistview.h"
#include "otutils.h"
class OTTreeView : public OTHtmlListView
{
    Q_OBJECT
public:
    explicit OTTreeView(QWidget* parent = nullptr);
    ~OTTreeView() override;
    bool canPrint() override { return true; }
    void reinitNavWidget() override;
public slots:
    void newRecordSlot() override;
protected:
    void    setupNavWidget()   override;
    QString getQuerySentence() override;
    QString buildCardHtml(const QSqlQuery& q) override;
private slots:
    void onOpenTab(int id);
    void onEdit   (int id);
    void onDelete (int id);
    void onAddPic (int id);
    void onAddEvent(int id);
};
#endif
