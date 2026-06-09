/***************************************************************************
 *   Copyright (C) 2005 by A.Bertrand                                      *
 *   alainbe@free.fr                                                       *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 *   This program is distributed in the hope that it will be useful,       *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU General Public License for more details.                          *
 *                                                                         *
 *   You should have received a copy of the GNU General Public License     *
 *   along with this program; if not, write to the                         *
 *   Free Software Foundation, Inc.,                                       *
 *   59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.             *
 ***************************************************************************/


#include <QDebug>
#include <QContextMenuEvent>
#include <QMenu>
#include <QMessageBox>
#include <QFile>
#include <QCoreApplication>
#include <QEvent>
#include <QTextEdit>
#include <QPalette>

#include "otfullsizepicview.h"
#include "otutils.h"
#include "otscalepicwidget.h"
#include "oteditpicdlg.h"
#include "otexceptions.h"
#include "otmainwindow.h"
#include "otpicupdateevent.h"

OTFullSizePicView::OTFullSizePicView(int recordId, QWidget* parent)
  : QWidget( parent )
{
  m_RecordId=recordId;
  setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Preferred );
  gLayout= new QGridLayout;
  mainLayout=new QVBoxLayout;
  mainLayout->addLayout( gLayout );
  editPic= new QAction( tr( "Edit picture data" ), this );
  delPic =new QAction( tr( "Delete picture" ), this );
  connect( editPic, SIGNAL( triggered() ), this,  SLOT( picEditSlot() ) );
  connect( delPic, SIGNAL( triggered() ), this,  SLOT( picDelSlot() ) );

  fillValues();
  //QScrollArea* pix=new QScrollArea();
  setLayout( mainLayout );


}

OTFullSizePicView::~OTFullSizePicView()
{

}

void OTFullSizePicView::checkRowCol( int& row, int& col )
{
  col++;
  if ( col>1 ) {
    col=0;
    row++;
  }
}

void OTFullSizePicView::fillValues()
{
  QString msg,s;
  QSqlQuery q;
  QLabel* label;
  int row, col, kind;
  if ( m_WidgetList.size()>0 ) {
    QList<QWidget*>::iterator i;
    for ( i=m_WidgetList.begin();i<m_WidgetList.end();i++ ) {
      delete ( *i );
    }
    m_WidgetList.clear();
  }


  s.setNum( m_RecordId );
  s="SELECT * FROM ttd_photos WHERE photoId='"+s+"'";
  //qWarning() << s;
  if ( q.exec( s ) ) {
    q.next();
    label= new QLabel( q.value( 3 ).toString() );
    m_WidgetList.append( label );
    gLayout->addWidget( label, 0, 0, 1, 2 );
    row=1; col=0;
    kind=q.value( 1 ).toInt() ;
    OTUtils::getPicRefName( kind, q.value( 2 ).toInt(), msg );
    label=new QLabel( msg );
    m_WidgetList.append( label );
    gLayout->addWidget( label, row, col );
    checkRowCol( row, col );
    label=new QLabel( q.value( 4 ).toDate().toString( QLocale().dateFormat(QLocale::ShortFormat) ) );
    m_WidgetList.append( label );
    gLayout->addWidget( label, row, col );
    checkRowCol( row, col );
    label=new QLabel( tr( "File name : " )+q.value(6 ).toString() );
    m_WidgetList.append( label );
    gLayout->addWidget( label, row, col );
    if ( ! q.value( 5 ).toString().isEmpty() ) {
      row++; col=0;
      label = new QLabel( tr( "Notes : " ) );
      label->setWordWrap(true);
      m_WidgetList.append( label );
      gLayout->addWidget( label, row,  col, 1, 2 );
      row++;
      QTextEdit* tE = new QTextEdit;
      tE->setText ( q.value( 5 ).toString() );
      m_WidgetList.append( tE );
      tE->setReadOnly(true);		    
      gLayout->addWidget( tE, row,  col, 1, 2 );
      //
      QPalette pal=tE->palette();
      pal.setColor(QPalette::Base,pal.color(QPalette::Window));
      tE->setPalette(pal);
      tE->setAutoFillBackground(true);
      tE->update();

    }
    OTScalePicWidget* pix = new OTScalePicWidget( m_RecordId);
    m_WidgetList.append( pix );
    connect( pix, SIGNAL( requestPicEdit() ), this, SLOT( picEditSlot() ) );
    connect( pix, SIGNAL( requestPicDel() ), this, SLOT( picDelSlot() ) );
    mainLayout->addWidget( pix );
  }
}

void OTFullSizePicView::contextMenuEvent( QContextMenuEvent * e )
{
  QMenu menu( this );
  menu.addAction( editPic );
  menu.addAction( delPic );
  menu.exec(e->globalPos () );
}

void OTFullSizePicView::picEditSlot()
{
  OTEditPicDlg myDlg(m_RecordId);
  (void) myDlg.execAndProceed();
}

void OTFullSizePicView::picDelSlot()
{
  int r=QMessageBox::warning(0,"",
			     tr("Do you really want to suppress this picture? "),
			     QMessageBox::Yes,QMessageBox::No);
  if (r==QMessageBox::Yes) {
    QString s,fileName,path;
    //save pic target and type for later use
    int tId;
    TPicType picType;
    OTUtils::getPicTargetAndType(m_RecordId,tId,picType);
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
      // if ( m_WidgetList.size()>0 ) {
      //                 QList<QWidget*>::iterator i;
      //                 for ( i=m_WidgetList.begin();i<m_WidgetList.end();i++ ) {
      //                     delete ( *i );
      //                 }
      //                 m_WidgetList.clear();
      //             }
      QMessageBox::information(0,"",
                               tr("This picture has been removed."),
                               QMessageBox::Ok);
      OTPicDeleteEvent* e = new OTPicDeleteEvent(m_RecordId,tId,picType);
      QCoreApplication::postEvent(OTUtils::getMainWindow(),e);
      // QLabel* warning= new QLabel(tr( "This picture has been removed" ), this );
      //             warning->show();
	    

    }
    catch(...){
      QString str=tr( "a file read/write error has occurred.\n" );
      str+=tr( " Check that the picture and thumbnail files exist and that you have" );
      str+=tr( " write permission to them" );
      str+=tr( " The picture has not been deleted from the database." );
    }
  }
}

int OTFullSizePicView::getRecordId()
{
  return m_RecordId;
}


void OTFullSizePicView::update()
{
  fillValues();
}
