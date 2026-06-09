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
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QVariant>
#include <QLabel>
#include <QMap>
#include <QMessageBox>
#include <QSettings>
#include "otmiscprefpane.h"
#include "otutils.h"

OTMiscPrefPane::OTMiscPrefPane(QWidget* parent):QWidget( parent )
{
  QVBoxLayout* mainL= new QVBoxLayout;
  QHBoxLayout* hL=new QHBoxLayout;
  QLabel* lab=new QLabel( tr( "Choose a language : " ) );
  hL->addWidget( lab );
  m_LangBox=new QComboBox;
  hL->addWidget( m_LangBox );
  //create combobox item
  m_LangBox->addItem( tr( "Use computer default" ), QVariant( -1 ) );
  QString s="SELECT * FROM ttd_languages";
  QSqlQuery q;
  QMap<QString,int> map;
  if ( q.exec( s ) ){
    while (q.next()) {
      m_LangBox->addItem( q.value( 2 ).toString(), QVariant( q.value( 0 ).toInt() ) );
      map[q.value(1).toString()]=q.value(0).toInt();
    }
  }
    
  if ( OTUtils::choosenLang.isEmpty() ) {
    m_LangBox->setCurrentIndex( 0 );
    m_OrigLang=-1;
  }else {
    int local =map[OTUtils::choosenLang];
    m_OrigLang=local;
    //qWarning() << "local = "+local;
    int index=m_LangBox->findData( QVariant(local ) );
    //local.setNum(index);
    //qWarning() << "index  = "+local;
    m_LangBox->setCurrentIndex( index );
  }
  hL->addSpacing( 300 );
  mainL->addLayout( hL );
  mainL->addSpacing( 300 );
  setLayout( mainL );

}


OTMiscPrefPane::~OTMiscPrefPane()
{
}

void OTMiscPrefPane::writePrefs()
{
  QString s;
  QSqlQuery q;
  int langId=m_LangBox->itemData(  m_LangBox->currentIndex() ).toInt();
  if ( langId==-1 ) {
    OTUtils::choosenLang="";
  }else {
    s.setNum( langId );
    s="SELECT intValue from ttd_languages WHERE langId="+s;
    if ( q.exec( s ) ) {
      q.next();
      OTUtils::choosenLang=q.value( 0 ).toString();
    }else {
      qWarning( "problem writing Lang" );
    }
  }
    
  if ( langId != m_OrigLang ) {
    QString msg;
    msg=tr( "The changes will take effect after the next reboot." );
    QMessageBox::information (0,OTMiscPrefPane::tr("Language change" ),
			      msg, QMessageBox::Ok );
  }
  
}


