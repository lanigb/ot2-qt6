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
#include <QScrollArea>
#include <QVBoxLayout>
#include <QVariant>
#include <QLabel>
#include <QScrollBar>
#include <QHeaderView>
#include <QStringList>
#include <QMessageBox>

#include <otutils.h>
#include "ottableview.h"


OTTableView::OTTableView(QWidget* parent)
  :OTAbstractTableView( 5, parent )
{
  m_Initialized=false;
}
OTTableView::~OTTableView()
{

}
QString OTTableView::countString()
{
  QString s="SELECT COUNT(*) FROM ttd_species";
  return s;
}
QString OTTableView::selectRowString()
{
  QString s="SELECT speciesId,genus,species,variety,  "+OTUtils::lang+"  FROM ttd_species ORDER BY genus,species,variety";
  qWarning() << s;
  return s;
}


void  OTTableView::setHeaders() {
  QStringList horzHeaders;
  horzHeaders << tr("Genus" ) <<tr( "Species" )
	      << tr( "Variety" ) << tr( "Common name" )
	      << tr( "Delete" );
  m_Bg->setHorizontalHeaderLabels( horzHeaders );


}


QString OTTableView::deleteSentence( int row )
{
  QString s;
  s="DELETE FROM ttd_species WHERE speciesId="+m_InitialContent[row][0];
  return s;
}

QString OTTableView::updateSentence( int row )
{
  QString s;
  QString cd0, cd1, cd2, cd3;
  cd0=m_Bg->item( row, 0 )->text();
  cd1=m_Bg->item( row, 1 )->text();
  cd2=m_Bg->item( row, 2 )->text();
  cd3=m_Bg->item( row, 3 )->text();
  OTUtils::cleanString( cd0 );
  OTUtils::cleanString( cd1 );
  OTUtils::cleanString( cd2 );
  OTUtils::cleanString( cd3 );
  s="UPDATE ttd_species SET genus='"+cd0;
  s+="',species='"+cd1;
  s+="',variety='"+cd2;
  s+="',"+OTUtils::lang+"='"+cd3+"'";
  s+=" WHERE speciesId="+m_InitialContent[row][0];
  qWarning() << "update sentence "+s;
  return s;

}

QString OTTableView::insertSentence( int row )
{
  QString s, id ;
  QSqlQuery q;
  QString cd0, cd1, cd2, cd3;
  cd0=m_Bg->item( row, 0 )->text();
  cd1=m_Bg->item( row, 1 )->text();
  cd2=m_Bg->item( row, 2 )->text();
  cd3=m_Bg->item( row, 3 )->text();
  OTUtils::cleanString( cd0 );
  OTUtils::cleanString( cd1 );
  OTUtils::cleanString( cd2 );
  OTUtils::cleanString( cd3 );
  s="SELECT (MAX(speciesId)+1) FROM ttd_species";
  if ( q.exec( s ) ) {
    q.next();
    int newId=q.value( 0 ).toInt();
    //sometimes weird things may appear when id=0 because
    //at the same time this NULL
    if ( newId<=minId() ) {
      newId=minId()+1;
    }
    id.setNum(newId );
    s="INSERT INTO ttd_species (speciesId, genus,species,variety,";
    s+=OTUtils::lang+") ";
    s+="VALUES ("+id+",'"+cd0+"','"+cd1+"','"+cd2+"','"+cd3+"')";
  } else {
    qWarning( "max id query in table row failed" );
  }
  return s;
}


QString OTTableView::canDeleteSentence( int id )
{
  QString s;
  s.setNum( id );
  s="SELECT treeId FROM ttd_trees WHERE species="+s+" UNION SELECT speciesId FROM ttd_bdata WHERE speciesId="+s ;
  //qWarning() << s;
  return s;
}

QString OTTableView::toolTipStr()
{
  return tr( "This species" );
}

void OTTableView::prepareCommit()
{
  for ( int i=0;i<m_OldRowNum+m_NewRowNum;i++ ) {
    qWarning( "prepare commit" );
    genusChanged( i );
    speciesChanged( i );
  }
}

void OTTableView::genusChanged(int row)
{
  QString orig, nStr, msg,inter,  s1,  s2;
  QChar q;
  bool ok, cOk;
  cOk=true;
  ok=true;
  orig=m_Bg->item( row,0 )->text();
  nStr=orig;
  if ( orig.isEmpty() ) {
    msg=tr( "The genus can not be empty." );
    if (m_Initialized){
      (void) QMessageBox::critical(this, tr("Problem with genus"),msg,
				   QMessageBox::Ok);
      nStr=tr("Genus" );
      //m_Genus->setText( nStr );
    } else {
      m_Initialized=true;
    }
    return;
  }
  for ( int i=0; i<orig.length();i++ ) {
    q= orig.at( i );
    ok=ok&&( q.isLetter());
    if ( !ok ) {
      cOk=false;
      s1=orig.mid( 0, i );
      s2=orig.mid( i+1 );
      nStr=s1+s2;
      ok=true;
    }

  }
  if ( !cOk ) {
    msg=tr( "The genus must contain only letters." );
    (void) QMessageBox::critical(this, tr("Problem with genus"),msg,
				 QMessageBox::Ok);

  }
  s1=nStr.mid( 0, 1 );
  s1=s1.toUpper();
  s2=nStr.mid( 1 );
  s2=s2.toLower();
  nStr=s1+s2;
  OTUtils::cleanString( nStr );
  if ( nStr!=orig ) {
    m_Bg->item( row,0 )->setText( nStr );
  }
}

void OTTableView::speciesChanged( int row )
{
  QString orig, nStr, msg,  s1,  s2;
  QChar q;
  bool ok, cOk;
  cOk=true;
  ok=true;
  orig==m_Bg->item( row,1 )->text();
  nStr=orig;
  //species
  for ( int i=0; i<orig.length();i++ ) {
    q= orig.at( i );
    ok=ok&&( q.isLetter());
    if ( !ok ) {
      cOk=false;
      s1=orig.mid( 0, i );
      s2=orig.mid( i+1 );
      nStr=s1+s2;
      ok=true;
    }
  }
  if ( !cOk ) {
    msg=tr( "The species must contain only letters." );
    (void) QMessageBox::critical(this, tr("Problem with species"),msg,
				 QMessageBox::Ok);
  }
  nStr=nStr.toLower();
  OTUtils::cleanString(nStr );
  if ( nStr!=orig ) {
    m_Bg->item( row,1 )->setText( nStr );
  }
}

void OTTableView::dispatchEventSlot(int row, int col)
{
  if ( col==0 ) {
    genusChanged( row );
  }
  if ( col==1 ) {
    speciesChanged( row );
  }
}

QString OTTableView::emptyFirstCellString()
{
  QString result=tr( "At least one species has an empty genus." );
  return result;
}
