#include <QDebug>
#include <QSqlQuery>
#include <QVariant>
#include <QString>
#include <QMessageBox>
#include <QMenu>
#include <QContextMenuEvent>
#include <QCoreApplication>
#include <QEvent>

#include "otpotsummary.h"
#include "otutils.h"
#include "otnewpotdlg.h"
#include "otnewpicdlg.h"
#include "otmainwindow.h"
#include "otpothevent.h"

OTPotSummary::OTPotSummary(QWidget* parent, int recordId, TSortPot sort):
  OTListViewItem( parent, recordId )
{
  m_Layout= new QGridLayout( this );
  m_Title=new QLabel( this );
  m_Date=new QLabel( this );
  m_Potter=new QLabel( this );
  m_PicLabel=new OTPixLabelNoDistort(this);
  m_PicLabel->setMinimumWidth( 150 );
  m_PicLabel->setMinimumHeight( 100 );
  switch( sort ) {
  case kSortPotByPotter:
    m_Layout->addWidget( m_Potter,0,0,1,1);
    m_Layout->addWidget( m_Title, 1, 0, 1, 1 );
    m_Layout->addWidget(m_Date, 2, 0, 1,1  );
    break;
  case kSortPotByName:
    m_Layout->addWidget( m_Title,0,0,1,1 );
    m_Layout->addWidget( m_Potter, 1, 0, 1,1 );
    m_Layout->addWidget(m_Date, 2, 0, 1,1 );
    break;
  case kSortPotByDate :
    m_Layout->addWidget( m_Date,0,0,1,1 );
    m_Layout->addWidget( m_Title, 1, 0, 1,1 );
    m_Layout->addWidget(m_Potter, 2, 0, 1,1 );
  }
  m_Layout->addWidget( m_PicLabel, 0, 1, 3, 1 );
  historyNewTab=new QAction( tr( "See history" ),this );
  editPot=new QAction( tr( "Edit pot information" ),  this );
  connect( editPot, SIGNAL( triggered() ), this, SLOT( editPotSlot() ) );
  deletePot=new QAction( tr( "Delete pot" ),  this );
  connect( deletePot, SIGNAL( triggered() ), this, SLOT( deletePotSlot() ) );
  addPicture=new QAction( tr( "Add picture" ), this );
  connect( addPicture, SIGNAL( triggered() ), this, SLOT( addPictureSlot() ) );
  connect( historyNewTab, SIGNAL( triggered() ),  this, SLOT( historyNewTabSlot() ) );
  fillValues();
}

OTPotSummary::~OTPotSummary()
{

}

void OTPotSummary::editPotSlot()
{
  OTNewPotDlg myDlg( m_RecordId );
  if ( myDlg.execAndProceed() ) {
    //fillValues();
  }
}

void OTPotSummary::deletePotSlot()
{
  int cont=QMessageBox::warning(this,tr("Confirmation"),
				tr("Really delete this pot from the collection?"),
				QMessageBox::Yes ,
				QMessageBox::No);
  if (cont==QMessageBox::Yes) {
    OTDelPotHEvent* event= new OTDelPotHEvent(m_RecordId);
    QString msg;
    QSqlQuery q;
    QString sql;
    sql.setNum(m_RecordId);
    //load the event with the pics id
    sql="SELECT picId FROM ttd_photos WHERE refId='"+sql+"' AND kind='2'";
    if (q.exec(sql)){
      while(q.next()){
	event->addPicId(q.value(0).toInt());
      }
    } else {
      qWarning("cant  select pics to be deleted");
    }
    qWarning("starting delete");
    sql.setNum(m_RecordId);
    //delete the pic references
    sql="DELETE FROM ttd_photos WHERE refId='"+sql+"' AND kind='2'";
    
    //Load the event with the trees
    sql.setNum(m_RecordId);
    sql="SELECT treeId FROM ttd_potevents where potId='"+sql+"'";
    if (q.exec(sql)){
      while(q.next()){
	event->addTreeId(q.value(0).toInt());
      }
    } else {
      qWarning("cant  select tree to be updated");
    }
    qWarning() << sql;
    q.exec(sql);
    // delete the pot events;
    sql.setNum(m_RecordId);
    sql="DELETE  from `ttd_potevents` WHEREpotId='" +sql+"'";
    // delete the pot
    sql.setNum(m_RecordId);
    sql="DELETE FROM `ttd_pots WHERE potId='"+sql+"'";
    qWarning() << sql;
    q.exec(sql);
    QCoreApplication::postEvent(OTUtils::getMainWindow(),event);
  }
}

void OTPotSummary::fillValues()
{
  QSqlQuery q;
  QString sql;
  sql.setNum(m_RecordId);
  sql="SELECT * FROM `ttd_pots` WHERE potId='"+sql+"'";
  //qWarning(sql);
  if (q.exec(sql)) {
    q.next();
    m_Title->setText(q.value(2).toString());
    m_Potter->setText(q.value(13).toString());
    m_Date->setText(q.value(11).toDate().toString(QLocale().dateFormat(QLocale::ShortFormat)));
  }
  QString msg;
  OTUtils::getLastPotPic(m_RecordId, msg);
  if(msg!="") {
    msg=OTUtils::thumbDir+"/thu_"+msg;

    QPixmap thu(msg);
    m_PicLabel->setPixmap(thu);
  } else {
    m_PicLabel->hide();
  }
}

void OTPotSummary::contextMenuEvent( QContextMenuEvent * e )
{
  QMenu menu(this);
  //menu.addAction(historyCurTab);
  menu.addAction(historyNewTab);
  menu.addAction(editPot);
  menu.addAction( addPicture );
  menu.addAction( deletePot );
  menu.exec(e->globalPos () );
}

void OTPotSummary::addPictureSlot()
{
  OTNewPicDlg myDlg(kPotPicType, m_RecordId,  this );
  if ( myDlg.execAndProceed() ) {
    //fillValues();
    
  }
}

void OTPotSummary::historyNewTabSlot()
{
  emit historyNewTabSig( m_RecordId );
}

void OTPotSummary::mouseDoubleClickEvent( QMouseEvent *  )
{
  emit historyNewTabSig( m_RecordId );
}
