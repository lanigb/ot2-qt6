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
#include <QGridLayout>
#include <QLabel>
#include <QSqlQuery>
#include <QString>
#include <QPixmap>
#include <QVariant>
#include <QDate>
#include <QSqlError>
#include <QMenu>
#include <QContextMenuEvent>
#include <QTextEdit>
#include <QMessageBox>
#include <QEvent>
#include <QCoreApplication>

#include"otutils.h"
#include "oteventsummary.h"
#include "otneweventdlg.h"
#include "otmainwindow.h"
#include "otupdatetreehistoryevent.h"

OTEventSummary::OTEventSummary(QWidget *parent, int recordId)
    : OTListViewItem(parent,  recordId)
{
      setMaximumWidth( 300 );
    setMaximumHeight( 150 );
    grid=new QGridLayout( this );
    treeName=new QLabel( this );
    treeName->setWordWrap( true );
    eventKind=new QLabel( this );
    eventKind->setWordWrap( true );
    startDate=new QLabel( this );
    startDate->setWordWrap( true );
    endDate=new QLabel( this );
    endDate->setWordWrap( true );
    notes= new QLabel( this );
    //notes->setReadOnly( true );
    grid->addWidget( treeName, 0, 0, 1, 1 );
    grid->addWidget( eventKind, 0, 1, 1, 1 );
    grid->addWidget( startDate, 1, 0 , 1, 1 );
    grid->addWidget( endDate, 1, 1, 1, 1 );
    grid->addWidget( notes, 2, 0, 2, 2 );
    deleteEvent=new QAction( tr( "Delete event" ),  this );
    editEvent=new QAction( tr( "Edit event" ), this );
    closeEvent=new QAction( tr( "Mark event as done" ), this );
    openTreeHistory= new QAction(tr("See tree history"),this);
    connect( deleteEvent, SIGNAL(triggered() ), this, SLOT( deleteEventSlot() ) );
    connect( editEvent, SIGNAL(triggered() ), this, SLOT( editEventSlot() ) );
    connect( closeEvent, SIGNAL(triggered() ), this, SLOT( closeEventSlot() ) );
    connect(this,SIGNAL(eventNewTabSig(int)),OTUtils::getMainWindow(),SLOT(eventDisplayViewNewTab(int)));
    connect(openTreeHistory,SIGNAL(triggered()),this,SLOT(openTreeHistorySlot()));
    fillValues();
}
OTEventSummary::~OTEventSummary()
{

}
void OTEventSummary::editEventSlot()
{
    OTNewEventDlg myDlg(m_RecordId);
    (void)myDlg.execAndProceed();
}
void OTEventSummary::contextMenuEvent( QContextMenuEvent * e )
{
    QMenu menu(this);
    menu.addAction(editEvent);
    if (  endDate->text()==tr("To do ")) {
        menu.addAction( closeEvent );
    }
    menu.addAction( deleteEvent );
    menu.addAction(openTreeHistory);
    menu.exec(e->globalPos () );
}
void OTEventSummary::fillValues()
{
    QSqlQuery query;
    QString sql;
    sql.setNum(m_RecordId);
    sql="SELECT * FROM ttd_events WHERE eventId='"+sql+"'";
    //qWarning() << sql;
    if (query.exec(sql)) {
        query.next();
        startDate->setText(tr("Planned for : ")+query.value(4).toDate().toString(QLocale().dateFormat(QLocale::ShortFormat)));
        // if the date is not valid don't show it
        if (query.value(5).toDate().isNull()) {
            endDate->setText(tr("To do "));
        } else {
            endDate->setText(tr("Done the : ")+query.value(5).toDate().toString(QLocale().dateFormat(QLocale::ShortFormat)));
        }
        QString msg;
        OTUtils::getEventTypeName(query.value(3).toInt(), msg);
	qWarning() << "event kind " +msg;
        eventKind->setText(msg);                    
        OTUtils::getTreeName(query.value(2).toInt(), msg);
        treeName->setText(msg);

        //event is potting and the pot is defined
        if (query.value(0).toInt()==kPotting && query.value(6).toString().length()>0) {
            // to be transformed in getPotValue
            int potId= query.value(6).toInt();
            OTUtils::getPotName(potId, msg);
            eventKind->setText( eventKind->text() +" "+tr( "in pot" )+msg );
        }
        notes->setText(query.value(7).toString());
    }
}

void OTEventSummary::deleteEventSlot()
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
    OTDeleteTreeEventEvent *event =new OTDeleteTreeEventEvent(m_RecordId,targetId);
    QCoreApplication::postEvent( OTUtils::getMainWindow(),event );
  }
}

void OTEventSummary::closeEventSlot()
{
    QDate today=QDate::currentDate();
    QString str=tr("Do you want to close this event with today's date?").arg(today.toString(QLocale().dateFormat(QLocale::ShortFormat)));
    int r=QMessageBox::warning(0,"",str,QMessageBox::Yes,QMessageBox::No);
    if (r==QMessageBox::Yes) {
        //update db
        QString id;
        id.setNum(m_RecordId);
        str="UPDATE ttd_events SET done_date='"+today.toString(Qt::ISODate)+"' WHERE eventId='"+id+"'";
        //qWarning() << str;
        QSqlQuery q;
        if (q.exec(str)) {
            //qWarning("db updated");
            //if needed update the pot events
	  OTUtils::setLastCommit();
            str.setNum(m_RecordId);
            str="SELECT * FROM ttd_events WHERE eventId='"+str+"'";
            q.exec(str);
            q.next();
            if (q.value(3).toInt()==kPotting) {
                OTUtils::generatePotEvent(q.value(6).toInt(),q.value(2).toInt(),today.toString());
            }
        }
        fillValues();
    }
}

QString OTEventSummary::exportToHtml( QString,QPrinter* )
{
     QString result="<table border=\"0\" cellpadding=\"1\"> \n";
     result+="<tr><td>"+treeName->text()+"</td><td>"+eventKind->text()+"</td></tr>";
     result+="<tr><td>"+startDate->text()+"</td><td>"+endDate->text()+"</td></tr>";
     result+="<tr><td colspan=\"2\">"+notes->text()+"</td></tr></table>";
     return result;


}

  /** launch the history view of the tree to which the events
      belongs to*/
void OTEventSummary::openTreeHistorySlot(){
  OTUtils::getMainWindow()->treeHistoryNewTab(OTUtils::getEventTarget(m_RecordId) );
}

void OTEventSummary::mouseDoubleClickEvent ( QMouseEvent * event ){
  emit eventNewTabSig(m_RecordId);
}
