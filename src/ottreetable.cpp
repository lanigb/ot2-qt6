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

#include "ottreetable.h"
#include "otmainwindow.h"
#include "otutils.h"

OTTreeTable::OTTreeTable(QWidget* parent): OTAbstractTableView(2, parent)
{
}


OTTreeTable::~OTTreeTable()
{
}


QString OTTreeTable::countString()
{
    QString s="SELECT COUNT(*) FROM ttd_treetypes";
    return s;
}


QString OTTreeTable::selectRowString()
{
    QString s="SELECT treeTypeId,"+OTUtils::lang+" FROM ttd_treetypes ORDER BY "+ OTUtils::lang;
    return s;
}

void OTTreeTable::setHeaders()
{
    QStringList horzHeaders;
    horzHeaders << tr("Tree type" ) << tr( "Delete" );
    m_Bg->setHorizontalHeaderLabels( horzHeaders );
}

QString OTTreeTable::deleteSentence( int row )
{
    QString s;
    s=m_InitialContent[row][0] ;
    s="DELETE FROM ttd_treetypes WHERE treeTypeId="+s;
    qWarning() << "delete sentence "+s;
    return s;
}

QString OTTreeTable::updateSentence( int row )
{
    QString s;
    QString cd;
    cd=m_Bg->item( row, 0 )->text();
    OTUtils::cleanString( cd );
     s=m_InitialContent[row][0] ;
    s=" WHERE treeTypeId="+s;
    s=" SET "+OTUtils::lang+" ='"+cd+"' "+s;
    s="UPDATE ttd_treetypes "+s;
    return s;
}

QString OTTreeTable::insertSentence( int row )
{
    QString s, id ;
    QSqlQuery q;
    QString cd;
    cd=m_Bg->item( row, 0 )->text();
    OTUtils::cleanString( cd );
    s="SELECT (MAX(treeTypeId)+1) FROM ttd_treetypes";
    if ( q.exec( s ) ) {
        q.next();
        int newId=q.value( 0 ).toInt();
        //sometimes weird things may appear when id=0 because
        //at the same time this NULL
        if ( newId<=minId() ) {
            newId=minId()+1;
        }
        id.setNum(newId );
        s="INSERT INTO ttd_treetypes (treeTypeId,";
        s+=OTUtils::lang+") ";
        s+="VALUES ("+id+",'"+cd+"')";
        qWarning() << "insert string "+s;
    } else {
        qWarning( "max id query in table row failed" );
    }
    return s;
}

QString OTTreeTable::canDeleteSentence( int id )
{
    QString s;
    s.setNum( id );
    s="SELECT treeId FROM ttd_trees WHERE status="+s;
    return s;
}

QString OTTreeTable::toolTipStr()
{
     return  tr( "This tree type" );
}

QString OTTreeTable::emptyFirstCellString()
{
    return tr( "At least one tree type is empty." );
}

int OTTreeTable::minId()
{
     return 6; //id=5 :kusamono
}

void OTTreeTable::updateGUI()
{
    OTUtils::getMainWindow()->updateTreeTypes();
}
