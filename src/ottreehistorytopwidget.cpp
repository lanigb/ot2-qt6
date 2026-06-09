/***************************************************************************
                          ottreehistorytopwidget.cpp -  description
                             -------------------
    begin                : ven sept 10  2004
    copyright            : (C) 2004 by Alain Bertrand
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
#include <QVariant>
#include <QLabel>
#include <QLayout>
#include <QLabel>
#include <QString>
#include <QSqlQuery>
#include <QDateTime>
#include <QPixmap>
#include <QMenu>
#include <QCoreApplication>

#include "otutils.h"
#include "ottreehistorytopwidget.h"
#include "otnewtreedlg.h"
#include "otnewpicdlg.h"
#include "otneweventdlg.h"
#include "otlistview.h"
#include "otapplication.h"
#include "otmainwindow.h"
#include "otupdatetreehistoryevent.h"


using std::vector;
OTTreeHistoryTopWidget::OTTreeHistoryTopWidget(QWidget* parent, int recordId)
  :OTListViewItem(parent,recordId)
{
  //qWarning( "pot top widget" );
  HLayout=new QHBoxLayout;
  VLayout=new QVBoxLayout;
  mainLayout=new QVBoxLayout;
  m_PixLabel=0;
  m_Frame=0;
  mainLayout->addLayout( HLayout );
  HLayout->addLayout( VLayout );
  setLayout( mainLayout );
  fillValues();
  setContextMenuPolicy ( Qt::DefaultContextMenu );
  treeEdit=new QAction( tr( "Edit tree data" ), this );
  connect(treeEdit, SIGNAL(triggered()),this,SLOT( treeEditSlot() ));
  newEvent=new QAction( tr( "Add event" ), this );
  connect(newEvent, SIGNAL(triggered()),this,SLOT( newEventSlot() ));
  newPicture=new QAction( tr( "Add picture" ), this );
  connect(newPicture, SIGNAL(triggered()),this,SLOT( newPictureSlot() ));

}
OTTreeHistoryTopWidget::~OTTreeHistoryTopWidget(){
  qWarning( "tree history top widget deleted" );
}



QString OTTreeHistoryTopWidget::buildAncestorString(){
  QString s,result,arrow,treeName;
  QSqlQuery q;
  OTTreePeriod p;
  QList<OTTreePeriod> ancestors;
  result=arrow="";
  s.setNum(m_RecordId);
  s="SELECT origin_kind, origin_tree FROM ttd_trees WHERE treeId=\""+s+"\"";
  //qWarning() << s;
  if (q.exec(s)){
    q.next();
    if (q.value(0).toInt()==kODerivation){
      OTUtils::buildTreeAncestors(ancestors,m_RecordId);
      //int i=ancestors.size()-1;
      for ( int i=ancestors.size()-1;i>0;i-- ) {
	p=ancestors[i];
	OTUtils::getTreeName(p.treeId,treeName);
	result+=arrow+treeName;
	arrow="->";
      }
      // QList<OTTreePeriod>::iterator i = ancestors.end();
      //             while (i != ancestors.begin()) {
      //                 --i;
      //                 p= (*i);
      //                 OTUtils::getTreeName(p.treeId,treeName);
      //                 result+=arrow+treeName;
      //                 arrow="->";
      //             }

    } else if (q.value(0).toInt()==kOLayering|| q.value(0).toInt()==kOCutting){
      OTUtils::getTreeName(q.value(1).toInt(),result);
    }
  } else {
    qWarning("query failed");
  }
  return result;
}

void OTTreeHistoryTopWidget::fillValues()
{

  if ( m_LabelList.size()>0 ) {
    QList<QWidget*>::iterator i;
    for ( i=m_LabelList.begin();i<m_LabelList.end();i++ ) {
      // no use i think ( *i )-> text().toLatin1() ;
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
  m_PixLabel=new OTPixLabelNoDistort( 0 );
  m_PixLabel->setMinimumWidth(OTUtils::topWidgetPicMaxHeight );
  m_PixLabel->setMinimumHeight(OTUtils::topWidgetPicMaxHeight );
  m_PixLabel->setMaximumWidth(OTUtils::topWidgetPicMaxHeight );
  m_PixLabel->setMaximumHeight(OTUtils::topWidgetPicMaxHeight );
  QSqlQuery q;
  QString sql,msg;
  QLabel* label;
  sql.setNum(m_RecordId);
  //qWarning( "build top widget" );
  sql="SELECT * FROM ttd_trees WHERE treeId='"+sql+"'";
  if (q.exec(sql) ) {
    q.next();


    label=new QLabel( q.value( 2 ).toString() );
    label->setWordWrap (true );
    m_LabelList.append( label );
    VLayout->addWidget( label );
    OTUtils::getFullSpeciesOfTree( m_RecordId, msg );
    label=new QLabel( msg );
    label->setWordWrap (true );
    m_LabelList.append( label );
    VLayout->addWidget( label );
    if (  q.value( 4 ).toInt()>1 ) {
      msg.setNum( q.value( 4 ).toInt() );
      label=new QLabel( tr( "Number : " )+msg );
      label->setWordWrap (true );
      m_LabelList.append( label );
      VLayout->addWidget( label );
    }
    OTUtils::getStyle( q.value( 5 ).toInt(), msg );
    label=new QLabel( tr( "Style : " )+ msg );
    label->setWordWrap (true );
    m_LabelList.append( label );
    VLayout->addWidget( label );
    OTUtils::getOrigin( q.value( 6 ).toInt(), msg );
    label=new QLabel(tr( "Origin : " )+ msg );
    label->setWordWrap (true );
    m_LabelList.append( label );
    VLayout->addWidget( label );
    //donator
    if (! q.value( 8 ).toString().isEmpty() ) {
      label=new QLabel(tr( "Donator : " )+ q.value( 8 ).toString());
      label->setWordWrap (true );
      m_LabelList.append( label );
      VLayout->addWidget( label );
    }
    label=new QLabel( tr( "In the collection since : " )+ q.value( 9 ).toDate().toString( QLocale().dateFormat(QLocale::ShortFormat) ) );
    label->setWordWrap (true );
    m_LabelList.append( label );
    VLayout->addWidget( label );
    int nage= QDate::currentDate().year()-q.value( 9 ).toDate().year();
    nage+=q.value( 10 ).toInt();
    msg.setNum(nage );
    label=new QLabel( tr( "Age : " )+msg );
    label->setWordWrap (true );
    m_LabelList.append( label );
    VLayout->addWidget( label );
    if ( !q.value(7).toString().isEmpty() ) {
      label= new QLabel( tr( "Origin place : " )+q.value(7).toString() );
      label->setWordWrap (true );
      m_LabelList.append( label );
      VLayout->addWidget( label );
    }
    if ( q.value(11).toInt()>0 ) {
      label= new QLabel( tr( "Price : " )+ q.value(11).toString() );
      label->setWordWrap (true );
      m_LabelList.append( label );
      VLayout->addWidget( label );
    }
    msg= buildAncestorString();
    if ( !msg.isEmpty() ) {
      label= new QLabel( tr( "Origin tree : " )+msg);
      label->setWordWrap (true );
      m_LabelList.append( label );
      VLayout->addWidget( label );
    }
    int stat =q.value(14).toInt();
    OTUtils::getStatusString(stat, msg);
    label= new QLabel( msg);
    label->setWordWrap (true );
    m_LabelList.append( label );
    VLayout->addWidget( label );
    if ( !q.value(13).toString().isEmpty()) {
      label= new QLabel(q.value(13).toString() );
      label->setWordWrap (true );
      m_LabelList.append( label );
      VLayout->addWidget( label );
    }
    OTUtils::getLastTreePic(m_RecordId, msg);
    msg=OTUtils::imDir+"/"+msg;
    QPixmap pix (msg);
    m_PixLabel->setPixmap(pix );
    HLayout->addWidget(  m_PixLabel );
    if ( m_Frame==0 ) {
      m_Frame = new QFrame(0);
    }
    m_Frame->setObjectName(QString::fromUtf8("line"));
    m_Frame->setFrameShape(QFrame::HLine);
    mainLayout->addWidget( m_Frame );
    //m_PixLabel->setPixmap( pix );
    //m_PixLabel->show();
  }
}

void OTTreeHistoryTopWidget::contextMenuEvent( QContextMenuEvent * e )
{
  QMenu menu(this);
  menu.addAction( treeEdit );
  menu.addAction( newEvent );
  menu.addAction( newPicture );
  menu.exec(e->globalPos () );
}

void OTTreeHistoryTopWidget::treeEditSlot()
{
  OTNewTreeDlg  myDlg( m_RecordId, OTNewTreeDlg::EditTree , this );
  ( void)myDlg.execAndProceed() ; 
}

void OTTreeHistoryTopWidget::newEventSlot()
{
  OTNewEventDlg myDlg( 0, m_RecordId,  this );
  (void ) myDlg.execAndProceed();

}

void OTTreeHistoryTopWidget::newPictureSlot()
{
  OTNewPicDlg myDlg(kTreePicType, m_RecordId,  this );
  (void) myDlg.execAndProceed();

}

QString OTTreeHistoryTopWidget::exportToHtml(QString imDir, QPrinter* pr )
{
  QString result="<table border=\"0\" cellpadding=\"1\"> \n";
  result+="<tr><td> \n";
  result+="<h2>"+readText( m_LabelList[0])+"</h2><br>\n";
  for ( int i=1;i<m_LabelList.size();i++ ) {
    result+= readText(m_LabelList[i] )+"<br>\n";
  }
  result+="</td><td>";
  QString path, fileName;
  OTUtils::getLastTreePic( m_RecordId, fileName );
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
 
  
  return result;
}


QSize OTTreeHistoryTopWidget::computeSizeForPrinting(QPrinter* pr){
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
