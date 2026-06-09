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
#include "otutils.h"
#include "otpottable.h"

OTPotTable::OTPotTable(QWidget* parent): OTAbstractTableView(2, parent)
{
}


OTPotTable::~OTPotTable()
{
}



QString OTPotTable::countString()
{
    QString s="SELECT COUNT(*) FROM ttd_potshapes";
    return s;
}


QString OTPotTable::selectRowString()
{
    QString s="SELECT shapeId,"+OTUtils::lang+" FROM ttd_potshapes ORDER BY "+OTUtils::lang;
    return s;
}

QString OTPotTable::deleteSentence( int row )
{
     QString s;
    s="DELETE FROM ttd_potshapes WHERE shapeId="+m_InitialContent[row][0];
    qWarning() << "delete sentence "+s;
    return s;
}

QString OTPotTable::updateSentence( int row )
{
    QString s;
    QString cd;
    cd=m_Bg->item( row, 0 )->text();
    OTUtils::cleanString( cd );
    s=m_InitialContent[row][0];
    s=" WHERE shapeId="+s;
    s=" SET "+OTUtils::lang+" ='"+cd+"' "+s;
    s="UPDATE ttd_potshapes "+s;
    return s;
}

QString OTPotTable::canDeleteSentence( int id )
{
     QString s;
    s.setNum( id );
    s="SELECT potId FROM ttd_pots WHERE shapeId="+s;
    return s;
}

QString OTPotTable::toolTipStr()
{
      return  tr( "This pot shape" );
}

void OTPotTable::setHeaders()
{
    QStringList  horzHeaders;
    horzHeaders << tr( "Pot shape" ) << tr( "Delete" );
    m_Bg->setHorizontalHeaderLabels( horzHeaders );
}

QString OTPotTable::insertSentence(int row)
{
     QString s, id ;
    QSqlQuery q;
    QString cd;
    cd=m_Bg->item( row, 0 )->text();
    OTUtils::cleanString( cd );
    s="SELECT (MAX(shapeId)+1) FROM ttd_potshapes";
    if ( q.exec( s ) ) {
        q.next();
        int newId=q.value( 0 ).toInt();
        //sometimes weird things may appear when id=0 because
        //at the same time this NULL
        if ( newId<=minId() ) {
            newId=minId()+1;
        }
        id.setNum(newId );
        s="INSERT INTO ttd_potshapes (shapeId,";
        s+=OTUtils::lang+") ";
        s+="VALUES ("+id+",'"+cd+"')";
        qWarning() << "insert string "+s;
    } else {
        qWarning( "max id query in table row failed" );
    }
    return s;
}

QString OTPotTable::emptyFirstCellString()
{
    QString result=tr( "At least one shape is empty." );
    return result;
}
