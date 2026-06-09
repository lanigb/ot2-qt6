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
#include <QPushButton>

#include "ottreehistoryview.h"
#include "otabstractnavwidget.h"
#include "otlinenavwidget.h"
#include "otpicdisplay.h"
#include "oteventdisplay.h"
#include "ottreehistorytopwidget.h"
#include "ottreehistorybotttomwidget.h"

OTTreeHistoryView::OTTreeHistoryView(int treeId, QWidget* parent)
 : OTListView(parent)
{
    m_RecordId=treeId;
    m_NewButton->hide();
    OTUtils::buildTreeAncestors(m_TreeAncestors,m_RecordId);
    //m_NavWidget->alignWidgets();
}


OTTreeHistoryView::~OTTreeHistoryView()
{
    qWarning( "deleted" );
}

void OTTreeHistoryView::resizeEvent( QResizeEvent * event )
{
    m_NavWidget->setGeometry( QRect( 0, 1, width()-9, 55 ) );
    //m_NavWidget->layoutWidget-> setGeometry(m_NavWidget->size() );
    m_ScrollArea->setGeometry( QRect( 0, 56, width()-9, height() -56 ));
    QWidget::resizeEvent( event );

}

void OTTreeHistoryView::buildNavWidget()
{
    m_NavWidget=new OTLineNavWidget( this );
    m_NavWidget->setGeometry( 0, 0, width(), 237 );
    connect( m_NavWidget,  SIGNAL( modified() ), this, SLOT( loadPage() ) );
    initNavWidget();
}

OTListViewItem* OTTreeHistoryView::buildTopWidget()
{
     OTTreeHistoryTopWidget* truc=  new OTTreeHistoryTopWidget(0, m_RecordId );
     //qWarning("treehistory top widget built");
     return truc;

}

QString OTTreeHistoryView::getSelectClause()
{
    QString result;
    int myCase;
    if ( m_NavWidget!=0 ) {
        myCase=m_NavWidget->getWhatBox()->currentIndex();
    } else {
        myCase=kFilterHistoryAll;
    }
  switch ( myCase) {
    case kFilterHistoryAll:
    default:
        result = getSelectClause1()+ " UNION ALL " +getSelectClause2();
        break;
    case kFilterHistoryEvents:
        result = getSelectClause1();
        break;
    case kFilterHistoryPictures:
        result =getSelectClause2();
        break;
    }
    return result;
}


QString OTTreeHistoryView::getOrderClause()
{
    QString s =" ORDER BY thedate ";
    return s;
}

QString OTTreeHistoryView::getSelectClause1()
{
    return "SELECT eventId AS id, 1 AS type, done_date AS thedate " + getWhereClause1();
}

QString OTTreeHistoryView::getSelectClause2() {
    return "SELECT photoId AS id, 2 AS type, date AS thedate "+ getWhereClause2();
}


QString OTTreeHistoryView::getWhereClause1()
{
    QString result, start, end, treeId,orStr;
    result=" FROM ttd_events WHERE ";
    orStr=" ";
    QList<OTTreePeriod>::iterator i;
    for(i=m_TreeAncestors.begin();i<m_TreeAncestors.end();i++){
        result+=orStr+"(";
        start=(*i).start.toString(Qt::ISODate);
        end=(*i).end.toString(Qt::ISODate);
        treeId.setNum((*i).treeId);
        result+="ttd_events.treeId="+treeId+" AND ttd_events.done_date!=\"0000-00-00\" AND ttd_events.done_date<=\""+end+"\" AND ttd_events.done_date >=\""+start+"\")" ;
        orStr=" OR ";
    }
    return result;
}

QString OTTreeHistoryView::getWhereClause2()
{
    QString result, start, end, treeId,orStr;
    result=" FROM ttd_photos WHERE ";
    QList<OTTreePeriod>::iterator i;
    orStr=" ";
    for(i=m_TreeAncestors.begin();i<m_TreeAncestors.end();i++){
        result+=orStr+"(";
        start=(*i).start.toString(Qt::ISODate);
        end=(*i).end.toString(Qt::ISODate);
        treeId.setNum((*i).treeId);
        result+="( ttd_photos.kind=1 AND ttd_photos.refId="+treeId+" AND ttd_photos.date<=\""+end+"\" AND ttd_photos.date >=\""+start+"\") )" ;
        orStr=" OR ";
    }
    //qWarning() << "join1 " << result;
    return result;
}

void OTTreeHistoryView::initNavWidget()
{
    m_NavWidget->getSortBox()->hide ();
    QComboBox* box=m_NavWidget->getWhatBox();
    box->clear();
    box->insertItem(( int )kFilterHistoryAll, tr( "all" ) );
    box->insertItem(( int ) kFilterHistoryEvents, tr( "events" ) );
    box->insertItem(( int )kFilterHistoryPictures, tr( "pictures" ) );
    //qWarning( "build nav widget" );


}

int OTTreeHistoryView::countTotalRecords()
{
    QSqlQuery q;
    QString s;
    int n=0;
    int myCase;
    if ( m_NavWidget!=0 ) {
        myCase=m_NavWidget->getWhatBox()->currentIndex();
    } else {
        myCase=kFilterHistoryAll;
    }
    switch(myCase) {
    case kFilterHistoryAll:
    default:
        //mySQL 4.0.x  doesn't support nested statements needed to count the number of
        //result in just one statement. In order to avoid requesting a 4.1 server, we will
        //count the number of result by adding the number of events and the number of pics
        n =countResults( "SELECT COUNT(*) "+ getWhereClause1());
        n+=countResults( "SELECT COUNT(*) "+ getWhereClause2());
        break;
    case kFilterHistoryEvents:
        n =countResults( "SELECT COUNT(*) "+ getWhereClause1() ) ;
        break;
    case kFilterHistoryPictures:
        n =countResults( "SELECT COUNT(*) "+ getWhereClause2() ) ;
        break;
    }
    //qWarning( "count total record" );
    s.setNum( n );
    //qWarning() << s;
    setTotalRecords(n);
    return n;
}

QString OTTreeHistoryView::getQuerySentence()
{
    QString s;
    s = getOrderClause();
    if ( m_NavWidget!=0 ) {
        if(!m_NavWidget->orderAsc() && !s.isEmpty()) {
            s+=" DESC";
        }
    }
    s = getSelectClause()+" "+s+" "+getLimitClause();
    qWarning() << s;
    return s;
}

int OTTreeHistoryView::countResults( QString s )
{
    QSqlQuery q;
    int n=0;
    if(q.exec(s) && q.next()) {
        //q.size()>0 && q.next()) {
        n=q.value(0).toInt();
        //qWarning() << s;
        //qWarning( "count total results tree history " );
        s.setNum( n );
        //qWarning() << s;
    } else {
        qWarning( "no exec" );
    }
    return n;
}

QWidget * OTTreeHistoryView::buildRecordWidget(const QSqlQuery &q)
{


    QWidget *theRow;
    //qWarning() << "OTTreeHistory::buildRecordWidget num " << q.value(0).toString(+" picId "+q.value(1).toString()+" eventId "+q.value(2).toString());
    if (q.value(1).toInt()==2) {
        //create pic display
        theRow = new OTPicDisplay(0, q.value(0).toInt());
        theRow->setMinimumHeight(OTUtils::picDisplayMaxHeight);
        if ( parent() ) {
            connect( theRow,
             SIGNAL( picFullSizeSig(int ) ),
             parentWidget()->parentWidget()->parentWidget()->parentWidget() ,
              SLOT(picFullSizeNewTab( int )  ) );
        }

    } else {
        //create event display
        theRow = new OTEventDisplay(0, q.value(0).toInt());
    }
    return theRow;
}

bool OTTreeHistoryView::canPrint()
{
    return true;
}

QString OTTreeHistoryView::getWhereClause()
{
    return "";
}

OTListViewItem* OTTreeHistoryView::returnBottomWidget()
{
    qWarning( "return bottom" );
    return new OTTreeHistoryBotttomWidget( 0, m_RecordId );

}

OTListViewItem* OTTreeHistoryView::buildBottomWidget()
{
    OTListViewItem* result=0;
    if ( m_NavWidget) {
        int myCase=m_NavWidget->getWhatBox()->currentIndex();
        if ( myCase==kFilterHistoryAll || myCase==kFilterHistoryEvents ) {
            QString s;
            s.setNum(  m_NavWidget->startBoxValue()+m_NavWidget->range() );
            qWarning() << "Must Build "+s;
            if ( m_NavWidget->startBoxValue()+m_NavWidget->range()==totalResult ) {
                result= returnBottomWidget();
            }
        }
    }
    return result;
}

int OTTreeHistoryView::getRecordId()
{
    return m_RecordId;
}

void OTTreeHistoryView::updateTopWidget(){
  OTTreeHistoryTopWidget* w=dynamic_cast<OTTreeHistoryTopWidget*>(m_TopWidget);
  w->fillValues();
}
