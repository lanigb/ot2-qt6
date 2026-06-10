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
#include <QComboBox>
#include <QDate>
#include <QPushButton>
#include "oteventview.h"
#include "otutils.h"
#include "oteventnavwidget.h"
#include "oteventsummary.h"
#include "otneweventdlg.h"
#include "otapplication.h"
#include "oteventnavwidget.h"


OTEventView::OTEventView(QWidget *parent)
  : OTListView(parent)
{
  m_NewButton->setText( tr( "Add an event") );
}


OTEventView::~OTEventView()
{
}


QString OTEventView::getSelectClause() {
  return "SELECT ttd_events.eventId";
}

QString OTEventView::getFromClause() {
  QString result;
  result = "FROM ttd_events";
  switch(m_NavWidget->getSortBox()->currentIndex() ) {
  case kSortEventByTreeName:
  default:
    result+= " LEFT JOIN ttd_trees ON ttd_events.treeId=ttd_trees.treeId";
    break;
  case kSortEventBySpeciesLName:
  case kSortEventBySpeciesCName:
    result+= " LEFT JOIN ttd_trees ON ttd_events.treeId=ttd_trees.treeId";
    result+= " LEFT JOIN ttd_species ON ttd_trees.species=ttd_species.speciesId";
    break;
  case kSortEventByDate:
    break;
  }
  return result;
}

QString OTEventView::getWhereClause() {
  QString result;
  switch ( m_NavWidget->getWhatBox()->currentIndex() ) {
  case kAllEvents:
  default:
    result = "WHERE 1";
    break;
  case kTodoEvents  :
    result = "WHERE ttd_events.done_date='0000-00-00'";
    break;
  case kDoneEvents:
    result = "WHERE ttd_events.done_date!='0000-00-00'";
    break;
  case kImminentEvents:
    QDate date=QDate::currentDate();
    date=date.addMonths( 1 );
    result= "WHERE (ttd_events.done_date='0000-00-00'AND ttd_events.planned_date <='"
      +date.toString(Qt::ISODate )+"')";
  }
  OTEventNavWidget* nav= dynamic_cast<OTEventNavWidget*>(m_NavWidget);
  int kind=nav->eventKind();
  if (kind > 0){
    QString kindStr;
    kindStr.setNum(kind);
    result +=" AND ttd_events.event_kind ="+kindStr;
  }
  return result;
}

QString OTEventView::getOrderClause() {
  QString result;
  switch(m_NavWidget->getSortBox()->currentIndex()) {
  case kSortEventByTreeName:
  default:
    result = "ORDER BY ttd_trees.name";
    break;
  case kSortEventBySpeciesLName:
    result = "ORDER BY ttd_species.genus,ttd_species.species,ttd_species.variety";
    break;
  case kSortEventBySpeciesCName:
    result = "ORDER BY ttd_species."+OTUtils::lang;
    break;
  case kSortEventByDate:
    if (m_NavWidget->getWhatBox()->currentIndex()!=kDoneEvents)
      result = "ORDER BY ttd_events.planned_date";
    else
      result = "ORDER BY ttd_events.done_date";
    break;
  }
  return result;
}

void OTEventView::initNavWidget()
{
  //OTUtils::insertTreeType( m_NavWidget->getWhatBox() );
  m_NavWidget->getWhatBox()->clear();
  m_NavWidget->getWhatBox()->insertItem((int) kAllEvents, tr( "all events" ) );
  m_NavWidget->getWhatBox()->insertItem((int)kTodoEvents,tr( "to do events" ) );
  m_NavWidget->getWhatBox()->insertItem((int)kDoneEvents, tr( "done events" ) );
  m_NavWidget->getWhatBox()->insertItem((int )kImminentEvents, tr( "imminent events" ) );

  m_NavWidget->getSortBox()->clear();
  m_NavWidget->getSortBox()->insertItem((int) kSortTreeByName, tr( "name" ) );
  m_NavWidget->getSortBox()->insertItem((int) kSortTreeBySpeciesLName, tr( "species (latin name)" ) );
  m_NavWidget->getSortBox()->insertItem((int) kSortTreeBySpeciesCName, tr( "species (common name)" ) );
  m_NavWidget->getSortBox()->insertItem((int) kSortTreeByDate, tr( "date" ) );
  m_NavWidget->fillValues( OTUtils::eventType, OTUtils::eventSort,
			   OTUtils::eventNum, OTUtils::eventStart,
			   OTUtils::eventAsc);
}

QWidget * OTEventView::buildRecordWidget(const QSqlQuery &q) {
  int id= q.value( 0 ).toInt();
  OTEventSummary* summ= new OTEventSummary(0, id);
  connect( summ,  SIGNAL( reload() ), this, SLOT( loadPage() ) );
  return summ;
}

void OTEventView::newRecordSlot()
{
  OTNewEventDlg  myDlg;
  (void) myDlg.execAndProceed();
}

bool OTEventView::canPrint()
{
  //qWarning( "event view" );
  return true;
}

void OTEventView::buildNavWidget() {

  m_NavWidget=new OTEventNavWidget( this );
  m_NavWidget->setGeometry( 0, 0, width(), 260 );
  connect( m_NavWidget,  SIGNAL( modified() ), this, SLOT( loadPage() ) );
  m_NavWidget->show();

}
void  OTEventView::resizeEvent( QResizeEvent * event ){
  m_NavWidget->setGeometry( QRect( 0, 1, width()-9, 174 ) );
  m_NewButton->setGeometry( QRect( 0, 174, width()-9, 30));
  m_ScrollArea->setGeometry( QRect( 0, 214, width()-9, height() -214 ));
}

QString OTEventView::getLimitClause() {
    QString result="";
    // if ( m_NavWidget!=0 ) {
//         QString start,num;
//         start.setNum(m_NavWidget->getStartBox()->value());
//         num.setNum(m_NavWidget->range());
//         result= "LIMIT "+start+","+num;
//     }
    return result;
}
