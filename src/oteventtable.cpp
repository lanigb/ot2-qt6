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
#include <QString>
#include <QSqlQuery>
#include <QVariant>

#include "oteventtable.h"
#include "otutils.h"

OTEventTable::OTEventTable(QWidget* parent): OTAbstractTableView(2, parent)
{
}


OTEventTable::~OTEventTable()
{
}


QString OTEventTable::countString()
{
    QString s="SELECT COUNT(*) FROM ttd_eventtypes";
    return s;
}

QString OTEventTable::selectRowString()
{

    QString s="SELECT kindId,"+OTUtils::lang+" FROM ttd_eventtypes ORDER BY "+ OTUtils::lang;
    return s;
}

void OTEventTable::setHeaders()
{
    QStringList horzHeaders;
    horzHeaders << tr("Event type" ) << tr( "Delete" );
    m_Bg->setHorizontalHeaderLabels( horzHeaders );


}

QString OTEventTable::deleteSentence( int row )
{
    QString s=m_InitialContent[row][0];
    s="DELETE FROM ttd_eventtypes WHERE kindId="+s;
    qWarning() << "delete sentence "+s;
    return s;
}

QString OTEventTable::updateSentence( int row )
{
    QString s;
    QString cd;
    cd+m_Bg->item( row, 0 )->text();
    OTUtils::cleanString( cd );
    s==m_InitialContent[row][0];
    s=" WHERE kindId="+s;
    s=" SET "+OTUtils::lang+" ='"+cd+"' "+s;
    s="UPDATE ttd_eventtypes "+s;
    return s;
}


QString OTEventTable::insertSentence( int row )
{
    QString s, id ;
    QSqlQuery q;
    QString cd;
    cd=m_Bg->item( row, 0 )->text();
    OTUtils::cleanString( cd );
    s="SELECT (MAX(kindId)+1) FROM ttd_eventtypes";
    if ( q.exec( s ) ) {
        q.next();
        int newId=q.value( 0 ).toInt();
        //sometimes weird things may appear when id=0 because
        //at the same time this NULL
        if ( newId<=minId() ) {
            newId=minId()+1;
        }
        id.setNum(newId );
        s="INSERT INTO ttd_eventtypes (kindId,";
        s+=OTUtils::lang+") ";
        s+="VALUES ("+id+",'"+cd+"')";
        qWarning() << "insert string "+s;
    } else {
        qWarning( "max id query in table row failed" );
    }
    return s;
}

QString OTEventTable::canDeleteSentence( int id )
{
    QString s;
    s.setNum( id );
    s="SELECT eventId FROM ttd_events WHERE event_kind="+s;
    return s;
}

int OTEventTable::minId()
{
      return ( int )kLayering;
}

QString OTEventTable::toolTipStr()
{
    QString s="This event type ";
    return s;
}

QString OTEventTable::emptyFirstCellString()
{
    QString result=tr( "At least one event type is empty." );
    return result;
}



