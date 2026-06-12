#ifndef OTPOTVIEW_H
#define OTPOTVIEW_H
#include "othtmllistview.h"
#include "otutils.h"
class OTPotView : public OTHtmlListView
{
    Q_OBJECT
public:
    explicit OTPotView(QWidget* parent = nullptr);
    ~OTPotView() override;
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
};
#endif
