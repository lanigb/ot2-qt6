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

#include "ottreehistorybotttomwidget.h"
#include "oteventdisplay.h"



OTTreeHistoryBotttomWidget::OTTreeHistoryBotttomWidget(QWidget* parent, int recordId): OTListViewItem(parent, recordId)
{
    QString s;
    qWarning( "called" );
    QVBoxLayout* l =new QVBoxLayout;
    QSqlQuery q;
    s.setNum( recordId );
    s="SELECT * FROM ttd_events WHERE ttd_events.treeId="+s+" AND ttd_events.done_date==\"0000-00-00\" ORDER BY ttd_events.planned_date";
    qWarning() << s;
    if ( q.exec(s) ) {
        OTListViewItem* item;
        qWarning( "mon truc1 " );
        while ( q.next() ) {
            item= new OTEventDisplay( 0, q.value( 0 ).toInt() );
            if ( item ) {
                m_ItemList.append( item );
                l->addWidget( item );
                qWarning( "mon truc" );
            }
        }
    }
    setLayout( l );
}


OTTreeHistoryBotttomWidget::~OTTreeHistoryBotttomWidget()
{
}

QString OTTreeHistoryBotttomWidget::exportToHtml(QString imDir,QPrinter* )
{
    QString result;
    for ( int i=0; i<m_ItemList.size();i++ ) {
        result+=m_ItemList[i]->exportToHtml( imDir );
    }
    return result;
}


