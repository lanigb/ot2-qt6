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
#include <QVBoxLayout>
#include <QFrame>
#include <QMessageBox>
#include <QMenu>
#include <QContextMenuEvent>
#include <QCoreApplication>
#include <QPushButton>
#include <QFont>


#include "oteventdisplay.h"
#include "otutils.h"
#include "otneweventdlg.h"
#include "otmainwindow.h"
#include "otupdatetreehistoryevent.h"

OTEventDisplay::OTEventDisplay(QWidget* parent, int recordId): OTListViewItem(parent, recordId)
{
  layout=new QGridLayout;
  mainLayout =new QVBoxLayout;
  m_Frame=0;
  openPot=0;

  mainLayout->addLayout( layout );
  fillValues();
  setLayout( mainLayout );
  deleteEvent=new QAction( tr( "Delete event" ),  this );
  editEvent=new QAction( tr( "Edit event" ), this );
  connect( editEvent, SIGNAL(triggered() ), this, SLOT( editEventSlot() ) );
  connect( deleteEvent, SIGNAL(triggered() ), this, SLOT( deleteEventSlot() ) );

}


OTEventDisplay::~OTEventDisplay()
{
}

void OTEventDisplay::fillValues()
{
  if (openPot){
    delete openPot;
    openPot=0;
  }
  m_PotId=0;
  if ( m_LabelList.size()>0 ) {
    QList<QWidget*>::iterator i;
    for ( i=m_LabelList.begin();i<m_LabelList.end();i++ ) {
      //( *i )-> text().toLatin1() ;
      delete (* i );
    }
  }
  m_LabelList.clear();
  if ( m_Frame!=0 ) {
    delete m_Frame;
    m_Frame=0;
  }
  QSqlQuery query;
  QString sql, msg;
  int row, col;
  row=col=0;
  sql.setNum(m_RecordId);
  sql="SELECT * FROM ttd_events WHERE eventId='"+sql+"'";
  //qWarning() << "event query "+ sql;
  if (query.exec(sql)) {
    query.next();
    OTUtils::getEventTypeName(query.value(3).toInt(), msg);
    QLabel* label=new QLabel( msg );
    label->setWordWrap( true );
    layout->addWidget(label, row, col);
    m_LabelList.append( label );
    col+=1;
    label= new QLabel( tr ("Planned for : " )+query.value(4).toDate().toString(QLocale().dateFormat(QLocale::ShortFormat)) );
    label->setWordWrap( true );
    layout->addWidget(label, row, col );
    m_LabelList.append( label );
    col=0;
    row+=1;

    // if the date is not valid don't show it
    if (query.value(5).toDate().toString().isEmpty()) {
      msg=tr( "To do " );
    } else {
      msg= tr ("Done the : " )+query.value(5).toDate().toString(QLocale().dateFormat(QLocale::ShortFormat));
    }
    label=new QLabel( msg );
    label->setWordWrap( true );
    layout->addWidget(label, row, col );
    m_LabelList.append( label );
    col+=1;
    //event is potting and the pot is defined
    if (query.value(3).toInt()==3 && query.value(6).toInt()>0) {
      // to be transformed in getPotValue
      qWarning("but constructed");
      QHBoxLayout* hb =new QHBoxLayout;
      label= new QLabel( tr( "In pot : " ));
      hb->addWidget(label);
      m_LabelList.append(label);
      m_PotId= query.value(6).toInt();
      OTUtils::getPotName(m_PotId, msg);
      QPushButton* but= new QPushButton(msg );
      hb->addWidget(but);
      layout->addLayout(hb, row, col );
      QFont font= but->font();
      font.setItalic(true);
      font.setUnderline(true);
      but->setFont(font);
      //but->setAlignment(Qt::AlignLeft);
      but->setFlat(true);
      but->setToolTip(tr("open pot history"));
      connect(but, SIGNAL(clicked()), this,SLOT(openPotHistorySlot()));
      //label=new QLabel( tr( "In pot : " )+msg );
      m_LabelList.append( but );
      openPot=new QAction(tr("See current pot history"),this);
      connect(openPot,SIGNAL(triggered()),this, SLOT(openPotHistorySlot()));
      col+=1;
    }
    if ( col>1 ) {
      col=0;
      row+=1;
    }
    if (!query.value(7).toString().isEmpty()) {
      label=new QLabel( query.value(7).toString() );
      label->setWordWrap( true );
      layout->addWidget(label, row, col );
      m_LabelList.append( label );
    }
  } else {
    qWarning( "event query failed" );
  }
  m_Frame = new QFrame(0);
  m_Frame->setObjectName(QString::fromUtf8("m_Frame"));
  m_Frame->setFrameShape(QFrame::HLine);
  mainLayout->addWidget( m_Frame );
}

void OTEventDisplay::editEventSlot()
{
  OTNewEventDlg myDlg(m_RecordId);
  (void)myDlg.execAndProceed();
}

void OTEventDisplay::deleteEventSlot()
{

  int r=QMessageBox::warning(0,"",
			     tr("Do you really want to suppress this event? "),
			     QMessageBox::Yes,QMessageBox::No);
  //save the target id of the event before it gets unvalid
  int targetId=OTUtils::getEventTarget(m_RecordId);
  if (r==QMessageBox::Yes) {
    QString s;
    s.setNum(m_RecordId);
    s="DELETE FROM ttd_events WHERE eventId='"+s+"'";
    QSqlQuery q;
    if (!q.exec(s)) {
      qWarning("deletion event impossible");
    }
    //send a treeeventupdate event to the main window
    OTDeleteTreeEventEvent* event = new OTDeleteTreeEventEvent(m_RecordId,targetId);
    QCoreApplication::postEvent( OTUtils::getMainWindow(),event );
    hide();
  }
}

void OTEventDisplay::contextMenuEvent( QContextMenuEvent * e )
{
  QMenu menu(this);
  menu.addAction(editEvent);
  menu.addAction( deleteEvent );
  if (openPot){
    menu.addAction(openPot);
  }
  menu.exec(e->globalPos () );
}

QString OTEventDisplay::exportToHtml(QString imDir,QPrinter* )
{
  QString result="<table border=\"0\" cellpadding=\"1\"> \n";
  int i;
  int col=0;
  for (i=0;i<m_LabelList.size();i++ ) {
    if ( col==0 ) {
      result+="<tr>";
    }
    result+= "<td>";

    if ( i==0 ) {//title
      result+="<h3>"+readText(m_LabelList[i])+"</h3>";
    } else {
      result+=readText(m_LabelList[i]);
    }

    result   +="</td>";
    if ( col==1 ) {
      result+="</tr>";
      col=0;
    } else {
      col++;
    }


  }
  if ( col==1 ) {
    result+="<td> </td></tr>";
  }
  result+="</table>";
  //qWarning( "event display export" );
  result+="<br><br>";
  return result;
}



void  OTEventDisplay::openPotHistorySlot(){
  OTUtils::getMainWindow()->potHistoryNewTab(m_PotId);
}
