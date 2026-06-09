/***************************************************************************
                          otpicsummary.cpp  -  description
                             -------------------
    begin                : jeu mai 8 2003
    copyright            : (C) 2003 by Alain Bertrand
    email                : alainbe@free.fr
***************************************************************************/

/***************************************************************************
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/

#include <QDebug>
#include <QSqlQuery>
#include <QMessageBox>
#include <QFile>
#include <QMenu>
#include <QContextMenuEvent>
#include <QVBoxLayout>
#include <QFrame>
#include <QCoreApplication>
#include <QEvent>
#include "otpicsummary.h"
#include "oteditpicdlg.h"

#include "otpicupdateevent.h"
#include "otmainwindow.h"
#include "otutils.h"
#include "otexceptions.h"

OTPicSummary::OTPicSummary(QWidget* parent, int recordId , TSortPic sort ):
  OTListViewItem( parent, recordId )
{
  m_Layout= new QGridLayout;
  QVBoxLayout* mainLayout=new QVBoxLayout;
  m_Title=new QLabel();
  m_Date=new QLabel();
  m_PicLabel=new OTPixLabelNoDistort();
  //m_PicLabel=new QLabel( this );
  m_PicLabel->setText( tr( "no picture" ) );
  m_PicLabel->setMinimumWidth( 150 );
  m_PicLabel->setMinimumHeight( 100 );
  if ( sort==kSortPicByDate ) {
    m_Layout->addWidget( m_Date,0,0,1,1 );
    m_Layout->addWidget(  m_Title,1,0,1,1 );
  } else {
    m_Layout->addWidget(  m_Title, 0,0,1,1 );
    m_Layout->addWidget( m_Date,1,0,1,1 );
  }
  m_Layout->addWidget( m_PicLabel,0,1, 2,1 );
  setLayout( mainLayout );
  mainLayout->addLayout( m_Layout );
  // QFrame* line = new QFrame(0);
  //     line->setObjectName(QString::fromUtf8("line"));
  //     line->setFrameShape(QFrame::HLine);
  //     line->setLineWidth( 0 );;
  //     mainLayout->addWidget( line );
  editPic=new QAction( tr( "Edit pic information" ),  this );
  connect( editPic, SIGNAL( triggered() ), this, SLOT( editPicSlot() ) );
  resizePic= new QAction(tr("Resize and export picture"),this);
  connect(resizePic,SIGNAL(triggered()),this,SLOT(resizePicSlot()));
  deletePic=new QAction( tr( "Delete pic" ),  this );
  connect( deletePic, SIGNAL( triggered() ), this, SLOT( deletePicSlot() ) );
  picFullSize=new QAction( tr( "See full sized picture" ), this );
  connect( picFullSize,  SIGNAL( triggered() ), this, SLOT(picFullSizeSlot() ) );
  fillValues();
}

OTPicSummary::~OTPicSummary() {
}

void OTPicSummary::editPicSlot() {
  OTEditPicDlg myDlg(m_RecordId);
  (void) myDlg.execAndProceed();
// ) {
//     fillValues();
//   }
}

void OTPicSummary::fillValues() {
  QSqlQuery query;
  QString sql,msg;
  sql.setNum(m_RecordId );
  sql="SELECT * FROM ttd_photos WHERE photoId='"+sql+"'";
  if (query.exec(sql)) {
    query.next();
    m_Title->setText(query.value(3).toString());
    m_Date->setText(query.value(4).toDate().toString(QLocale().dateFormat(QLocale::ShortFormat)));
    msg=query.value(6).toString();
    msg=OTUtils::thumbDir+"/thu_"+msg;//
    //qWarning() << msg;
    QPixmap thu(msg);
    // scale the picture and sets it to the label
    m_PicLabel->setPixmap(thu);
  }
}

void  OTPicSummary::deletePicSlot() {
  int r=QMessageBox::warning(0,"",
			     tr("Do you really want to suppress this picture? "),
			     QMessageBox::Yes,QMessageBox::No);
  if (r==QMessageBox::Yes) {
    //save targetId and type for creating a pic update event later
    TPicType type;
    int targetId;
    OTUtils::getPicTargetAndType(m_RecordId,targetId,type);
    QString s,fileName,path;
    s.setNum(m_RecordId);
    s="SELECT file_name  FROM ttd_photos WHERE photoId='"+s+"'";
    try {
      QSqlQuery q;
      if ( q.exec(s)){
	q.next();
	fileName=q.value(0).toString();
	path=OTUtils::thumbDir+"/thu_"+fileName;
	if (!QFile::remove(path)){
	  qWarning("can't remove thumbnail");
	  throw fileException();
	}
	path=OTUtils::imDir+"/"+fileName;
	if (!QFile::remove(path)){
	  qWarning("can't remove image file");
	  throw fileException();
	}
	s.setNum(m_RecordId);
	s="DELETE FROM ttd_photos WHERE photoId='"+s+"'";
	//qWarning() << s;
	if (!q.exec(s)) {
	  QString str=tr( "The picture data was not found. This is a strange error." );
	  str+=tr( " Contact the author of the program." );
	  QMessageBox::warning(this, "warning", str ,
			       QMessageBox::Ok);
	}
      }
      OTPicDeleteEvent* event = new OTPicDeleteEvent( m_RecordId, targetId, type );
      QCoreApplication::postEvent( OTUtils::getMainWindow(),event );
    }
    catch(...){
      QString str=tr( "a file read/write error has occurred.\n" );
      str+=tr( " Check that the picture and thumnail files exist and that you have" );
      str+=tr( " write permission to them" );
      str+=tr( " The picture has not been deleted from the database." );
    }
  }
}

void OTPicSummary::contextMenuEvent( QContextMenuEvent * e )
{
  QMenu menu(this);

  //menu.addAction(historyCurTab);
  //menu.addAction(historyNewTab);
  menu.addAction(editPic);
  //menu.addAction( addPicture );
  menu.addAction( deletePic );
  menu.addAction( picFullSize );
  menu.addAction(resizePic);
  menu.exec(e->globalPos () );
}

void OTPicSummary::picFullSizeSlot()
{
  emit picFullSizeSig( m_RecordId );
}

void OTPicSummary::mouseDoubleClickEvent( QMouseEvent * event )
{
  emit picFullSizeSig( m_RecordId );
}

void OTPicSummary::resizePicSlot(){
  OTUtils::getMainWindow()->resizeAndExportPicture(m_RecordId);
}
