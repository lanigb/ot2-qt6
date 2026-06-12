#ifndef OTPICVIEW_H
#define OTPICVIEW_H
#include "othtmllistview.h"
#include "otutils.h"
class OTPicView : public OTHtmlListView
{
    Q_OBJECT
public:
    explicit OTPicView(QWidget* parent = nullptr);
    ~OTPicView() override;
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
};
#endif
