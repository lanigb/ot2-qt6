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
#include <QVariant>
#include <QScrollBar>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QSizePolicy>
#include <QMessageBox>

#include "otabstracttableview.h"
#include "otutils.h"


OTAbstractTableView::OTAbstractTableView(int fieldNum, QWidget* parent )
    :QFrame( parent )
{
    m_FieldNum=fieldNum;
}



OTAbstractTableView::~OTAbstractTableView()
{
}

void OTAbstractTableView::init()
{
    setupUi();
    setHeaders();
    fillContent();
    m_Bg->resizeColumnsToContents () ;
    connect( m_Bg, SIGNAL( cellChanged(int, int) ), this, SLOT( dispatchEventSlot( int,int ) ) );
}


QString OTAbstractTableView::countString()
{
    return QString( "not defined yet" );
}

int OTAbstractTableView::countTotalResults()
{
    QString s;
    QSqlQuery q;
    int result=0;
    //QVBoxLayout* l= new QVBoxLayout( m_Bg );
    s=countString();
    qWarning() << s;
    if ( q.exec( s ) ) {
        q.next();
        result=q.value( 0 ).toInt();
    }
   return result;
}

void OTAbstractTableView::setupUi()
{
    m_OldRowNum=countTotalResults();
    setFrameShape( QFrame::Box);
    setLineWidth( 2 );
    m_NewRowNum=0;
    m_Bg =new QTableWidget;
    m_Bg->setColumnCount( m_FieldNum );
    m_Bg->setRowCount(m_OldRowNum);
    m_Bg->setSortingEnabled ( false );
    QSizePolicy p( QSizePolicy::Expanding, QSizePolicy::Preferred );
    m_Bg->setSizePolicy( p );
    QString msg;
    QHBoxLayout* l= new QHBoxLayout;
    QStringList lst;
    m_Bg->verticalHeader()->hide();
    l->addWidget( m_Bg );
    setLayout( l );
    m_Bg->resizeColumnsToContents();
    if ( m_FieldNum <3 ) {
        //ugly workaround for two column tables
        m_Bg->horizontalHeader()->setStretchLastSection( true );
    }

}

QString OTAbstractTableView::selectRowString()
{
     return QString( "not defined yet" );
}

void OTAbstractTableView::addRow()
{
    m_Bg->insertRow( m_OldRowNum+m_NewRowNum  );
    for ( int i=0;i<m_FieldNum-1;i++ ) {
        QTableWidgetItem* newItem=new QTableWidgetItem;
        m_Bg->setItem(  m_OldRowNum+m_NewRowNum , i , newItem);
    }

    m_Bg->scrollToBottom ();
    m_NewRowNum++;
   //  OTAbstractTableRow* row =newRow( m_TotalResults+m_NewRowNum, 0);
//     m_NewRowNum++;
//     row->init();
//     m_RowList.append( row );
}

bool OTAbstractTableView::commitChanges()
{
    if (! noEmptyFirstCell() ) {
        QString msg=emptyFirstCellString();
        msg+="\n";
        msg+=tr( "Please correct this problem." );
        ( void )QMessageBox::critical( this,  tr( "Can't validate" ), msg,
                             QMessageBox::Ok);
        return false;
    }


    prepareCommit();
    for ( int i=0;i<m_OldRowNum; i++ ) {
        QString s;
        s.setNum( m_OldRowNum );
        qWarning() << "old row num "+s;
        updateOldRow(i);
    }
    for ( int i=m_OldRowNum; i<m_OldRowNum+m_NewRowNum;i++ ) {
        insertNewRow( i );
    }

    qWarning( "end commit" );
    updateGUI();
    return true;
}

bool OTAbstractTableView::noEmptyFirstCell()
{
    bool result =true;
    for ( int i=0; i<m_OldRowNum+m_NewRowNum;i++ ) {
        result=result&&( !m_Bg->item( i, 0 )->text().isEmpty() );
     }
    return result;
}

void OTAbstractTableView::setHeaders()
{
    qWarning( " not yet" );
}

void OTAbstractTableView::fillContent()
{
    int num=0;
    int id;
    QString msg;
    QString s,  del;
    QSqlQuery q, q1;
    QTableWidgetItem* newItem;
    s=selectRowString();
    if ( q.exec( s ) ) {
        while ( q.next() ) {
            QStringList row;
            //species id
            row.append( q.value( 0 ).toString() );
            //id of the row
            id= q.value( 0 ).toInt();
            for ( int col=1;col<m_FieldNum;col++ ) {
                newItem= new QTableWidgetItem( q.value( col ).toString() );
                m_Bg->setItem( num, col-1, newItem );
                row.append( q.value( col ).toString() );
            }
            m_InitialContent.append( row );
            newItem= new QTableWidgetItem;
            m_Bg->setItem( num, m_FieldNum-1, newItem );
            del=canDeleteSentence( row[0].toInt() );
            if ( q1.exec( del ) ) {
                if ( q1.next() ) {
                    //has values : can't delete
                    //box->setEnabled( false );
                    QString tip=toolTipStr()+tr( " is in use." )+
                                "\n"+tr( "It can't be deleted." );
                    newItem->setToolTip(tip );

                }else {
                    if( id>minId() ) {
                        newItem->setCheckState(Qt::Unchecked  );
                        newItem->setTextAlignment( Qt::AlignHCenter );
                        newItem->setFlags(  Qt::ItemIsUserCheckable | Qt::ItemIsEnabled );
                    } else {
                        QString tip=toolTipStr()+
                                    tr(" is used internally by the program." );
                        tip += "\n"+tr( "It can't be deleted." );
                        newItem->setToolTip(tip );
                    }
                }
            } else {
                qWarning( "can delete query failed" );
            }

        num++;
        }
    }
}

void OTAbstractTableView::dispatchEventSlot( int row,  int col)
{
    qWarning( "not yet" );
}


void OTAbstractTableView::updateOldRow(int row)
{
  QString s="";
  QSqlQuery q;
  QTableWidgetItem* testItem;
  QString msg;
  msg.setNum( row );
  qWarning() << "row index "+msg;
  if (  m_Bg->item( row, m_FieldNum-1)->checkState()==Qt::Checked) {
    s=deleteSentence( row );
    qWarning() << "delete me" +deleteSentence( row );
  } else {
    qWarning( "here i come" );
    //check whether there are any change
    bool changed=false;
    for ( int i=1;i<m_FieldNum;i++ ) {
      msg.setNum( i );
      qWarning() << "cell num "+msg;
      changed=( m_Bg->item( row, i-1 )->text()!=m_InitialContent[row][i] )||changed;
      qWarning() << "initial "+m_InitialContent[row][i];
      qWarning() << "new "+ m_Bg->item( row, i-1 )->text();

    }
    if ( changed ) {
      qWarning( "changed" );
      s=updateSentence( row );
    }
  }
  if ( !s.isEmpty() ) {
    qWarning( "must update or delete" );
    if ( q.exec( s ) ) {
      OTUtils::setLastCommit();
    } else {
      qWarning( "update or delete old row failed" );
    }
  } else {
    qWarning( "nothing to do" );
  }

}

QString OTAbstractTableView::deleteSentence( int row )
{
    qWarning( "not yet" );
    return "";
}

QString OTAbstractTableView::updateSentence( int row )
{
    qWarning( "not yet" );
    return "";
}

QString OTAbstractTableView::canDeleteSentence( int id )
{
    qWarning( "not yet" );
    return "";
}

QString OTAbstractTableView::toolTipStr()
{
    qWarning( "not yet" );
    return "";
}

int OTAbstractTableView::minId()
{
    return 1;
}

void OTAbstractTableView::insertNewRow( int row )
{
    QSqlQuery q;
    QString s=insertSentence( row );
    if ( !q.exec( s ) ){
             qWarning( "new row insert failed" );
    } else {
      OTUtils::setLastCommit();
    }
}

void OTAbstractTableView::prepareCommit()
{

}

QString OTAbstractTableView::insertSentence(int )
{
    qWarning( "not yet" );
    return "";
}

QString OTAbstractTableView::emptyFirstCellString()
{
    qWarning( "not yet" );
    return "";
}

void OTAbstractTableView::updateGUI()
{
    //do nothing
}
