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
#include <QCoreApplication>
#include <QMessageBox>
#include <QContextMenuEvent>
#include "oteventdisplayview.h"
#include "otneweventdlg.h"
#include "otupdatetreehistoryevent.h"
#include "otutils.h"
#include "otmainwindow.h"

OTEventDisplayView::OTEventDisplayView(int recordId,QWidget *parent)
  : QWidget(parent)
{
  m_RecordId=recordId;
  box= new QVBoxLayout;
  treeL= new QLabel;
  typeL= new QLabel ;
  plannedL= new QLabel ;
  doneL= new QLabel ;
  potL= new QLabel ;
  notesL= new QLabel ;
  setLayout(box);
  editEvent= new QAction( tr( "Edit event" ), this );
  delEvent =new QAction( tr( "Delete event" ), this );
  connect( editEvent, SIGNAL( triggered() ), this,  SLOT( eventEditSlot() ) );
  connect( delEvent, SIGNAL( triggered() ), this,  SLOT( eventDelSlot() ) );
}


OTEventDisplayView::~OTEventDisplayView()
{
}


void OTEventDisplayView::eventEditSlot()
{
}
void OTEventDisplayView::eventDelSlot()
{ 
  int r=QMessageBox::warning(0,"",
			     tr("Do you really want to suppress this event? "),
			     QMessageBox::Yes,QMessageBox::No);
  if (r==QMessageBox::Yes) {
    //save treeId for later use
    int treeId=OTUtils::getEventTarget(m_RecordId);
    QString s;
    s.setNum(m_RecordId);
    s="DELETE FROM ttd_events WHERE eventId='"+s+"'";
    QSqlQuery q;
    if (!q.exec(s)) {
      qWarning("deletion event impossible");
    } else {
      OTDeleteTreeEventEvent* event= new  OTDeleteTreeEventEvent(m_RecordId,treeId);
      QCoreApplication::postEvent(OTUtils::getMainWindow(),event);
    }
  }
}

void OTEventDisplayView::fillValues()
{
  //remove all the QLabel from the layout
  QObjectList list=box->children();
  for (int i=0; i<list.size(); i++){
    QLabel* lab= dynamic_cast<QLabel*>(list.at(i));
    if (lab){
      box->removeWidget(lab);
    }
  }
  QSqlQuery query;
  QString sql, msg;
  sql.setNum(m_RecordId);
  sql="SELECT * FROM ttd_events WHERE eventId='"+sql+"'";
  //qWarning() << "event query "+ sql;
  if (query.exec(sql)) {
    query.next();
    OTUtils::getTreeName(query.value(2).toInt(),msg);
    treeL->setText(tr("Name of tree : ")+msg);
    treeL->setWordWrap(true);
    box->addWidget(treeL);
    OTUtils::getEventTypeName(query.value(3).toInt(), msg);
		   typeL->setText(tr("Type of event : ")+ msg );
    typeL->setWordWrap( true );
    box->addWidget(typeL);
    plannedL->setText( tr ("Planned for : " )+query.value(4).toDate().toString(QLocale().dateFormat(QLocale::ShortFormat)) );
    plannedL->setWordWrap( true );
    box->addWidget(plannedL);
    // if the date is not valid don't show it
    if (query.value(5).toDate().toString().isEmpty()) {
      msg=tr( "To do " );
    } else {
      msg= tr ("Done the : " )+query.value(5).toDate().toString(QLocale().dateFormat(QLocale::ShortFormat));
    }
    doneL->setText(msg );
    doneL->setWordWrap( true );
    box->addWidget(doneL);
    //event is potting and the pot is defined
    if (query.value(3).toInt()==3 && query.value(6).toInt()>0) {
      // to be transformed in getPotValue
      int potId= query.value(6).toInt();
      OTUtils::getPotName(potId, msg);
      potL->setText( tr( "In pot : " )+msg );
      potL->setWordWrap( true );
      box->addWidget(potL);
    }
    notesL->setText( tr("Notes : ")+query.value(7).toString() );
    notesL->setWordWrap( true );
    box->addWidget(notesL);

  } else {
    qWarning( "event query failed" );
  }
}
void OTEventDisplayView::contextMenuEvent(QContextMenuEvent* e)
{
  QMenu menu( this );
  menu.addAction( editEvent );
  menu.addAction( delEvent );
  menu.exec(e->globalPos () );
}

int   OTEventDisplayView::getRecordId(){
  return m_RecordId;
}
