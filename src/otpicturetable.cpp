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

#include "otpicturetable.h"
#include "otmainwindow.h"
#include "otutils.h"

OTPictureTable::OTPictureTable(QWidget* parent): OTAbstractTableView(2, parent)
{
}


OTPictureTable::~OTPictureTable()
{
}


QString OTPictureTable::countString()
{
    QString s="SELECT COUNT(*) FROM ttd_phototypes";
    return s;
}

QString OTPictureTable::selectRowString()
{
    QString s="SELECT typeId,"+OTUtils::lang+" FROM ttd_phototypes ORDER BY "+OTUtils::lang;
    return s;
}

void OTPictureTable::setHeaders()
{
    QStringList horzHeaders;
    horzHeaders << tr("Photo type" ) << tr( "Delete" );
    m_Bg->setHorizontalHeaderLabels( horzHeaders );
}

QString OTPictureTable::deleteSentence( int row )
{
    QString s;
    s=m_InitialContent[row][0];
    s="DELETE FROM ttd_phototypes WHERE typeId="+s;
    qWarning() << "delete sentence "+s;
    return s;
}

QString OTPictureTable::updateSentence( int row )
{

    QString s;
    s=m_InitialContent[row][0];
    s=" WHERE typeId="+s;
    s=" SET "+OTUtils::lang+" ='"+m_Bg->item( row, 0 )->text()+"' "+s;
    s="UPDATE ttd_phototypes "+s;
    return s;
}

QString OTPictureTable::insertSentence( int row )
{
    QString s, id ;
    QSqlQuery q;
    s="SELECT (MAX(typeId)+1) FROM ttd_phototypes";
    if ( q.exec( s ) ) {
        q.next();
        int newId=q.value( 0 ).toInt();
        //sometimes weird things may appear when id=0 because
        //at the same time this NULL
        if ( newId<=minId() ) {
            newId=minId()+1;
        }
        id.setNum(newId );
        s="INSERT INTO ttd_phototypes (typeId,";
        s+=OTUtils::lang+") ";
        s+="VALUES ("+id+",'"+m_Bg->item( row, 0 )->text()+"')";
        qWarning() << "insert string "+s;
    } else {
        qWarning( "max id query in table row failed" );
    }
    return s;
}

QString OTPictureTable::canDeleteSentence( int id )
{
    QString s;
    s.setNum( id );
    s="SELECT photoId FROM ttd_photos WHERE kind="+s;
    return s;
}

QString OTPictureTable::toolTipStr()
{
    return  tr( "This picture type" );
}

QString OTPictureTable::emptyFirstCellString()
{
    return tr( "At least one picture type is empty" );
}

int OTPictureTable::minId()
{
    return ( int )kUserPicType;
}

void OTPictureTable::updateGUI()
{
      OTUtils::getMainWindow()->updatePictureTypes();
}


