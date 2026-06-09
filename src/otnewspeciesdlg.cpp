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

#include <QHBoxLayout>
#include <QSpacerItem>
#include <QVBoxLayout>
#include <QSqlRecord>
#include <QSqlField>
#include <QModelIndex>
#include <QString>
#include <QSqlQuery>
#include <QHeaderView>
#include <QVariant>
#include <QApplication>
#include <QString>
#include <QMessageBox>
#include <QChar>
#include "ottableview.h"



#include "otnewspeciesdlg.h"
#include "otutils.h"
#include "oteventtable.h"
#include "otpicturetable.h"
#include "ottreetable.h"
#include "otpottable.h"
#include "otstyletable.h"
OTNewSpeciesDlg::OTNewSpeciesDlg(  QWidget* parent , TEditType type)
    : QDialog( parent )
{
    QString addRowStr;
    int tableWidth=300;
    switch( type ) {
    case kEditSpecies:
        m_View=new OTTableView( 0 );
        addRowStr=tr( "Add species" );
        tableWidth=530;
        break;
    case kEditEvents:
        m_View=new OTEventTable( 0 );
        addRowStr=tr( "Add event type" );
        break;
    case kEditTrees:
        m_View=new OTTreeTable( 0 );
        addRowStr=tr( "add tree type" );
        break;
    case kEditPictures:
        m_View=new OTPictureTable( 0 );
        addRowStr=tr( "Add picture type" );
        break;
    case kEditPotShapes:
        m_View= new OTPotTable( 0 );
        addRowStr=tr( "Add pot shape" );
	qWarning("Add pot shape");
	break;
    case kEditTreeStyles:
        m_View=new OTStyleTable( 0 );
	qWarning("Add style shape");
        addRowStr=tr( "Add style" );
    }

    m_View->init();
    int rowNum=m_View->countTotalResults();
    int tableHeight=rowNum*24+24;
    if ( tableHeight>340 ) {
        tableHeight=340;
    }

    QVBoxLayout* mainLayout =new QVBoxLayout;
    mainLayout->addWidget( m_View );
    m_View->setMinimumSize( QSize( tableWidth,tableHeight ) );
    QHBoxLayout* hLayout= new QHBoxLayout;
    okButton= new QPushButton( tr( "Accept" ) );
    hLayout->addWidget( okButton );
    cancelButton= new  QPushButton( tr( "Cancel" ) );
    hLayout->addWidget( cancelButton );
    QSpacerItem* item = new QSpacerItem( 40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);
    hLayout->addItem( item );
    addButton= new QPushButton(addRowStr );
    hLayout->addWidget( addButton );
    mainLayout->addLayout( hLayout );
    setMinimumWidth( 500 );
    setLayout( mainLayout );

    connect( cancelButton, SIGNAL( clicked() ), this, SLOT( reject() ) );
    connect( okButton, SIGNAL( clicked() ), this, SLOT( accept() ) );
    connect( addButton, SIGNAL( clicked() ), this, SLOT( addSpeciesSlot() ) );


}

OTNewSpeciesDlg::~OTNewSpeciesDlg()
{

}

void OTNewSpeciesDlg::accept()
{
    if ( m_View->commitChanges() ){
        QDialog::accept();
    }
}

void OTNewSpeciesDlg::addSpeciesSlot()
{
    m_View->addRow();

}
