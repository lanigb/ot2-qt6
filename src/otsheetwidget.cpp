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
#include <QFrame>
#include <QDate>
#include <QLayout>
#include <QGridLayout>
#include <QMenu>
#include <QSqlQuery>
#include <QString>
#include <QDate>
#include <QMessageBox>
#include <QtXml/QDomDocument>
#include <QtXml/QDomElement>
#include <QtXml/QDomNode>
#include <QFileDialog>
#include <QDir>
#include <QFileInfo>
#include <QTextStream>
#include <QPrinter>
#include <QPrintDialog>


#include "otindexedaction.h"
#include "otutils.h"
#include "otsheetwidget.h"
#include "otmainwindow.h"
#include "otapplication.h"

OTSheetWidget::OTSheetWidget(QWidget* parent):QScrollArea( parent )
{
  m_Bg=0;
  m_SpeciesId=0;
  m_OldSpeciesId=0;
  m_SheetId=0;
  m_New=true;
  m_Dirty=false;
}

OTSheetWidget::OTSheetWidget( int id, QWidget* parent ):QScrollArea( parent )
{
  m_Bg=0;
  m_SheetId=id;
  QString s;
  QSqlQuery q;
  s.setNum( id );
  s="SELECT speciesId FROM ttd_bdata WHERE sheetId="+s;
  if ( q.exec( s ) && q.next() ) {
    m_SpeciesId=q.value( 0 ).toInt();
    m_OldSpeciesId=m_SpeciesId;
  } else {
    qWarning() << "cant find species id for sheet" +s;
  }

  m_New=false;
  m_Dirty=false;
  //updateButtons();
}



OTSheetWidget::~OTSheetWidget()
{
}

void OTSheetWidget::setupUi()
{
  m_Bg= new QWidget;
  QVBoxLayout* mainL = new QVBoxLayout;
  QHBoxLayout* dL =new QHBoxLayout;
  QGridLayout* g= new QGridLayout;
  QLabel* lab =new QLabel( tr( "Genus" ) );
  g->addWidget( lab, 0, 0 );
  lab =new QLabel( tr( "Species" ) );
  g->addWidget( lab, 0, 1 );
  lab =new QLabel( tr( "Variety" ) );
  g->addWidget( lab, 0, 2 );
  lab =new QLabel( tr( "Common name" ) );
  g->addWidget( lab, 0, 3 );
  m_Genus= new QLineEdit;
  m_Genus->setReadOnly( true );
  g->addWidget( m_Genus, 1, 0 );
  m_Species= new QLineEdit;
  m_Species->setReadOnly( true );
  g->addWidget( m_Species, 1, 1 );
  m_Variety= new QLineEdit;
  m_Variety->setReadOnly( true );
  g->addWidget( m_Variety, 1, 2 );
  m_CommonName= new QLineEdit;
  g->addWidget( m_CommonName, 1, 3 );
  m_ChooseSpecies =new QPushButton( tr( "Choose" ) );
  g->addWidget( m_ChooseSpecies, 1,4 );
  mainL->addLayout( g );
  m_Line=new QFrame;
  m_Line->setFrameStyle( QFrame::HLine );
  mainL->addWidget( m_Line );
  lab= new QLabel( tr( "Creation date" ) );
  lab->setMaximumWidth(120);
  dL->addWidget( lab );
  m_CreationDate= new QDateEdit;
  m_CreationDate->setMaximumWidth( 90 );
  dL->addWidget( m_CreationDate );
  lab= new QLabel( tr( "Modification date" ) );
  lab->setMaximumWidth(120 );
  dL->addWidget( lab );
  m_ModifDate= new QDateEdit;
  m_ModifDate->setMaximumWidth( 90 );
  m_ModifDate->setReadOnly( true );
  dL->addWidget( m_ModifDate );
  mainL->addLayout( dL );
  lab= new QLabel( tr( "USDA zone : " ) );
  lab->setMaximumWidth( 90 );
  dL->addWidget( lab );
  m_USDA = new QSpinBox;
  m_USDA->setMaximumWidth( 60 );
  dL->addWidget( m_USDA );
  //hL->addStretch();
  mainL->addLayout(dL );
  lab= new QLabel( tr( "Generalities :" ) );
  mainL->addWidget( lab );
  m_Generalities= new QTextEdit;
  mainL->addWidget( m_Generalities );
  lab= new QLabel( tr( "Propagation :" ) );
  mainL->addWidget( lab );
  m_Propagation= new QTextEdit;
  mainL->addWidget( m_Propagation );
  lab= new QLabel( tr( "Care :" ) );
  mainL->addWidget( lab );
  m_Care= new QTextEdit;
  mainL->addWidget( m_Care );
  lab= new QLabel( tr( "Esthetics :" ) );
  mainL->addWidget( lab );
  m_Esthetics= new QTextEdit;
  mainL->addWidget( m_Esthetics );
  lab= new QLabel( tr( "Diseases :" ) );
  mainL->addWidget( lab );
  m_Phyto= new QTextEdit;
  mainL->addWidget( m_Phyto );
  lab= new QLabel( tr( "Miscellaneous :" ) );
  mainL->addWidget( lab );
  m_Misc= new QTextEdit;
  mainL->addWidget( m_Misc );
  QHBoxLayout* h= new QHBoxLayout;
  m_Revert= new QPushButton( tr( "Revert sheet" ) );
  h->addWidget( m_Revert ) ;
  m_Valid=new QPushButton( tr( "Valid sheet" ) );
  h->addWidget( m_Valid );
  connect( m_Valid, SIGNAL( clicked() ),  this,  SLOT( validSlot() ) );
  m_Delete= new QPushButton( tr( "Delete sheet" ) );
  h->addWidget( m_Delete );
  m_Export= new QPushButton( tr( "Export" ) );
  h->addWidget( m_Export );
  m_Import= new QPushButton( tr( "Import" ) );
  h->addWidget( m_Import );
  //   if ( m_New ) {


  //     } else {


  //     }
  mainL->addLayout( h );
  m_Bg->setLayout( mainL );
  setWidget( m_Bg );
  QWidget* tab= dynamic_cast<QWidget*>( parent() );
  m_Bg->resize( tab->width()-20, m_Bg->height() );
  m_Menu= new QMenu;
  m_ChooseSpecies->setMenu( m_Menu );
  initMenuActions();
  updateButtons();

}

void OTSheetWidget::setDirtySlot()
{
  m_Dirty=true;
  updateButtons();
}

void OTSheetWidget::resizeEvent( QResizeEvent * event )
{
  QWidget* tab= dynamic_cast<QWidget*>( parent() );
  if ( tab && m_Bg) {
    m_Bg->resize( tab->width()-20, m_Bg->height() );
  }
  QScrollArea::resizeEvent( event );
}


void OTSheetWidget::setSpeciesSlot(int id)
{
  QSqlQuery q;
  QString s;
  //first check if there is already a sheed with this species i
  s.setNum( id );
  //s.setNum( m_SpeciesId );
  s="SELECT sheetId FROM ttd_bdata WHERE speciesId="+s;
  qWarning() << s;
  if ( q.exec( s )  && q.next() ) {
    int sId=q.value(0 ).toInt();
    if ( sId!=m_SheetId ) {
      QString msg=tr( "This species care sheet already exists in the database. It won't be added twice." );
      QMessageBox::information (this, tr("Species sheet already in database" ), msg, QMessageBox::Ok );
      return;
    }
  }

  m_SpeciesId=id;
  s.setNum( id );
  s="SELECT speciesId,genus,species,variety,"+OTUtils::lang+" FROM ttd_species WHERE speciesId="+s;
  qWarning() << "request : "+s;
  if ( q.exec( s ) ) {
    q.next();
    m_Genus->setText( q.value( 1 ).toString() );
    m_Species->setText( q.value( 2 ).toString() );
    m_Variety->setText( q.value( 3 ).toString() );
    m_CommonName->setText( q.value( 4 ).toString() );
  }
  OTMainWindow* w=dynamic_cast<OTApplication*>(qApp )->otetsudaiqt;
  if ( w ) {
    QString s;
    OTUtils::getSpeciesFullName( q.value( 0 ).toInt(), s );
    w->setCurrentTabName(s );
  }

  setDirtySlot();
}

void OTSheetWidget::init()
{
  setupUi();
  setValues();
  makeConnections();
}



void OTSheetWidget::initMenuActions()
{
  QSqlQuery q,q1;
  QMenu* newMenu;
  m_Menu->clear();
  QString s= "SELECT DISTINCT genus FROM ttd_species WHERE 1";
  qWarning() << s;
  if (q.exec(s)){
    while (q.next()){
      bool hasResult=false;
      s="SELECT speciesId FROM ttd_species WHERE genus=\""+q.value(0).toString()+"\" AND species <>\"\"";
      //qWarning() << s;
      if (q1.exec(s) && q1.next()){
	hasResult=true;
	//qWarning("hasResult =true");
      }
      if (hasResult){
	newMenu= new QMenu(q.value(0).toString(),m_Menu);
	m_Menu->addMenu(newMenu);
	initSpeciesActions(newMenu,q.value(0).toString());
      } else {
	s="SELECT speciesId FROM ttd_species WHERE genus=\""+q.value(0).toString()+"\"";
	qWarning() << s;
	if (q1.exec(s)){
	  q1.next();
	    OTIndexedAction* action =new OTIndexedAction(q1.value(0).toInt(),q.value(0).toString(),m_Menu);
	    m_Menu->addAction(action);
	    connect( action, SIGNAL( choosen( int ) ), this, SLOT( setSpeciesSlot( int ) ) );
	  } 
      }
    }    
  }
  m_ChooseSpecies->setMenu( m_Menu );
	  
}

void OTSheetWidget::initSpeciesActions(QMenu* menu,QString genus){
  QString s;
  QMenu* newMenu;
  QSqlQuery q,q1;
 
  s="SELECT DISTINCT species FROM ttd_species WHERE genus=\""+genus+"\"";
  qWarning() << s;
  if (q.exec(s)){
    while (q.next()){
      bool hasResult=false;
      s="SELECT speciesId FROM ttd_species WHERE genus=\""+genus+"\" AND species =\""+q.value(0).toString()+ "\" AND variety <>\"\"";
      qWarning() << s;
      if (q1.exec(s) && q1.next()){
	hasResult=true;
	qWarning("hasResult =true");
      }
      if(hasResult){
	newMenu= new QMenu(q.value(0).toString(),m_Menu);
	menu->addMenu(newMenu);
	initVarietyActions(newMenu,genus,q.value(0).toString());
      } else {
	s="SELECT speciesId FROM ttd_species WHERE genus=\""+genus+"\" AND species=\""+q.value(0).toString()+"\"";
	qWarning() << s;
	if (q1.exec(s)){
	  q1.next();
	  OTIndexedAction* action =new OTIndexedAction(q1.value(0).toInt(),q.value(0).toString(),menu);
	  menu->addAction(action);
	  connect( action, SIGNAL( choosen( int ) ), this, SLOT( setSpeciesSlot( int ) ) );
	
	}  
      }
    }
  }
}
void OTSheetWidget::initVarietyActions(QMenu* menu, QString genus, QString species){ 
  QString s;
  QSqlQuery q;
  qWarning() << " variety "+species;
  s="SELECT DISTINCT speciesId,variety FROM ttd_species WHERE genus=\""+genus+"\" AND species =\""+species+"\"";// AND variety<>\"\"";
  qWarning() << s;
  if (q.exec(s)){
    while (q.next()){ 
      OTIndexedAction* action =new OTIndexedAction(q.value(0).toInt(),genus+" "+species+" "+q.value(1).toString(),menu);
      menu->addAction(action);
      connect( action, SIGNAL( choosen( int ) ), this, SLOT( setSpeciesSlot( int ) ) );
    }  
  }
}

void OTSheetWidget::validSlot()
{
  if ( m_SpeciesId==0 ) {
    QString msg=tr( "You must choose a species first." );
    ( void )QMessageBox::warning( this,  tr( "Missing Data" ), msg,
				  QMessageBox::Ok);
    return;
  } else {

    QString usda,  creation, modif, species, gener, propa, care,esth, phyto,  misc;
    QString s;
    QSqlQuery q;
    creation=m_CreationDate->date().toString(Qt::ISODate);
    modif=QDate::currentDate().toString(Qt::ISODate);
    species.setNum( m_SpeciesId );
    usda.setNum( m_USDA->value() );
    gener=m_Generalities->toPlainText();
    OTUtils::cleanString( gener );
    propa=m_Propagation->toPlainText();
    OTUtils::cleanString( propa );
    care=m_Care->toPlainText();
    OTUtils::cleanString( care );
    esth=m_Esthetics->toPlainText();
    OTUtils::cleanString( esth );
    phyto=m_Phyto->toPlainText();
    OTUtils::cleanString( phyto );
    misc=m_Misc->toPlainText() ;
    OTUtils::cleanString( misc );
    s.setNum( m_SpeciesId );
    if (m_New ) {
      //sheet not in db
      s="SELECT sheetId FROM ttd_bdata WHERE speciesId="+s;
      if ( q.exec( s )&&q.next() ) {
	QString msg=tr( "This species exists already in the database. Do you really want to add it again ?" );
	if ( QMessageBox::warning (this, tr("Species already in database" ), msg, QMessageBox::Ok, QMessageBox::No )==QMessageBox::No ) {
	  return;
	}
      } else {
	s="SELECT (MAX(sheetId)+1) FROM ttd_bdata";
	if ( q.exec(s) ) {
	  q.next();
	  int id=q.value( 0 ).toInt();
	  if ( id <1 ) {
	    id=1;
	  }
	  QString newId;
	  newId.setNum( id );
	  s="INSERT INTO ttd_bdata (sheetId,speciesId,creation_date,modif_date,USDA_zone,generalities,propagation";
	  s+=",care,esthetics,phyto,miscellaneous) ";
	  s+="VALUES ('"+newId+"','"+species+"','"+creation+"','"+modif+"','"+usda+"','"+gener+"','"+propa+"','"+care+"','"+esth+"','"+phyto+"','"+misc+"')";
	  qWarning() << s;
	  if ( !q.exec( s ) ) {
	    qWarning( "insert sheet failed" );
	  } else {
	    OTUtils::setLastCommit();
	    m_New=false;
	    m_Dirty=false;
	    m_SheetId=id;
	    updateButtons();
	    emit setSheetMap( id, this );
	    OTUtils::getMainWindow()->updateSheetList();
	  }
	}


      }

    } else {
      s.setNum( m_SheetId );
      s="UPDATE ttd_bdata SET speciesId='"+species+"',creation_date='"+creation+"',modif_date='"+modif+"',USDA_zone='"+usda+"',generalities='"+gener+"',propagation='"+propa+"',care='"+care+"',esthetics='"+esth+"',phyto='"+phyto+"',miscellaneous='"+misc+"' WHERE sheetId='"+s+"'";
      qWarning() << s;
      if ( q.exec( s ) ) {
	OTUtils::setLastCommit();
	m_New=false;
	m_Dirty=false;
	updateButtons();
	//emit updateSheetMap( m_SheetId, this );
	OTUtils::getMainWindow()->updateSheetList();
      } else {
	qWarning( "update bdata failed" );
      }
    }
  }
}

void OTSheetWidget::deleteSlot()
{
  QSqlQuery q;
  QString  s;
  s.setNum( m_SheetId );
  s="DELETE FROM ttd_bdata WHERE sheetId="+s;
  if ( q.exec( s ) ) {
    hide();
    OTUtils::getMainWindow()->updateSheetList();
    deleteLater();
  } else {
    qWarning( "Could not delete botanic sheet" );
  }
}

void OTSheetWidget::revertSlot()
{
  setValues();
  m_Dirty=false;
  m_New=false;
  updateButtons();
}

void OTSheetWidget::setValues()
{
  if ( m_New ) {
    m_CreationDate->setDate( QDate::currentDate() );
  } else {
    QString s;
    QSqlQuery q;
    s.setNum( m_SheetId );
    s="SELECT ttd_species.genus,ttd_species.species,ttd_species.variety,ttd_species."+OTUtils::lang +",ttd_bdata.creation_date,ttd_bdata.modif_date,ttd_bdata.USDA_zone,ttd_bdata.generalities,ttd_bdata.propagation,ttd_bdata.care,ttd_bdata.esthetics,ttd_bdata.phyto,ttd_bdata.miscellaneous FROM ttd_bdata, ttd_species WHERE ttd_bdata.sheetId="+s +" AND ttd_species.speciesId=ttd_bdata.speciesId";
    qWarning() << s;
    if ( q.exec( s ) && q.next() ) {
      m_Genus->setText( q.value( 0 ).toString() );
      m_Species->setText( q.value( 1 ).toString() );
      m_Variety->setText( q.value( 2 ).toString() );
      m_CommonName->setText( q.value( 3).toString() );
      m_CreationDate->setDate( q.value( 4 ).toDate() );
      m_ModifDate->setDate( q.value( 5 ).toDate() );
      m_USDA->setValue( q.value( 6 ).toInt() );
      m_Generalities->setHtml( q.value( 7).toString());
      m_Propagation->setHtml( q.value( 8).toString() );
      m_Care->setHtml( q.value( 9).toString());
      m_Esthetics->setHtml( q.value( 10).toString());
      m_Phyto->setHtml( q.value(11).toString());
      m_Misc->setHtml( q.value( 12).toString());
      m_Dirty=false;
    }
  }
  updateButtons();
}

void OTSheetWidget::updateButtons()
{
  qWarning( "update buttons" );
  // work button by button
  if ( m_Dirty ) {
    m_Valid->setEnabled( true );
  } else {
    m_Valid->setEnabled( false );
  }
  if ( m_Dirty && !m_New ) {
    m_Revert->setEnabled( true );
  } else {
    m_Revert->setEnabled( false );
  }
  if ( !m_New ) {
    m_Export->setEnabled( true );
  } else {
    m_Export->setEnabled( false );
  }
  if ( m_New && !m_Dirty ) {
    m_Import->setEnabled( true );
  } else {
    m_Import->setEnabled( false );
  }
  if ( !m_New ) {
    m_Delete->setEnabled( true );
  } else {
    m_Delete->setEnabled( false );
  }


}

void OTSheetWidget::exportSlot()
{
  QString fileName =
    QFileDialog::getSaveFileName(this, tr("Export Botanical Sheet"),
				 QDir::currentPath(),
				 tr("xml files (*.xml)"));
  if (fileName.isEmpty())
    return;
  QFileInfo info(fileName);
  if (info.completeSuffix()!="xml") {
    fileName=info.filePath()+".xml";
  }

  QFile file(fileName);
  if (!file.open(QFile::WriteOnly | QFile::Text)) {
    QMessageBox::warning(this, tr("Botanical Sheet"),
			 tr("Cannot write file %1:\n%2.")
			 .arg(fileName)
			 .arg(file.errorString()));
    return;
  }

  write(&file);
}

void OTSheetWidget::importSlot()
{

  QString fileName =
    QFileDialog::getOpenFileName(this, tr("Open Botanical Sheet"),
				 QDir::currentPath(),
				 tr("xml Files (*.xml)"));
  if (fileName.isEmpty())
    return;

  QFile file(fileName);
  if (!file.open(QFile::ReadOnly | QFile::Text)) {
    QMessageBox::warning(this, tr("Botanical Sheet"),
			 tr("Cannot read file %1:\n%2.")
			 .arg(fileName)
			 .arg(file.errorString()));
    return;
  }
  read( &file );
}

void OTSheetWidget::write( QFile* file )
{
  QDomDocument doc( "ot2_botanical_sheet" );
  // create the root element
  QDomElement root = doc.createElement(doc.doctype().name());
  root.setAttribute("version","1.1");
  doc.appendChild(root);


  QDomElement species = doc.createElement("species_data");
  species.setAttribute("genus", m_Genus->text());
  species.setAttribute("species", m_Species->text());
  species.setAttribute("variety", m_Variety->text());
  species.setAttribute( OTUtils::lang,  m_CommonName->text() );
  root.appendChild( species );

  //date
  QDomElement date= doc.createElement( "dates" );
  date.setAttribute( "creation_date", m_CreationDate->date().toString( Qt::ISODate ) );
  date.setAttribute( "modification_date", m_ModifDate->date().toString( Qt::ISODate ) );
  root.appendChild( date );

  //USDA
  QDomElement usda= doc.createElement( "usda" );
  usda.setAttribute( "zone", m_USDA->value() );
  root.appendChild( usda );

  //generalities
  QDomElement generalities = doc.createElement("generalities");
  QDomCDATASection data =doc.createCDATASection( m_Generalities->toPlainText() );
  generalities.appendChild( data );
  root.appendChild( generalities );


  QDomElement propagation = doc.createElement( "propagation" );
  QDomCDATASection data1 =doc.createCDATASection( m_Propagation->toPlainText() );
  propagation.appendChild( data1 );
  root.appendChild( propagation );

  QDomElement care = doc.createElement( "care" );
  QDomCDATASection data2 =doc.createCDATASection( m_Care->toPlainText() );
  care.appendChild( data2 );
  root.appendChild( care );

  QDomElement esthetics = doc.createElement( "esthetics" );
  QDomCDATASection data3 =doc.createCDATASection( m_Esthetics->toPlainText() );
  esthetics.appendChild( data3 );
  root.appendChild( esthetics );

  QDomElement phyto = doc.createElement( "phyto" );
  QDomCDATASection data4 =doc.createCDATASection( m_Phyto->toPlainText() );
  phyto.appendChild( data4 );
  root.appendChild( phyto );

  QDomElement misc = doc.createElement( "misc" );
  QDomCDATASection data5 =doc.createCDATASection( m_Misc->toPlainText() );
  misc.appendChild( data5 );
  root.appendChild( misc );

  QTextStream t( file );
  t << doc.toString();
  file->flush();

}

void OTSheetWidget::read( QFile* file )
{
  //QTextStream st(file);
  //QString s=st.readAll();
  QByteArray ba=file->readAll();
  file->close();
  QString s=QString( ba );
  QString iso=QString::fromLatin1( ba );
  QDomDocument doc;
  doc.setContent( s );
  if ( doc.doctype().name() == "ot2_botanical_sheet" )  {
    //this an ot2 botanical sheet
    QDomElement root=doc.documentElement();
    int vers=root.attribute( "version" ).toInt();
    if ( vers >1.1 ) {
      QString st = tr( "This botanical sheet has been created by a newer version of OT2" );
      s+=tr( "\n. It can be used but some of the information may not be read properly" );
      ( void ) QMessageBox::warning(0, tr("Newer version "),st,
				    QMessageBox::Ok);
    }
    QDomNodeList nodes = root.elementsByTagName("species_data");
    QDomElement element;
    QDomNode subnode;
    QDomElement subelement;
    QDomAttr a;
    QDomCDATASection section;
    QString genus, species,  variety,  common,cDate,mDate ;
    element = nodes.item(0).toElement();
    a = element.attributeNode( "genus" );
    genus=a.value();
    qWarning() << genus;
    a = element.attributeNode( "species" );
    species=a.value();
    qWarning() << species;
    a = element.attributeNode( "variety" );
    variety=a.value();
    qWarning() << variety;
    a = element.attributeNode( OTUtils::lang );
    common=a.value();
    qWarning() << common;

    manageSpecies ( genus,  species, variety, common );


    //date
    nodes=root.elementsByTagName("dates" );
    element= nodes.item( 0 ).toElement();
    a=element.attributeNode( "creation_date" );
    s=a.value();
    QDate d=QDate::fromString( s, Qt::ISODate );
    m_CreationDate->setDate( d );
    a=element.attributeNode( "modification_date" );
    s=a.value();
    d=QDate::fromString( s, Qt::ISODate );
    m_ModifDate->setDate( d );


    nodes=root.elementsByTagName( "usda" );
    element= nodes.item( 0 ).toElement() ;
    a=element.attributeNode( "zone" ) ;
    m_USDA->setValue( a.value().toInt() );

    // generalities
    nodes=root.elementsByTagName( "generalities" );
    element= nodes.item( 0 ).toElement() ;
    subnode=element.firstChild();
    m_Generalities->setText( subnode.toCDATASection().data() );

    // propagation
    nodes=root.elementsByTagName( "propagation" );
    element= nodes.item( 0 ).toElement() ;
    subnode=element.firstChild();
    m_Propagation->setText( subnode.toCDATASection().data() );

    // care
    nodes=root.elementsByTagName( "care" );
    element= nodes.item( 0 ).toElement() ;
    subnode=element.firstChild();
    m_Care->setText( subnode.toCDATASection().data() );


    // esthetics
    nodes=root.elementsByTagName( "esthetics" );
    element= nodes.item( 0 ).toElement() ;
    subnode=element.firstChild();
    m_Esthetics->setText( subnode.toCDATASection().data() );

    // phyto
    nodes=root.elementsByTagName( "phyto" );
    element= nodes.item( 0 ).toElement() ;
    subnode=element.firstChild();
    m_Phyto->setText( subnode.toCDATASection().data() );

    // misc
    nodes=root.elementsByTagName( "misc" );
    element= nodes.item( 0 ).toElement() ;
    subnode=element.firstChild();
    m_Misc->setText( subnode.toCDATASection().data() );
    m_New=true;
    m_Dirty=false;
    updateButtons();


  } else {
    if (! tryReadBudSheet(iso ) ) {
      qWarning( "request failed in sheet widget import" );
      QString myS=tr( "This file was not in a format understood by OT2" );
      ( void ) QMessageBox::warning(0, tr("Failure while reading sheet"),myS,
				    QMessageBox::Ok);

    }

  }
}



int OTSheetWidget::getSheetId()
{
  return m_SheetId;
}

void OTSheetWidget::makeConnections()
{

  connect ( m_CreationDate, SIGNAL(dateChanged(QDate)),this,SLOT( setDirtySlot() ) );
  connect( m_Generalities, SIGNAL( textChanged() ), this, SLOT( setDirtySlot() ) );
  connect( m_Propagation, SIGNAL( textChanged() ), this, SLOT( setDirtySlot() ) );
  connect( m_Care, SIGNAL( textChanged() ), this, SLOT( setDirtySlot() ) );
  connect( m_Phyto, SIGNAL( textChanged() ), this, SLOT( setDirtySlot() ) );
  connect( m_Misc, SIGNAL( textChanged() ), this, SLOT( setDirtySlot() ) );
  connect( m_Revert, SIGNAL( clicked() ),  this,  SLOT( revertSlot() ) );
  connect( m_Delete, SIGNAL( clicked() ),  this,  SLOT( deleteSlot() ) );
  connect( m_Export, SIGNAL( clicked() ), this, SLOT( exportSlot() ) );
  connect( m_Import, SIGNAL( clicked() ), this, SLOT( importSlot() ) );
}

int OTSheetWidget::getSpeciesId()
{
  return m_SpeciesId;
}

int OTSheetWidget::getOldSpeciesId()
{
  return m_OldSpeciesId;
}

bool OTSheetWidget::tryReadBudSheet( QString iso )
{
  bool result =false;

  if ( iso.contains( "<FICBOTA>", Qt::CaseInsensitive ) ) {
    iso= iso.replace( "<?xml version=\"1.0\" encoding=\"ISO-8859-1\" standalone=\"yes\" ?>","<!DOCTYPE bud_botanical_sheet>" );
    iso.replace( "<FICBOTA>","<bud_botanical_sheet>" );
    iso.replace( "</FICBOTA>","</bud_botanical_sheet>");
    qWarning() << iso;
    QDomDocument doc;
    doc.setContent( iso );
    QDomElement root=doc.documentElement();
    QDomNodeList nodes;
    QDomElement element;
    QDomNode subnode;
    QDomAttr a;

    //creation date
    nodes = root.elementsByTagName("FB_DATE_CREATION");
    element= nodes.item( 0 ).toElement() ;
    subnode=element.firstChild();
    QString createDate=subnode.nodeValue();
    createDate.replace( "/", "-" );
    qWarning() << "date creation " +createDate;
    QDate d=QDate::fromString( createDate, Qt::ISODate );
    m_CreationDate->setDate( d );

    //modif date
    nodes = root.elementsByTagName("FB_DATE_MODIF");
    element= nodes.item( 0 ).toElement() ;
    subnode=element.firstChild();
    QString modifDate=subnode.nodeValue();
    modifDate.replace( "/", "-" );
    qWarning() << "date modif " +modifDate;
    d=QDate::fromString( createDate, Qt::ISODate );
    m_ModifDate->setDate( d );

    //genus
    nodes = root.elementsByTagName("FB_GENRE");
    element= nodes.item( 0 ).toElement() ;
    subnode=element.firstChild();
    QString genus=subnode.nodeValue();
    qWarning() << "genus "+genus;

    //species
    nodes = root.elementsByTagName("FB_ESPECE");
    element= nodes.item( 0 ).toElement() ;
    subnode=element.firstChild();
    QString species=subnode.nodeValue();
    qWarning() << "species "+species;

    //species
    nodes = root.elementsByTagName("FB_VARIETE");
    element= nodes.item( 0 ).toElement() ;
    subnode=element.firstChild();
    QString variety=subnode.nodeValue();
    qWarning() << "variety "+variety;

    //common name
    nodes = root.elementsByTagName("FB_NOM_COMMUN");
    element= nodes.item( 0 ).toElement() ;
    subnode=element.firstChild();
    QString common=subnode.nodeValue();


    manageSpecies ( genus,  species, variety, common );

    //USDA zone
    nodes = root.elementsByTagName( "FB_USDA" );
    element = nodes.item( 0 ).toElement();
    subnode=element.firstChild();
    m_USDA->setValue( subnode.nodeValue().toInt() );

    //generalities
    QString newStr;
    nodes = root.elementsByTagName( "FB_OBS_GEN" );
    element = nodes.item( 0 ).toElement();
    subnode=element.firstChild();
    newStr= subnode.nodeValue();

    nodes = root.elementsByTagName( "FB_OBS_CON" );
    element = nodes.item( 0 ).toElement();
    subnode=element.firstChild();
    newStr+=" \n"+ subnode.nodeValue();
    m_Generalities->setText( newStr );

    // Propagation

    nodes=root.elementsByTagName( "FB_OBS_MULTI" );
    element= nodes.item( 0 ).toElement() ;
    subnode=element.firstChild();
    m_Propagation->setText(  subnode.toCDATASection().data() );

    //Care

    nodes = root.elementsByTagName( "FB_OBS_TERRE" );
    element = nodes.item( 0 ).toElement();
    subnode=element.firstChild();
    newStr= subnode.nodeValue();

    nodes = root.elementsByTagName( "FB_OBS_TAILLE" );
    element = nodes.item( 0 ).toElement();
    subnode=element.firstChild();
    newStr+=" \n"+ subnode.nodeValue();

    nodes = root.elementsByTagName( "FB_OBS_LIG" );
    element = nodes.item( 0 ).toElement();
    subnode=element.firstChild();
    newStr+=" \n"+ subnode.nodeValue();

    m_Care->setText( newStr );

    //Esthetics
    nodes = root.elementsByTagName( "FB_OBS_STYLE" );
    element = nodes.item( 0 ).toElement();
    subnode=element.firstChild();
    newStr=subnode.nodeValue();
    nodes = root.elementsByTagName( "FB_OBS_POT" );
    element = nodes.item( 0 ).toElement();
    subnode=element.firstChild();
    newStr+="\n"+subnode.nodeValue();

    m_Esthetics->setText(newStr );

    //Phyto
    nodes = root.elementsByTagName( "FB_OBS_MALADIES" );
    element = nodes.item( 0 ).toElement();
    subnode=element.firstChild();
    newStr=subnode.nodeValue();
    nodes = root.elementsByTagName( "FB_OBS_INSECTES" );
    element = nodes.item( 0 ).toElement();
    subnode=element.firstChild();
    newStr+=" \n"+ subnode.nodeValue();
    nodes = root.elementsByTagName( "FB_OBS_CHAMPI" );
    element = nodes.item( 0 ).toElement();
    subnode=element.firstChild();
    newStr+=" \n"+ subnode.nodeValue();
    nodes = root.elementsByTagName( "FB_OBS_ENGRAIS" );
    element = nodes.item( 0 ).toElement();
    subnode=element.firstChild();
    newStr+=" \n"+ subnode.nodeValue();
    m_Phyto->setText( newStr );

    //Misc

    nodes = root.elementsByTagName( "FB_OBS_CONSEILS" );
    element = nodes.item( 0 ).toElement();
    subnode=element.firstChild();
    newStr=subnode.nodeValue();

    m_Misc->setText( newStr ); m_New=true;
    m_Dirty=false;
    updateButtons();
    result=true;




  }

  return result;
}

void OTSheetWidget::manageSpecies( QString genus, QString species,
                                   QString variety,QString common )
{
  //clean species
  QString s1, s2;
  s1=genus.mid( 0, 1 );
  s2=genus.mid( 1 );
  s2=s2.toLower();
  genus=s1+s2;
  OTUtils::cleanString( genus );
  species=species.toLower();
  OTUtils::cleanString( species );
  OTUtils::cleanString( variety );
  OTUtils::cleanString( common );
  //find if there is a corresponding species in the Db
  QString s, id;
  QSqlQuery q;
  s="SELECT speciesId,"+OTUtils::lang+"  FROM ttd_species WHERE genus=\""+genus+"\" AND species=\""+species+"\" AND variety=\""+variety+"\"";
  qWarning() << s;
  if ( q.exec( s ) ) {
    if (  !q.next() ) {
      //species not found
      //insert species in db ?
      QString msg=tr( "No species " );
      msg+=genus+ " "+species+" "+ variety+tr( " found in database." );
      msg+=tr( "\n Should OT2 create it ?" );
      msg+=tr( "\n Press \"yes\" to create it, \"no\" to abort." );
      if (  QMessageBox::question ( this, tr( "No such species in database" ), msg,QMessageBox::Yes, QMessageBox::No )==QMessageBox::Yes ) {
	//do insertion
	QString s, id ;
	QString cd0, cd1, cd2, cd3;
	cd0=genus;
	cd1=species;
	cd2=variety;
	cd3=common;
	s="SELECT (MAX(speciesId)+1) FROM ttd_species";
	if ( q.exec( s ) ) {
	  q.next();
	  int newId=q.value( 0 ).toInt();
	  //sometimes weird things may appear when id=0 because
	  //at the same time this NULL
	  if ( newId<1 ) {
	    newId=1;
	  }
	  id.setNum(newId );
	  s="INSERT INTO ttd_species (speciesId, genus,species,variety,";
	  s+=OTUtils::lang+") ";
	  s+="VALUES ("+id+",'"+cd0+"','"+cd1+"','"+cd2+"','"+cd3+"')";
	  q.exec( s );
	  OTUtils::setLastCommit();
	  initMenuActions();
	  setSpeciesSlot(  newId );
	} else {
	  qWarning( "max id query in table row failed" );
	}
      } else {
	//abort
	return;
      }


    } else{
      m_SpeciesId=q.value( 0 ).toInt();
    }

    m_Genus->setText( genus );
    m_Species->setText( species );
    m_Variety->setText( variety );
    m_CommonName->setText( common );
  }
}

bool OTSheetWidget::canPrint(){
  return true;
}

void OTSheetWidget::doPrint(){
  //qWarning() << "get imdir "+getImDir(); 
  QPrinter printer(QPrinter::HighResolution);
  printer.setFullPage(true);
  QPrintDialog *dlg = new QPrintDialog(&printer, this);
  if (dlg->exec() == QDialog::Accepted) {
    int w=printer.pageLayout().pageSize().size(QPageSize::Point).width();
    QString s=exportToHtml(w);
    //int pWidth = printer.pageLayout().pageSize().size(QPageSize::Point).width();

    QTextEdit edit;
    edit.setHtml( s );
    qWarning() << "print string "+ s;
    edit.document()->print(&printer);
    delete dlg;
  }
}

void  OTSheetWidget::htmlExportSlot(){
}
QString OTSheetWidget::exportToHtml(int width){
  QString widthStr;
    widthStr.setNum(width);
    QString s; 
    s= "<table width=\""+widthStr+"\">\n";
    s+="<tr align=\"center\"><td><h2>"+ tr("Botanical sheet")+"</h2></td></tr>\n<br><br>";
    s+="<tr align =\"left\"><td><h3>"+tr("Genus")+ " : </h3><em>"+m_Genus->text()+"</em></td>"; 
    if (!m_Species->text().isEmpty()){
	s+="<td><h3>"+tr("Species")+ " : </h3><em>"+m_Species->text()+"</em></td>";}
    if (!m_Variety->text().isEmpty()){
	s+="<td><h3>"+tr("Variety")+ " : </h3><em>"+m_Variety->text()+"</em></td>";}
s+="<tr>\n";
    s+="<tr align =\"left\"><td>"+tr("Creation date")+" "+m_CreationDate->date().toString()+"</td><td>"+tr("Modification date")+" "+m_ModifDate->date().toString()+"</td><td>"+tr("USDA zone : " );
    widthStr.setNum( m_USDA->value());
    s+=widthStr+"</td></tr>\n";
    s+="<tr><td><h4>"+ tr( "Generalities :" )+"</h4></td><tr>\n";
    s+="<tr><td>"+m_Generalities->toPlainText()+"</td><tr>\n";
    s+="<tr><td><h4>"+ tr( "Propagation :" )+"</h4></td><tr>\n";
    s+="<tr><td>"+m_Propagation->toPlainText()+"</td><tr>\n";
    s+="<tr><td><h4>"+ tr( "Care :" )+"</h4></td><tr>\n";
    s+="<tr><td>"+m_Care->toPlainText()+"</td><tr>\n";
    s+="<tr><td><h4>"+ tr( "Esthetics :" ) +"</h4></td><tr>\n";
    s+="<tr><td>"+m_Esthetics->toPlainText()+"</td><tr>\n";
    s+="<tr><td><h4>"+ tr( "Diseases :" ) +"</h4></td><tr>\n";
    s+="<tr><td>"+m_Phyto->toPlainText()+"</td><tr>\n";
    s+="<tr><td><h4>"+ tr( "Miscellaneous :" ) +"</h4></td><tr>\n";
    s+="<tr><td>"+m_Misc->toPlainText()+"</td><tr>\n";
    s+="</table>";
    return s;
}
