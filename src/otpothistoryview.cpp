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
#include <QPushButton>

#include "otutils.h"
#include "otpothistorytopwidget.h"
#include "otlinenavwidget.h"
#include "otpotevent.h"
#include "otpothistoryview.h"
#include "otpicdisplay.h"

OTPotHistoryView::OTPotHistoryView(int recordId, QWidget *parent ):OTListView( parent )
{
    m_RecordId=recordId;
    m_NewButton->hide();
}


OTPotHistoryView::~OTPotHistoryView()
{
}



QString OTPotHistoryView::getSelectClause() {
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


QString OTPotHistoryView::getWhereClause() {
    return "";
}

QString OTPotHistoryView::getOrderClause() {
	return "ORDER BY thedate";
}

QWidget *OTPotHistoryView::buildRecordWidget(const QSqlQuery &q) {
    QWidget *theRow;
    //qWarning() << "OTTreeHistory::buildRecordWidget num " << q.value(0).toString(+" picId "+q.value(1).toString()+" eventId "+q.value(2).toString());
    if (q.value(1).toInt()==2) {
        //create pic display
        qWarning( "pic display" );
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
        qWarning( "event display" );
        theRow = new OTPotEvent(0, q.value(0).toInt());
    }
    return theRow;
}

void OTPotHistoryView::buildNavWidget()
{
    m_NavWidget=new OTLineNavWidget( this );
    m_NavWidget->setGeometry( 0, 0, width(), 237 );
    connect( m_NavWidget,  SIGNAL( modified() ), this, SLOT( loadPage() ) );
    initNavWidget();
}

void OTPotHistoryView::resizeEvent( QResizeEvent * event )
{
    m_NavWidget->setGeometry( QRect( 0, 1, width()-9, 55 ) );
    //m_NavWidget->layoutWidget-> setGeometry(m_NavWidget->size() );
    m_ScrollArea->setGeometry( QRect( 0, 56, width()-9, height() -56 ));
    QWidget::resizeEvent( event );
}

void OTPotHistoryView::initNavWidget()
{
    m_NavWidget->getSortBox()->hide ();
    QComboBox* box=m_NavWidget->getWhatBox();
    box->clear();
    box->insertItem(( int )kFilterHistoryAll, tr( "all" ) );
    box->insertItem(( int ) kFilterHistoryEvents, tr( "events" ) );
    box->insertItem(( int )kFilterHistoryPictures, tr( "pictures" ) );

}

OTListViewItem* OTPotHistoryView::buildTopWidget()
{
    OTListViewItem* theRow=new OTPotHistoryTopWidget( 0, m_RecordId );
    return theRow;
}

bool OTPotHistoryView::canPrint()
{
    return true;
}

QString OTPotHistoryView::getSelectClause1()
{
    return "SELECT potEventId AS id, 1 AS type, start_date AS thedate " + getWhereClause1();
}

QString OTPotHistoryView::getSelectClause2()
{
    return "SELECT photoId AS id, 2 AS type, date AS thedate "+ getWhereClause2();
}


QString OTPotHistoryView::getWhereClause1()
{
    QString s;
    s.setNum( m_RecordId );
    return "FROM ttd_potevents WHERE ttd_potevents.potId="+s;
}


QString OTPotHistoryView::getWhereClause2()
{
    QString s;
    s.setNum( m_RecordId );
    return "FROM ttd_photos WHERE ttd_photos.refId="+s+" AND  ttd_photos.kind=2";
}

QString OTPotHistoryView::getQuerySentence()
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

int OTPotHistoryView::countResults( QString s )
{

    QSqlQuery q;
    int n=0;
    if(q.exec(s) && q.next()) {
        //q.size()>0 && q.next()) {
        n=q.value(0).toInt();
        //qWarning( "count total result" );
        s.setNum( n );
        //qWarning() << s;
    } else {
        qWarning( "no exec" );
    }
    return n;
}

int OTPotHistoryView::countTotalRecords()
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

QString OTPotHistoryView::loadForHtml(QString imDir, QPrinter*pr, int colNum )
{
     QString result="";
//     OTPotHistoryTopWidget* truc=  new OTPotHistoryTopWidget(0, m_RecordId );
//     result+= truc->exportToHtml( imDir );
//     delete truc;
//     //qWarning("ottreehistoryview loadForHtml" );
//     QString msg;
//     msg.setNum( m_RecordId );
//     //qWarning() << " record Id "+msg;
    result+=OTListView::loadForHtml( imDir, pr, colNum );
    //qWarning( result.toAsci
    return result;
}

int OTPotHistoryView::getRecordId()
{
    return m_RecordId;
}
