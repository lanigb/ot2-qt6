/***************************************************************************
 *   Copyright (C) 2007 by A.Bertrand                                      *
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
#include <QString>
#include <QListWidgetItem>

#include "otsheetlist.h"
#include "otapplication.h"
#include "otindexedlistitem.h"
#include "otmainwindow.h"

OTSheetList::OTSheetList(QWidget * par):QWidget( par )
{
    m_NewButton =new QPushButton( tr( "Add a sheet" ) );
    m_NewButton->setMaximumHeight( 35 );
    m_ListBox= new QListWidget;
    QVBoxLayout* l= new QVBoxLayout;
    l->addWidget( m_NewButton );
    l->addWidget( m_ListBox );
    setLayout( l );
     OTApplication* otApp= dynamic_cast<OTApplication*>( QApplication::instance() );
    connect( otApp,  SIGNAL(connectionChanged( bool ) ), this, SLOT( dbChangedSlot( bool ) ) );

}


OTSheetList::~OTSheetList()
{
}


void OTSheetList::openSheet( QList<int> idList )
{
    qWarning( "nothing done in open sheet" );
}

void OTSheetList::load()
{
    QString s;
    QSqlQuery q;
    m_ListBox->clear();
    qWarning( "sheet load" );
    s="SELECT ttd_species.genus, ttd_species.species,";
    s+="ttd_species.variety,ttd_bdata.sheetId";
    s+=" FROM ttd_bdata,ttd_species WHERE ";
    s+="ttd_species.speciesId=ttd_bdata.speciesId";
    s+= " ORDER BY ttd_species.genus, ttd_species.species, ttd_species.variety";
    qWarning() << s;
    if ( q.exec( s ) ) {
        OTIndexedListItem* item;
        while ( q.next() ) {
            item = new OTIndexedListItem ( q.value( 3 ).toInt(), m_ListBox,
                                            q.value( 0 ).toString() + " "+
                                            q.value( 1 ).toString() + " "+
                                           q.value( 2 ).toString() );
        }

    }
    QString msg;
    msg.setNum(  m_ListBox->count() );
    qWarning() << " box item num "+msg;
    if ( m_ListBox->count()==0 ) {
        QListWidgetItem* item= new QListWidgetItem( tr( "Nothing found" ) , m_ListBox);
        //item->setFlags( !Qt::ItemIsSelectable &&! Qt::ItemIsEditable );
        item->setFlags(Qt::NoItemFlags);
    }
}

void OTSheetList::makeConnections(OTMainWindow* w )
{
     connect(m_NewButton, SIGNAL( clicked() ),w,  SLOT( newSheetSlot() ) );
     connect( m_ListBox, SIGNAL(  itemDoubleClicked ( QListWidgetItem* ) ),
              this,SLOT(  itemDoubleClicked() ) );
     qWarning( "sheet list connected" );
}

void OTSheetList::dbChangedSlot( bool status )
{

    //qWarning( "slot Db changed" );
    if ( status ) {
        load();
    }
}


void OTSheetList::itemDoubleClicked()
{
     qWarning( "sheet list double click" );
    for (int i = 0; i < m_ListBox->selectedItems().size(); i++) {

        OTIndexedListItem* item=dynamic_cast<OTIndexedListItem*>
                                (m_ListBox->selectedItems()[i]);
        int sheetId=item->getIndex();
        OTUtils::getMainWindow()->openSheetSlot(sheetId );
    }
}


