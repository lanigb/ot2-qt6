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
#include <QVariant>
#include <QLabel>
#include <QLayout>
#include <QLabel>
#include <QString>
#include <QSqlQuery>
#include <QDateTime>
#include <QPixmap>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QFrame>
#include <QCheckBox>
#include <QCoreApplication>
#include <QEvent>
#include <QMessageBox>
#include <QContextMenuEvent>
#include <QTextEdit>

#include "otutils.h"
#include "otpothistorytopwidget.h"
#include "otpixlabelnodistort.h"
#include "otnewpicdlg.h"
#include "otmainwindow.h"
#include "otpothevent.h"
#include "otnewpotdlg.h"


OTPotHistoryTopWidget::OTPotHistoryTopWidget(QWidget* parent, int recordId)
  :OTListViewItem(parent,recordId)
{
  QGridLayout* gLayout= new QGridLayout;
  QVBoxLayout* mainLayout=new QVBoxLayout;
  //QHBoxLayout* sLayout =new QHBoxLayout;
  m_PixLabel= new OTPixLabelNoDistort( 0 );
  m_PixLabel->setMinimumWidth(OTUtils::topWidgetPicMaxHeight );
  m_PixLabel->setMinimumHeight(OTUtils::topWidgetPicMaxHeight );
  m_PixLabel->setMaximumWidth(OTUtils::topWidgetPicMaxHeight );
  m_PixLabel->setMaximumHeight(OTUtils::topWidgetPicMaxHeight );
  int myInt, i, j;
  QSqlQuery q;
  QString sql,msg;
  QLabel* label;
  potEdit=new QAction( tr( "Edit pot information" ),  this );
  connect( potEdit, SIGNAL( triggered() ), this, SLOT( potEditSlot() ) );
  deletePot=new QAction( tr( "Delete pot" ),  this );
  connect( deletePot, SIGNAL( triggered() ), this, SLOT( deletePotSlot() ) );
  newPicture=new QAction( tr( "Add picture" ), this );
  connect( newPicture, SIGNAL( triggered() ), this, SLOT( newPictureSlot() ) );
  sql.setNum(m_RecordId);
  sql="SELECT * FROM ttd_pots WHERE potId='"+sql+"'";
  if (q.exec(sql) ) {
    q.next();
    // first line
    label=new QLabel( q.value( 2 ).toString() );
    m_LabelList.append( label );
    //
    gLayout->addWidget( label, 0, 0 );
    //2nd line
    i=1;j=0;
    myInt=q.value( 7 ).toInt();
    OTUtils::getPotShape( myInt, msg );
    label = new QLabel( tr( "Shape : " )+msg );
    m_LabelList.append( label );
    //
    gLayout->addWidget( label, i, j );
    checkRowCol( i, j );
    if ( ! q.value( 13 ).toString().isEmpty() ) {
      label =new QLabel( tr ( "Potter : " )+ q.value( 13 ).toString() );
      m_LabelList.append( label );
      gLayout->addWidget( label, i, j );
      checkRowCol( i, j );
    }
    //
    if ( !q.value( 12 ).toString().isEmpty() ) {
      label= new QLabel( tr("Origin : ")+q.value( 12 ).toString() );
      m_LabelList.append( label );
      gLayout->addWidget( label, i, j );
      checkRowCol( i, j );
    }

    // 2nd line
    label= new QLabel( tr( "Color : " )+q.value( 9 ).toString() );
    m_LabelList.append( label );

    gLayout->addWidget( label, i, j);
    checkRowCol( i, j );
    msg= tr( "Glazed : " );
    if ( q.value(8).toBool() ) {
      msg+=tr( " yes" );
    }else {
      msg+=tr( " no" );
    }

    label =new QLabel( msg );

    m_LabelList.append( label );

    //sLayout->addWidget( label );
    //QCheckBox* box= new QCheckBox;
    //box->setChecked();
    //sLayout->addWidget( box );
    gLayout->addWidget( label, i,j );
    checkRowCol( i, j );
    if ( q.value( 10 ).toInt()>0 ) {
      QString pr;
      pr.setNum( q.value( 10 ).toInt() );
      label= new QLabel(tr( "Price : " )+pr );
      gLayout->addWidget( label, i, j );
      m_LabelList.append( label );
      checkRowCol( i, j );
    }

    label = new QLabel(tr( "Date : " )+q.value( 11 ).toDate().toString( QLocale().dateFormat(QLocale::ShortFormat) ) );

    gLayout->addWidget( label, i,j );
    m_LabelList.append( label );
    checkRowCol( i, j );
    i+=1;j=0;
    //3rd Line
    if (!q.value(6).toString().isEmpty() ) {
      label =new QLabel( tr( "Volume : " )+q.value(6).toString() );
      m_LabelList.append( label );
      gLayout->addWidget( label,i,j );
      checkRowCol( i, j );
    }
    if (!q.value(3).toString().isEmpty() ) {
      label =new QLabel( tr( "Length : " )+q.value(3).toString() );
      gLayout->addWidget( label,i,j );
      checkRowCol( i, j );
    }
    if (!q.value(4).toString().isEmpty() ) {
      label =new QLabel( tr( "Width : " )+q.value(4).toString() );
      m_LabelList.append( label );
      gLayout->addWidget( label,i,j );
      checkRowCol( i, j );
    }
    if (!q.value(5).toString().isEmpty() ) {
      label =new QLabel( tr( "Depth : " )+q.value(5).toString() );
      m_LabelList.append( label );
      gLayout->addWidget( label,i,j );
      checkRowCol( i, j );
    }
    i+=1;
    //last line
    QTextEdit* t=new QTextEdit( tr( "Notes : " )+ q.value( 14 ).toString() );
    //t->setWordWrap(true);
    t->setReadOnly(true);
    QPalette pal=t->palette();
    pal.setColor(QPalette::Base,pal.color(QPalette::Window));
    t->setPalette(pal);
    t->setAutoFillBackground(true);
    t->update();
    m_LabelList.append( t );
    //label->setWordWrap(true);
    //gLayout->addWidget (t,i,0, 1, 4,Qt::AlignLeft );
    mainLayout->addLayout( gLayout );
    mainLayout->addWidget(t);
    //mainLayout->addWidget(label);
    OTUtils::getLastPotPic(m_RecordId,msg);
    msg=OTUtils::imDir+"/"+msg;
    QPixmap pix (msg);
    m_PixLabel->setPixmap(pix );
    mainLayout->addWidget( m_PixLabel );
    QFrame* line = new QFrame(0);
    line->setObjectName(QString::fromUtf8("line"));
    line->setFrameShape(QFrame::HLine);
    mainLayout->addWidget( line );
    mainLayout->setAlignment(Qt::AlignHCenter);
    setLayout( mainLayout );
  }
}


OTPotHistoryTopWidget::~OTPotHistoryTopWidget()
{
}

void OTPotHistoryTopWidget::checkRowCol( int& i, int& j )
{
  j+=1;
  if ( j>3 ) {
    j=0;
    i+=1;
  }
}

QString OTPotHistoryTopWidget::exportToHtml( QString imDir,QPrinter* pr)
{
  QString result;
  int i=0;
  int col=0;
  result="<table><tr><td>";
  result+=readText(m_LabelList[i])+"</td>";
  i++;
  result+=finishRow( i, 3 );
  for ( i=1; i<m_LabelList.size()-1;i++ ) {
    result+=checkBeginRow( col );
    result+="<td>";
    result+=readText(m_LabelList[i]);
    result+="</td>";
    result+=checkEndRow( col,3 );
  }
  finishRow( col, 3) ;
  result+="</table><br><br>"; 
  QString path, fileName;
  OTUtils::getLastPotPic( m_RecordId, fileName );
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
  result+="<br>";
  result+=readText(m_LabelList[m_LabelList.size()-1]);
  return result;

  //Let make the notes a multispan cell


}

void OTPotHistoryTopWidget::potEditSlot(){ 
  OTNewPotDlg myDlg( m_RecordId );
  if ( myDlg.execAndProceed() ) {
    //fillValues();
  }
}
void OTPotHistoryTopWidget::deletePotSlot(){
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
void OTPotHistoryTopWidget::newPictureSlot(){
  OTNewPicDlg myDlg(kPotPicType, m_RecordId,  this );
  if ( myDlg.execAndProceed() ) {
    //fillValues();
    
  }
}

void OTPotHistoryTopWidget::contextMenuEvent ( QContextMenuEvent * e ){
  QMenu menu(this);
  menu.addAction( potEdit );
  menu.addAction( newPicture );
  menu.addAction( deletePot );
  menu.exec(e->globalPos () );
}

QSize OTPotHistoryTopWidget::computeSizeForPrinting(QPrinter* pr){ 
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
