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
#include <QSqlQuery>
#include <QPixmap>
#include <QVariant>
#include <QFrame>
#include <QAction>
#include <QMenu>
#include <QContextMenuEvent>
#include <QMessageBox>
#include <QFile>
#include <QCoreApplication>
#include <QPrinter>

#include "otpicdisplay.h"
#include "otpixlabelnodistort.h"
#include "otutils.h"
#include "otscalepicwidget.h"
#include "oteditpicdlg.h"
#include "otexceptions.h"
#include "otpicupdateevent.h"
#include "otutils.h"
#include "otmainwindow.h"

OTPicDisplay::OTPicDisplay( QWidget* parent,int recordId):OTListViewItem( parent,recordId )
{
  HLayout=new QHBoxLayout;
  VLayout=new QVBoxLayout;
  mainLayout =new QVBoxLayout;
  m_PixLabel=0;
  m_Frame=0;
  HLayout->addLayout( VLayout );
  mainLayout->addLayout( HLayout );
  setLayout( mainLayout );
  fillValues();
  picFullSize=new QAction( tr( "See full sized picture" ), this );
  editPic= new QAction( tr( "Edit picture data" ), this );
  delPic =new QAction( tr( "Delete picture" ), this );
  connect( picFullSize,  SIGNAL( triggered() ), this, SLOT(picFullSizeSlot() ) );
  connect( editPic, SIGNAL( triggered() ), this,  SLOT( picEditSlot() ) );
  connect( delPic, SIGNAL( triggered() ), this,  SLOT( picDelSlot() ) );
  resizePic= new QAction(tr("Resize and export picture"),this);
  connect(resizePic,SIGNAL(triggered()),this,SLOT(resizePicSlot()));


}


OTPicDisplay::~OTPicDisplay()
{
}

void OTPicDisplay::picFullSizeSlot()
{
  emit picFullSizeSig( m_RecordId );
}

void OTPicDisplay::contextMenuEvent( QContextMenuEvent * e )
{
  QMenu menu(this);
  menu.addAction( picFullSize );
  menu.addAction( editPic );
  menu.addAction( delPic );
  menu.addAction(resizePic);
  menu.exec(e->globalPos () );
}

void OTPicDisplay::picEditSlot()
{
  OTEditPicDlg myDlg(m_RecordId);
  (void) myDlg.execAndProceed();
// ) {
//     fillValues();
//   }
}

void OTPicDisplay::picDelSlot()
{
  int r=QMessageBox::warning(0,"",
			     tr("Do you really want to suppress this picture? "),
			     QMessageBox::Yes,QMessageBox::No);
  if (r==QMessageBox::Yes) {
    //save targetId and type for creating a pic update event later
    TPicType type;
    int targetId;
    OTUtils::getPicTargetAndType(m_RecordId,targetId,type);
    QString bv;
    bv.setNum((int)type);
    qWarning() << "pic type "+bv;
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
      qWarning( "event post" );

    }
    catch(...){
      QString str=tr( "a file read/write error has occurred.\n" );
      str+=tr( " Check that the picture and thumnail files exist and that you have" );
      str+=tr( " write permission to them" );
      str+=tr( " The picture has not been deleted from the database." );
    }
  }
}

void OTPicDisplay::fillValues()
{
  if ( m_LabelList.size()>0 ) {
    QList<QWidget*>::iterator i;
    for ( i=m_LabelList.begin();i<m_LabelList.end();i++ ) {
      //( *i )-> text().toLatin1() ;
      delete (* i );
    }
  }
  m_LabelList.clear();
  if ( m_PixLabel!=0 ) {
    delete m_PixLabel;
    m_PixLabel=0;
  }
  if ( m_Frame!=0 ) {
    delete m_Frame;
    m_Frame=0;
  }
  m_PixLabel= new OTPixLabelNoDistort( 0 );
  m_PixLabel->setMinimumWidth(OTUtils::picDisplayMaxHeight );
  m_PixLabel->setMinimumHeight(OTUtils::picDisplayMaxHeight );
  m_PixLabel->setMaximumWidth(OTUtils::picDisplayMaxHeight );
  m_PixLabel->setMaximumHeight(OTUtils::picDisplayMaxHeight );
  QSqlQuery query;
  QString sql,msg;
  QLabel* label;
  sql.setNum(m_RecordId);
  sql="SELECT * FROM ttd_photos WHERE photoId='"+sql+"'";
  //qWarning() << "pic query "+ sql;
  if (query.exec(sql)) {
    query.next();
    for ( int i=3;i<=5;i++ ) {
      if ( !query.value( i ).toString().isEmpty() ) {
	//the string value is not empty so create a label and set its text
	if ( i==4 ) {
	  label =new QLabel( query.value( i ).toDate().toString(QLocale().dateFormat(QLocale::ShortFormat)) );
	} else {
	  label =new QLabel( query.value( i ).toString() );
	}
	label->setWordWrap (true );
	m_LabelList.append( label );
	VLayout->addWidget( label );

      }
    }
    msg=query.value(6).toString();
    msg=OTUtils::imDir+"/"+msg;// get the label size
    //qWarning() << "pixmap"+msg;
    QPixmap pix( msg );
    HLayout->addWidget(  m_PixLabel );
    m_Frame= new QFrame(0);
    m_Frame->setObjectName(QString::fromUtf8("line"));
    m_Frame->setFrameShape(QFrame::HLine);
    mainLayout->addWidget( m_Frame );
    m_PixLabel->setPixmap( pix );
    m_PixLabel->show();
    //  msg.setNum( m_PixLabel->width() );
    //         qWarning() << "pix laber width "+ msg;
    //         msg.setNum( m_PixLabel->height() );
    //         qWarning() << "pix laber height "+ msg;
  }
}

QString OTPicDisplay::exportToHtml( QString imDir,QPrinter* pr )
{
  QString result="<table border=\"0\" cellpadding=\"1\" width=\"95%\"> \n";
  result+="<tr><td> \n";
  result+="<h3>"+readText( m_LabelList[0] )+"</h3><br>\n";
  for ( int i=1;i<m_LabelList.size();i++ ) {
    result+=readText( m_LabelList[i] )+"<br>\n";
  }
  QSqlQuery query;
  QString sql,msg;
    QString path, fileName;

  sql.setNum(m_RecordId);
  sql="SELECT * FROM ttd_photos WHERE photoId='"+sql+"'";
  //qWarning() << "pic query "+ sql;
  if (query.exec(sql)) {
    query.next();
    fileName=query.value(6).toString();
  }
  result+="</td><td>";
  path=imDir+"/"+fileName; 
  if (pr == 0){
    // NOT loading html for printing
    result+="<a href=\""+path+"\">";
    result+="<img src=\""+imDir+"/red_"+fileName;
    result+="\"alt=\""+fileName+"\"></a>";
  } else {
    //compute image size
    QSize disSize = computeSizeForPrinting(pr);
    QString w,h;
    w.setNum( disSize.width());
    h.setNum( disSize.height());
    //echo width and height for the pic
    result+="<img src=\""+imDir+"/"+fileName+"\"";
    result+=" width=\""+w+"\" height=\""+h+"\" >";
      }
  result+="</td></tr></table>";
 
  //result+=path+"\"alt=\""+fileName+"\"></a><td></tr></table>";
  
  return result;
}

void OTPicDisplay::resizePicSlot(){
  OTUtils::getMainWindow()->resizeAndExportPicture(m_RecordId);
}


QSize OTPicDisplay::computeSizeForPrinting(QPrinter* pr){
  QSizeF prSize= pr->pageLayout().pageSize().size(QPageSize::Point);
  QSize picSize= m_PixLabel->getPicSize();
  QSize result(0,0);
  if ( picSize.height()!=0 ) {
    double ratio= ( double )picSize.width()/( double )picSize.height();
    result.rwidth()=ratio*prSize.height();
    result.rheight()=prSize.height();

    if ( result.width()>prSize.width()*0.66 ) {
      result.rwidth()=prSize.width()*0.66;
            result.rheight()=( double )result.width()/ratio;
        }
    }
  QString output;
  output.setNum(result.width());
  qWarning() << " pic width : "+output;
  output.setNum(result.height());
  qWarning() << " pic height : "+output;
  return result;
}

 
