/***************************************************************************
 *   Copyright (C) 2005,2006,2007, 2008 by A.Bertrand                      *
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
#include <QGridLayout>
#include <QLabel>
#include <QSqlQuery>
#include <QString>
#include <QPixmap>
#include <QVariant>
#include <QDate>
#include <QSqlError>
#include <QMenu>
#include <QContextMenuEvent>

#include "ottreesummary.h"
#include "otnewpicdlg.h"
#include "otnewtreedlg.h"
#include "otneweventdlg.h"
#include "otnewtreedlg.h"


OTTreeSummary::OTTreeSummary(QWidget *parent,  int recordId, TSortTree sort)
  : OTListViewItem(parent,  recordId)
{
  m_Sort =sort;
  setMaximumWidth( 300 );
  grid=new QGridLayout( this );
  variantLabel= new QLabel( this );
  variantLabel->setWordWrap( true );
  variantLabel->setText( "variant" );
  treeName=new QLabel( this );
  treeName->setWordWrap( true );
  treeName->setText( "name" );
  picture =new QLabel( this );
  picture->setMinimumSize( QSize( 150, 100 ) );
  picture->setText( tr( "no picture" ) );
  grid->addWidget(variantLabel, 0, 0, 1, 1 );
  grid->addWidget(treeName,1, 0, 1, 1 );
  grid->addWidget( picture, 0, 1, 2,1 );
  //grid->addWidget( picture, 0, 0, 1,1 );
  historyNewTab=new QAction( tr( "See history" ),this );
  editTree=new QAction( tr( "Edit tree data" ),  this );
  connect( editTree, SIGNAL( triggered() ), this, SLOT( editTreeSlot() ) );
  deleteTree=new QAction( tr( "Delete tree" ),  this );
  addEvent=new QAction( tr( "Add event" ), this );
  addPicture=new QAction( tr( "Add picture" ), this );
  historyNewTab=new QAction( tr( "See history" ), this );
  connect( addPicture, SIGNAL(triggered() ), this, SLOT( addPictureSlot() ) );
  connect( addEvent, SIGNAL(triggered() ), this, SLOT( addEventSlot() ) );
  connect( deleteTree, SIGNAL(triggered() ), this, SLOT( deleteTreeSlot() ) );
  connect( historyNewTab, SIGNAL( triggered() ), this, SLOT( historyNewTabSlot() ));
  fillValues();

}


OTTreeSummary::~OTTreeSummary()
{
}

void OTTreeSummary::fillValues()
{
  QString s;
  s.setNum( m_RecordId );
  s=" FROM ttd_trees WHERE treeid='"+s+"'";
  // //now , find the fields to select;
  switch ( m_Sort ) {
  case  kSortTreeByName :
    s="name,species,refpic"+ s;
    break;
  case kSortTreeBySpeciesLName :
    s="species,name,refpic"+s;
    break;
  case kSortTreeBySpeciesCName :
    s="species,name,refpic"+s;
    break;
  case kSortTreeByDate :
    s="origin_date,name,refpic"+s;
    break;
  }
  s="SELECT "+s;
  //qWarning() << s;
  QSqlQuery q;
  if ( q.exec(s) ) {
    q.next();
    QString tName;
    switch ( m_Sort ) {
    case  kSortTreeByName :
      tName=q.value( 0 ).toString();
      break;
    case kSortTreeBySpeciesLName :
      OTUtils::getSpeciesLatinName(q.value( 0 ).toInt(), tName);
      break;
    case kSortTreeBySpeciesCName :
      OTUtils::getSpeciesCommonName(q.value( 0 ).toInt(), tName);
      break;
    case kSortTreeByDate :
      tName=q.value(0).toDate().toString(QLocale().dateFormat(QLocale::ShortFormat));
      break;
    }
    variantLabel->setText( tName );
    if ( m_Sort==kSortTreeByName ) {
      OTUtils::getSpeciesFullName(q.value(1 ).toInt(), tName);
      treeName->setText( tName );
    } else {
      treeName->setText( q.value(1 ).toString() );
    }
    int defaultPic;
    picture->setAlignment(Qt::AlignCenter );
    defaultPic = OTUtils::getLastTreePic(m_RecordId, tName);
    if(tName != "") {
      tName=OTUtils::thumbDir+"/"+"thu_"+tName;
      //qWarning() << "default pic "+tName;
      QPixmap thu(tName);
      picture->setPixmap(thu);
      picture->show();
      // connect( pixmapLabel, SIGNAL( contextMenuRequested( const QPoint & ) ),
      //                  this, SLOT( picContextMenuSlot( const QPoint & ) ) );
      //         connect( pixmapLabel, SIGNAL( doubleClickRequested( const QPoint & ) ),
      //                  this, SLOT( choosePictureSlot( ) ) );
    }


  } else {
    qWarning( "query failed" );
    QSqlError err= q.lastError() ;
    qWarning() << err.text();
  }

}

void OTTreeSummary::editTreeSlot()
{
  OTNewTreeDlg  myDlg( m_RecordId, OTNewTreeDlg::EditTree , this );
  if ( myDlg.execAndProceed() ) {
    //fillValues();
  }
}

void OTTreeSummary::contextMenuEvent( QContextMenuEvent * e )
{
  QMenu menu(this);
  menu.addAction(historyNewTab);
  menu.addAction(editTree);
  menu.addAction( addEvent );
  menu.addAction( addPicture );
  menu.addAction( deleteTree );
  menu.exec(e->globalPos () );
}

void OTTreeSummary::addPictureSlot()
{
  OTNewPicDlg myDlg(kTreePicType, m_RecordId,  this );
  if ( myDlg.execAndProceed() ) {
    //fillValues();
  }
}

void OTTreeSummary::addEventSlot()
{
  OTNewEventDlg myDlg( 0, m_RecordId,  this );
  if ( myDlg.execAndProceed() ) {
    //fillValues();
  }
}

void OTTreeSummary::deleteTreeSlot()
{
  OTNewTreeDlg myDlg( m_RecordId, OTNewTreeDlg::DeleteTree );
  if ( myDlg.execAndProceed() ==QDialog::Accepted ) {
    //hide();
  }
}

void OTTreeSummary::historyNewTabSlot()
{
  emit historyNewTabSig( m_RecordId );
}

QString OTTreeSummary::exportToHtml( QString imDir,QPrinter* )
{
  QString result="<table border=\"0\" cellpadding=\"1\" width=\"200\"> \n";
  result+="<tr><td>";
  result+="<h3>"+variantLabel->text()+"</h3>";

  result+="</td><td>"+treeName->text()+"</td></tr><tr><td align=\"center\">";
  QString path, fileName,  treeName;
  OTUtils::getTreeName( m_RecordId, treeName );
  result+="<a href=\"./"+treeName+".htm\">";


  result+="<img src=\"";
  OTUtils::getLastTreePic( m_RecordId, fileName );
  path=imDir+"/"+"thu_"+fileName;
  result+=path+"\" alt=\"thu_"+fileName+"\"></a></td></tr></table><br>";
  return result;
}

void OTTreeSummary::mouseDoubleClickEvent( QMouseEvent * )
{
  emit historyNewTabSig( m_RecordId );
}

