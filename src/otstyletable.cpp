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

#include "otutils.h"
#include "otstyletable.h"

OTStyleTable::OTStyleTable(QWidget* parent)
 : OTAbstractTableView(3, parent)
{
}


OTStyleTable::~OTStyleTable()
{
}

QString OTStyleTable::countString()
{
     QString s="SELECT COUNT(*) FROM ttd_styles";
    return s;
}

QString OTStyleTable::selectRowString()
{
    QString s="SELECT styleId,"+OTUtils::lang+", japanese FROM ttd_styles ORDER BY "+OTUtils::lang;
    return s;
}

void OTStyleTable::setHeaders()
{
    QStringList horzHeaders;
    horzHeaders << tr("Style" )
                << tr( "Japanese" )
                << tr( "Delete" );
    m_Bg->setHorizontalHeaderLabels( horzHeaders );
}

QString OTStyleTable::deleteSentence( int row )
{
   QString s=m_InitialContent[row][0];
    s="DELETE FROM ttd_styles WHERE styleId="+s;
    qWarning() << "delete sentence "+s;
    return s;
}

QString OTStyleTable::updateSentence( int row )
{
    QString s;
    QString cd0, cd1;
    cd0=m_Bg->item( row, 0 )->text();
    OTUtils::cleanString( cd0 );
    cd1= m_Bg->item( row, 1 )->text();
    OTUtils::cleanString( cd1 );
    s==m_InitialContent[row][0];
    s=" WHERE styleId="+s;
    s=" SET "+OTUtils::lang+" ='"+cd0+"', japanese ='"+cd1+"'" +s;
    s="UPDATE ttd_styles "+s;
    qWarning() << s;
    return s;
}

QString OTStyleTable::insertSentence( int row )
{
    QString s, id ;
    QSqlQuery q;
    QString cd0, cd1;
    cd0=m_Bg->item( row, 0 )->text();
    OTUtils::cleanString( cd0 );
    cd1= m_Bg->item( row, 1 )->text();
    OTUtils::cleanString( cd1 );
    s="SELECT (MAX(styleId)+1) FROM ttd_styles";
    if ( q.exec( s ) ) {
        q.next();
        int newId=q.value( 0 ).toInt();
        //sometimes weird things may appear when id=0 because
        //at the same time this NULL
        if ( newId<=minId() ) {
            newId=minId()+1;
        }
        id.setNum(newId );
        s="INSERT INTO ttd_styles (styleId,";
        s+=OTUtils::lang+",japanese) ";

        s+="VALUES ("+id+",'"+cd0+"','"+cd1+"')";
        qWarning() << "insert string "+s;
    } else {
        qWarning( "max id query in table row failed" );
    }
    return s;
}

QString OTStyleTable::canDeleteSentence( int id )
{
    QString s;
    s.setNum( id );
    s="SELECT treeId FROM ttd_trees WHERE style="+s;
    return s;
}

QString OTStyleTable::toolTipStr()
{
    QString s="This style ";
    return s;
}

QString OTStyleTable::emptyFirstCellString()
{
    return tr( "At least one style is not correctly defined in your language." );
}


