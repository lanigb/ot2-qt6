/***************************************************************************
 *   Copyright (C) 2006 by A.Bertrand                                      *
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
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QListWidget>
#include <QPushButton>
#include <QRadioButton>
#include <QVariant>
#include <QSize>
#include <QPixmap>

#include "otchoosedefaultpic.h"
#include "otpixlabelnodistort.h"
#include "otutils.h"

OTChooseDefaultPic::OTChooseDefaultPic(int treeId, QWidget* parent):QDialog( parent )
{
    m_RefPic=0;
    QHBoxLayout* mainLayout= new QHBoxLayout;
    setLayout( mainLayout );
    QVBoxLayout* leftLayout =new QVBoxLayout;
    mainLayout->addLayout( leftLayout );
    QRadioButton* but1 =new QRadioButton( tr( "Always use the last picture" ),this );
    leftLayout->addWidget( but1 );
    m_ListBut = new QRadioButton( tr( "Choose a picture" ), this );
    leftLayout->addWidget( m_ListBut );
    m_ListWidget =new QListWidget( this );
    leftLayout->addWidget( m_ListWidget );
    m_ListWidget->setSelectionMode( QAbstractItemView::SingleSelection );
    m_TreeId=treeId;
    QString s;
    QSqlQuery q;

    s.setNum( treeId );
    s="SELECT refpic FROM `ttd_trees` WHERE treeId='"+s+"'";
    q.exec(s);
    q.next();
    m_RefPic=q.value(0).toInt();
    m_ShowPic=OTUtils::getLastTreePicId(m_TreeId);


    m_PixLabel = new OTPixLabelNoDistort();
    m_PixLabel->setMinimumSize( QSize( 500, 500 ) );
    m_PixLabel->setMaximumSize( QSize( 500, 500 ) );
    mainLayout->addWidget( m_PixLabel );
    QString path;
    // if m_ShowPic >0 it is also m_RefPic
    if (m_RefPic>0) {
        m_ListBut->setChecked(true);
        m_ListWidget->setEnabled( true );
            } else {
        but1->setChecked( true );
        m_ListWidget->setEnabled( false );
    }
    OTUtils::getLastTreePic( m_TreeId, path );
    path=OTUtils::imDir+"/"+path;
    QPixmap pix( path );
    m_PixLabel->setPixmap(pix );

    s.setNum( treeId );
    s="SELECT photoId,file_name FROM `ttd_photos` WHERE kind='1' AND refId='"+s+"'";
    q.exec(s);
    int index =0;

    while (q.next()) {
        picData data;
        data.picId=q.value( 0 ).toInt();
        data.fileName=q.value( 1 ).toString();
        QListWidgetItem* item=new QListWidgetItem( data.fileName, m_ListWidget );
        item->setData( Qt::UserRole, QVariant( index ) );
        if ( data.picId==m_RefPic ) {
            item->setSelected( true );
            m_ListWidget->setCurrentItem(item);
        }
        data.item=item;
        m_PicList.append( data );
        index++;
    }
    if ( m_RefPic==0 ) {
        m_ListWidget->setCurrentRow( 0 );
    }

    QHBoxLayout* botLayout= new QHBoxLayout;
    leftLayout->addLayout( botLayout );
    QPushButton* cancel= new QPushButton( tr( "Cancel" ));
    botLayout->addWidget( cancel );
    QPushButton* ok= new QPushButton( tr( "Ok" ));
    botLayout->addWidget( ok );




    connect( m_ListBut, SIGNAL( clicked() ),
             this, SLOT( radioButtonSlot() ) );
    connect( but1, SIGNAL( clicked() ),
             this, SLOT( radioButtonSlot() ) );
    connect( m_ListWidget, SIGNAL(currentRowChanged ( int ) ),
             this, SLOT( listWidgetSlot( int ) ) );
    connect( cancel, SIGNAL( clicked() ),
             this, SLOT( reject() ) );
    connect( ok, SIGNAL( clicked() ),
             this, SLOT( accept() ) );

}


OTChooseDefaultPic::~OTChooseDefaultPic()
{
}

void OTChooseDefaultPic::radioButtonSlot()
{
    if ( m_ListBut->isChecked() ) {
        m_ListWidget->setEnabled(true) ;
        if ( m_ListWidget->currentRow()!=-1 ) {
            listWidgetSlot(m_ListWidget->currentRow());
        }
    }else {
        m_ListWidget->setEnabled( false );
        m_RefPic=0;
        QString path="";
        QString s;
        QSqlQuery q;
        s.setNum( m_TreeId );
        s="SELECT photoId,file_name FROM ttd_photos WHERE kind='1'and refId='"+s;
        s=s+"' ORDER BY date DESC LIMIT 0,1";
        if ( q.exec( s ) && q.next() ) {
            m_ShowPic=q.value( 0 ).toInt();
            path=q.value( 1 ).toString();
        }

        path=OTUtils::imDir+"/"+path;
        QPixmap pix( path );
        m_PixLabel->setPixmap(pix );
    }
}

int OTChooseDefaultPic::execAndProceed()
{
    int result=exec();
    if ( result == QDialog::Accepted ) {
        QString s;
        QSqlQuery q;
        s.setNum( m_TreeId );
        if ( m_ListBut->isChecked() ) {
            // int count=m_ListWidget->currentRow();
//             QString msg;
//             msg.setNum( count );
//             qWarning() << "current index : "+msg;
            m_RefPic=m_PicList[m_ListWidget->currentRow() ].picId;
            qWarning( "ref pic defined" );
        } else {
            m_RefPic=0;
            qWarning( "no ref pic" );
        }
    }
    return result;
}

void OTChooseDefaultPic::listWidgetSlot(int row)
{
    picData data=m_PicList[row];
    m_ShowPic=m_RefPic=data.picId;
    QString path=OTUtils::imDir+"/"+data.fileName;
    QPixmap pix( path );
    m_PixLabel->setPixmap(pix );
}


