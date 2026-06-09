/***************************************************************************
                          otneweventdlg.cpp  -  description
                             -------------------
    begin                : mar jui 22 2003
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
#include <QString>
#include <QSqlQuery>
#include <QMessageBox>
#include <QPushButton>
#include <QDateTime>
#include <QDateTimeEdit>
#include <QCheckBox>
#include <QLineEdit>
#include <QLabel>
#include <QGroupBox>
#include <QMessageBox>
#include <QCoreApplication>

#include "otneweventdlg.h"
#include "otutils.h"
#include "otindexedlistitem.h"
#include "otapplication.h"
#include "otmainwindow.h"
#include "otupdatetreehistoryevent.h"

OTNewEventDlg::OTNewEventDlg(int eventId, int forTreeId, QWidget *parent)
  : QDialog(parent) {
  setupUi( this );
  m_EventId=eventId;
  m_treeId=forTreeId;
  OTUtils::insertEventTypeChoice(eventType);
  OTUtils::insertPotChoice(potChoice);
  potChoice->setEnabled(false);
  if ( OTUtils::lang=="french" ) {
    plannedEdit->setDisplayFormat("dd-MM-yyyy");
    doneEdit->setDisplayFormat("dd-MM-yyyy");
  }
  doneEdit->setDate(QDate::currentDate());

  initListBox();
  if (m_EventId==0) {
    plannedEdit->setDate(QDate::currentDate());
    if(m_treeId>0) {
      selectTree(m_treeId);
      treeListBox->setEnabled( false );
    }

  } else {
    setGuiValues();
  }
  canAccept();
  //connections
  connect(eventType,SIGNAL(activated(int)), this, SLOT(updateGuiItemSlot()));
  connect(potChoice,SIGNAL(activated(int)), this, SLOT(updateGuiItemSlot()));
  connect(plannedEdit, SIGNAL(dateChanged ( const QDate &  ) ) , this, SLOT( canAccept() ) );
  connect(doneEdit, SIGNAL(dateChanged ( const QDate &  ) ) , this, SLOT( canAccept() ) );
  connect (treeListBox,SIGNAL(itemSelectionChanged () ), this, SLOT(updateGuiItemSlot()));
  connect( doneCheckBox, SIGNAL( toggled ( bool ) ), this, SLOT(canAccept() ) );
  connect(noteEdit,SIGNAL(textChanged()),this,SLOT(testReact()));
}

OTNewEventDlg::~OTNewEventDlg() {
}

void OTNewEventDlg::updateGuiItemSlot() {
  if ( ( eventType->itemData( eventType->currentIndex() ) ).toInt()==kPotting) {
    potChoice->setEnabled(true);
  } else {
    potChoice->setEnabled(false);
  }
  if (selectedTreeNum()>1 &&
      ( eventType->itemData( eventType->currentIndex() ) ).toInt()==kPotting &&
      ( potChoice->itemData( potChoice->currentIndex() ) ).toInt()>=0) {
    QMessageBox::warning( this, "OT2",
			  tr("When repotting, you can put only one tree in each pot"),
			  "OK");
    treeListBox->setSelectionMode(QAbstractItemView::SingleSelection);
  } else if (m_EventId==0){
    treeListBox->setSelectionMode(QAbstractItemView::ExtendedSelection);
  }
  canAccept();
}

void OTNewEventDlg::canAccept() {
  bool enable=true;
  if (selectedTreeNum()<1) {
    enable=false;
  }
  if (!plannedEdit->date().isValid()) {
    enable=false;
  }
  if (doneCheckBox->isChecked() && !doneEdit->date().isValid()) {
    enable=false;
  }
  if (doneCheckBox->isChecked() &&
      plannedEdit->date()>doneEdit->date()) {
    QString msg=tr( "Done date is before planned date." );
    QMessageBox::warning(this, tr( "Date problem" ),msg,
			 QMessageBox::Ok);
    //enable=false;
    doneEdit->setDate(plannedEdit->date() );
  }
  if (( eventType->itemData( eventType->currentIndex() ) ).toInt()<1) {
    enable=false;
  }
  buttonOk->setEnabled(enable);
}

void  OTNewEventDlg::initListBox() {
  QString s="SELECT treeId,name FROM ttd_trees WHERE 1 ORDER BY name";
  QSqlQuery q;
  if (q.exec(s)) {
    while (q.next()) {
      // OTIndexedListItem* item=
      new OTIndexedListItem(q.value(0).toInt(),
			    treeListBox,
			    q.value(1).toString());

    }
  }
}

int OTNewEventDlg::selectedTreeNum() {
  // int i,n,selCount=0;
  // 	for(i=0, n=treeListBox->count(); i<n; i++) {
  //         if (treeListBox->isItemSelected(treeListBox->item( i ))) {
  //             selCount++;
  //         }
  //     }

  return treeListBox->selectedItems().size();
}

void OTNewEventDlg::setGuiValues() {
  // first select the event data
  QString str;
  str.setNum(m_EventId);
  str="SELECT * FROM ttd_events WHERE eventId='"+str+"'";
  QSqlQuery q;
  q.exec(str);
  q.next();
  //when editing only one event, single selection must be imposed
  treeListBox->setSelectionMode(QAbstractItemView::SingleSelection);
  treeListBox->setEnabled( false );
  // select the tree of the event
  m_treeId=q.value(2).toInt();
  selectTree(m_treeId);
  // select the type of item
  int type=q.value(3).toInt();
  int index;
  //eventType->selectMappedItem(type);
  index=eventType->findData( type );
  eventType->setCurrentIndex( index );
  //if event= potting, select the good pot
  if (type==kPotting && q.value(6).toInt()!=0) {// NULL is represented by "0"
    index=potChoice->findData( q.value(6).toInt());
    potChoice->setCurrentIndex( index ) ;
    //potChoice->selectMappedItem( q.value(6).toInt());
  }
  //set the date to the planned date edit
  plannedEdit->setDate(q.value(4).toDate());
  QDate doneDat = q.value(5).toDate();
  if(doneDat.isValid()) {
    doneEdit->setDate(doneDat);
    doneCheckBox->setChecked(true);
  }
  // set the comment
  noteEdit->setText(q.value(7).toString());
  canAccept();
}

void OTNewEventDlg::selectTree(int treeId) {
  // look for the item in the list box that represents the tree of the event
  OTIndexedListItem* item;
  int n=treeListBox->count();
  for(int i=0; i<n; i++) {
    item=dynamic_cast<OTIndexedListItem*>(treeListBox->item(i));
    if(item)
      item->setSelected(item->getIndex()==treeId);
    else
      break;
  }
}

int OTNewEventDlg::execAndProceed() {
  int result = exec();
  if(result == QDialog::Accepted) {
    QSqlQuery q;
    QString sql,msg;
    if(m_EventId) {
      // update event
      OTIndexedListItem* item=dynamic_cast<OTIndexedListItem*>
	(treeListBox->selectedItems()[0]);
      msg.setNum(eventType->itemData(eventType->currentIndex() ).toInt() );
      sql="UPDATE ttd_events SET event_kind='"+msg+"',";
      msg.setNum(item->getIndex());
      sql+="treeId='"+msg+"',";
      sql+="planned_date='"+plannedEdit->date().toString(Qt::ISODate)+"',";
      if (doneCheckBox->isChecked()) {
	sql+="done_date='"+doneEdit->date().toString(Qt::ISODate)+"',";
      } else
	sql+="done_date='0000-00-00',";
      if (( eventType->itemData(eventType->currentIndex() ) ).toInt()==kPotting &&
	  ( potChoice->itemData( potChoice->currentIndex() ) ).toInt()>=0) {
	msg.setNum(potChoice->itemData( potChoice->currentIndex() ) .toInt());
	sql+="potId='"+msg+"',";
      }
      
      QString noBug=noteEdit->toPlainText();
      qWarning("going to crash...");
      qWarning() << noBug;
      OTUtils::cleanString(noBug);
      sql+="notes='"+noBug+"'";
      msg.setNum(m_EventId);
      sql+=" WHERE eventId='"+msg+"'";
      //qWarning() << sql;
      if (q.exec(sql)) {
	OTUtils::setLastCommit();
	OTUpdateTreeEventEvent* event= new OTUpdateTreeEventEvent(m_EventId,item->getIndex());
	QCoreApplication::postEvent(OTUtils::getMainWindow(),event);
	if (doneCheckBox->isChecked() &&
	    ( eventType->itemData( eventType->currentIndex() ).toInt()==kPotting) ){
	  OTUtils::generatePotEvent(potChoice->itemData( potChoice->currentIndex()).toInt(),
				    item->getIndex(),doneEdit->date().toString(Qt::ISODate));
	}

      }
    }
    else {
      OTAddTreeEventEvent* e= new OTAddTreeEventEvent;
      for (int i = 0; i < treeListBox->selectedItems().size(); i++) {

	OTIndexedListItem* item=dynamic_cast<OTIndexedListItem*>
	  (treeListBox->selectedItems()[i]);
	int treeId=item->getIndex();
	e->addRecord(treeId);
	QString eventId;
	sql="SELECT (MAX(eventId)+1) FROM ttd_events";
	if ( q.exec( sql ) ) {
	  q.next();
	  //some problems when event id =0
	  int newId= q.value(0 ).toInt();
	  if ( newId<1 ) {
	    newId=1;
	  }
	  eventId.setNum(newId );
	  msg.setNum(treeId);
	  qWarning() << "tree id "+msg;
	  //insert new event in the db
	  sql="INSERT INTO ttd_events (eventId,treeId,event_kind,planned_date,done_date,";
	  if (eventType->itemData( eventType->currentIndex() ).toInt()==kPotting && potChoice->itemData( potChoice->currentIndex() ).toInt()>0) {
	    sql+="potId,";
	  }
	  sql+="notes)";
	  sql+=" VALUES ('"+eventId+"','"+msg+"',";
	  msg.setNum(eventType->itemData( eventType-> currentIndex() ).toInt() );
	  sql+="'"+msg+"',";
	  msg=plannedEdit->date().toString(Qt::ISODate);
	  sql+="'"+msg+"',";
	  if (doneCheckBox->isChecked()) {
	    msg=doneEdit->date().toString(Qt::ISODate);
	  } else {
	    msg="0000-00-00";
	  }
	  sql+="'"+msg+"',";
	  if (eventType->itemData( eventType-> currentIndex() ).toInt()==kPotting && potChoice->itemData( potChoice->currentIndex() ).toInt()>0) {
	    msg.setNum(potChoice->itemData( potChoice-> currentIndex()).toInt() );;
	    sql+="'"+msg+"',";
	  }
	  msg=noteEdit->toPlainText();
	  qWarning() << " before cleaning ..." +msg;
	  OTUtils::cleanString(msg);
	  sql+="'"+ msg+"')";
	  qWarning("before query exec...");
	  qWarning() << sql;
	  if(q.exec(sql)) {
	    OTUtils::setLastCommit();

	    if (doneCheckBox->isChecked() && eventType->itemData( eventType->currentIndex() ).toInt()==kPotting) {
	      OTUtils::generatePotEvent(potChoice->itemData( potChoice->currentIndex()).toInt(),
					treeId,doneEdit->date().toString(Qt::ISODate));
	    }
	  } else {
	    qWarning(" insert query failure");
	  }
	} else {
	  qWarning( "select max query failure" );
	}
      }
      QCoreApplication::postEvent(OTUtils::getMainWindow(),e);
    }
  }     
    return result;
}

void  OTNewEventDlg::testReact(){
  QString s= noteEdit->toPlainText();
  qWarning() << s;
}
