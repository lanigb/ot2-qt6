/***************************************************************************
                          otnewtreedlg.cpp  -  description
                             -------------------
    begin                : jeu avr 24 2003
    copyright            : (C) 2003 by Alain Bertrand
    email                : alainbe@free.fr
***************************************************************************/

/***************************************************************************
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/


#include <QDebug>
#include <QComboBox>
#include <QMessageBox>
#include <QLineEdit>
#include <QLabel>
#include <QDateTime>
#include <QDateTimeEdit>
#include <QPushButton>
#include <QSqlQuery>
#include <QSpinBox>
#include <QGroupBox>
#include <QTextEdit>
#include <QPixmap>
#include <QImage>
#include <QCursor>
#include <QCoreApplication>
#include <QEvent>
#include <QCompleter>
#include <QStringList>
#include <QPalette>
#include <QColor>


#include "otutils.h"
#include "otapplication.h"
#include "otchoosedefaultpic.h"
#include "otnewtreedlg.h"
#include "otutils.h"
#include "otmainwindow.h"
#include "ottreeevent.h"

//TO DO fix the lazy programming that makes m_PicId=0 mean
// no defined ref pic
OTNewTreeDlg::OTNewTreeDlg(OperMode mode, QWidget *parent )
  : QDialog(parent) {
  setupUi( this );
  m_BgRed=false;
  m_PicModified=false;
  m_TreeId=-1;
  m_Mode=mode;
  m_ShowPic=m_DefaultPic=0;
  init();
}

OTNewTreeDlg::OTNewTreeDlg( int treeId, OperMode mode, QWidget *parent)
  : QDialog(parent) {
  setupUi( this );
  m_BgRed=false;
  m_PicModified=false;
  m_OriginTreeOk=true;
  m_TreeId=treeId;
  m_Mode=mode;
  init();
}

OTNewTreeDlg::~OTNewTreeDlg() {
}

void OTNewTreeDlg::init() {
  m_DefaultPic=0;
  m_ShowPic=0;
  //m_DateOk=true; // always ok
  m_NameOk=m_SpeciesOk=(m_Mode != NewTree);
  if ( OTUtils::lang=="french" ) {
    dateEdit->setDisplayFormat("dd-MM-yyyy");
  }
  setUpComboBoxes();
  treePic->setText(tr("No picture yet."));
  //  treePic->setScaledContents(true);
  //     treePic->setAlignment(Qt::AlignCenter );
  switch(m_Mode) {
  case NewTree:
    setWindowTitle(tr("Add a new tree"));
    choosePicture->hide();
    dateEdit->setDate( QDate::currentDate());
    break;
  case EditTree:
    setWindowTitle(tr("Edit a tree"));
    choosePicture->setEnabled( true );
    setEditValues();
    break;
  case DeleteTree:
    setWindowTitle(tr("Delete a tree"));
    setEditValues();
    disableEditing();
    choosePicture->hide();
    acceptButton->setText(tr("Delete"));
    break;
  case SearchTree:
    setWindowTitle( tr("Search for a tree"));
    treePic->hide();
    choosePicture->hide();
    acceptButton->setText(tr("Search"));
    break;
  }
  //dateEdit->setAutoAdvance( m_Mode == NewTree );
  acceptButton->setDefault(m_Mode != DeleteTree);
  cancelButton->setDefault(m_Mode == DeleteTree);
  checkAcceptButton();
  //init completer for location
  QSqlQuery q;
  QStringList locationList, vendorList;
  QString s="SELECT DISTINCT origin_location FROM ttd_trees WHERE 1";
  if (q.exec(s)){
    while (q.next()){
      locationList.append(q.value(0).toString());
    }
  }
  QCompleter* completer= new QCompleter(locationList,this);
  completer->setCaseSensitivity(Qt::CaseInsensitive);
  placeEdit->setCompleter(completer);


  //init completer for location;
  s="SELECT DISTINCT origin_vendor FROM ttd_trees WHERE 1";
  if (q.exec(s)){
    while (q.next()){
      vendorList.append(q.value(0).toString());
    }
  }
  completer= new QCompleter(vendorList,this);
  completer->setCaseSensitivity(Qt::CaseInsensitive);
  saleEdit->setCompleter(completer);



  connect( nameEdit, SIGNAL(textChanged ( const QString & )), this, SLOT (checkNameSlot()));
  connect( originBox, SIGNAL(activated ( int )  ), this, SLOT( reactToOriginSlot() ) );
  connect( originTreeBox, SIGNAL(activated ( int )  ), this, SLOT( checkOriginTreeSlot() ) );
  connect( speciesBox, SIGNAL(activated ( int )  ), this, SLOT( checkSpeciesSlot() ) );
  connect( styleBox, SIGNAL(activated ( int )  ), this, SLOT( checkStyleSlot() ) );
  connect( originBox, SIGNAL(activated ( int )  ), this, SLOT( checkOriginSlot() ) );
  connect( dateEdit, SIGNAL( valueChanged(const QDate&) ), this, SLOT( checkDateSlot() ) );
  connect( choosePicture, SIGNAL( clicked() ), this, SLOT( choosePicSlot(  ) ) );
  connect( treeType, SIGNAL( activated(int) ), this, SLOT( checkTypeSlot() ) );

}

void OTNewTreeDlg::setUpComboBoxes() {
  //the combo boxes are set to DuplicatesEnabled (false )
  // to allow easy selection of the desired value
  // by  setCurrentText()
  OTUtils::insertSpeciesChoice(speciesBox) ;
  speciesBox->setDuplicatesEnabled (false ) ;
  speciesBox->setMinimumHeight(speciesBox->sizeHint().height());
  OTUtils::insertStyleChoice(styleBox);
  styleBox->setDuplicatesEnabled (false ) ;
  styleBox->setMinimumHeight(styleBox->sizeHint().height());
  OTUtils::insertOriginTypeChoice(originBox);
  originBox->setDuplicatesEnabled (false ) ;
  originBox->setMinimumHeight(originBox->sizeHint().height());
  OTUtils::insertOriginTreeChoice(originTreeBox);
  originTreeBox->setDuplicatesEnabled (false ) ;
  originTreeBox->setMinimumHeight(originTreeBox->sizeHint().height());
  //dateEdit->setSeparator("/");
  OTUtils::insertTreeType(treeType, false);
}

void OTNewTreeDlg::checkNameSlot() {
  QString name=nameEdit->text();
  switch(m_Mode) {
  case NewTree:
    //new tree: the name shouldn't be already used
    if (!OTUtils::checkFreeTreeName(name) && !name.isEmpty()) {
      QMessageBox::warning (0, tr("Warning!"),
			    tr("Each tree should have a unique name.This one is already used."),
			    QMessageBox::Ok );
      m_NameOk=false;
      if (! m_BgRed){
	QPalette pal =nameEdit->palette();
	pal.setColor(QPalette::Base,QColor(255, 126, 128,255));
	nameEdit->setPalette(pal);
	nameEdit->setAutoFillBackground(true);
	nameEdit->update();
	m_BgRed=true;
      }
    } else {
      if ( m_BgRed){
	QPalette pal =placeEdit->palette();
	nameEdit->setPalette(pal);
	nameEdit->setAutoFillBackground(true);
	nameEdit->update();
	m_BgRed=false;
      }
      
      if (name.isEmpty()){
	m_NameOk=false;
      } else {
	m_NameOk=true;
      }
      //            qWarning("name not used");
    }
    break;
  case EditTree:
    //if the name is already used, the treeId should be the same
    if (!OTUtils::checkFreeTreeName(name) && !name.isEmpty()) {
      int oldTreeId= OTUtils::getTreeId(name);
      if (oldTreeId!=m_TreeId) {
	QMessageBox::warning (0, tr("Warning!"),
			      tr("Each tree should have a unique name.This one is already used."),
			      QMessageBox::Ok );
	m_NameOk=false;
	if (! m_BgRed){
	  QPalette pal =nameEdit->palette();
	  pal.setColor(QPalette::Base,QColor(255, 126, 128,255));
	  nameEdit->setPalette(pal);
	  nameEdit->setAutoFillBackground(true);
	  nameEdit->update();
	  m_BgRed=true;
	}
      } else {
	if ( m_BgRed){
	  QPalette pal =placeEdit->palette();
	  nameEdit->setPalette(pal);
	  nameEdit->setAutoFillBackground(true);
	  nameEdit->update();
	  m_BgRed=false;
	}
	m_NameOk=true;
	//                qWarning("same tree");
      }
    }
    break;
  case DeleteTree:
    // name is disabled, can't be edited
    m_NameOk=true;
    break;
  case SearchTree:
    // any name is ok
    m_NameOk=true;
    break;
  }
  checkAcceptButton();
}

void  OTNewTreeDlg::reactToOriginSlot() {
  //    qWarning("myslot");
  int oType=originBox->itemData ( originBox->currentIndex()).toInt();
  QString msg;
  msg.setNum(oType);
  qWarning() << msg;
  if (oType==kOLayering|| oType== kOCutting || oType== kODerivation) {
    //derivation, cutting or air layering
    originTreeLabel->setEnabled(true);
    originTreeBox->setEnabled(true);
    m_CanHaveOriginTree=true;
    checkOriginTreeSlot();
  } else {
    originTreeLabel->setEnabled(false);
    originTreeBox->setCurrentIndex(0);
    originTreeBox->setEnabled(false);
    m_CanHaveOriginTree=false;
    m_OriginTreeOk=true;
  }
  checkOriginTreeSlot();
  checkAcceptButton();
}

void OTNewTreeDlg::checkDateSlot() {
  if (dateEdit->date().isValid()) {
    //m_DateOk=true;
  } else {
    QMessageBox::warning (0, tr("Warning!"),
			  tr("This date is not valid."),
			  QMessageBox::Ok );
    //m_DateOk=false;
  }
  checkAcceptButton();
}

void OTNewTreeDlg::checkOriginTreeSlot() {
  if (speciesBox->currentIndex()>0 && originTreeBox->currentIndex()>0 ){
    int oTree=originTreeBox->itemData(originTreeBox->currentIndex()).toInt();
    QString spName;
    OTUtils::getFullSpeciesOfTree(oTree,spName);
    if (speciesBox->currentText()!=spName) {
      QMessageBox::warning (0, tr("Warning!"),
			    tr("The tree and the origin tree should be of the same species."),
			    QMessageBox::Ok );
      m_OriginTreeOk=false;
    } else {
      m_OriginTreeOk=true;
    }
  }
  int oType=originBox->itemData ( originBox->currentIndex()).toInt();
  if ( oType== kODerivation){
    if(originTreeBox->currentIndex()==0 ){
      // if the user choose derivation, one origin tree must be
      //choosen
      m_OriginTreeOk=false;
    } else {
      //if one origin tree is choosen the number of trees one wants to
      //derive should be less than the actual number - 1
      int treeNum=OTUtils::getTreeNum(originTreeBox->itemData( originTreeBox->currentIndex()).toInt() );
      numberSpin->setMaximum(treeNum-1);
      // let fix the age of the new tree.
      QString sql;
      QSqlQuery q;
      sql.setNum(originTreeBox->itemData(originTreeBox->currentIndex()).toInt() );
      sql="SELECT origin_date,origin_age FROM ttd_trees WHERE treeId='"+sql+"'";
      if (q.exec(sql)){
	q.next();
	QDate oDate=q.value(0).toDate();
	QDate now=QDate::currentDate();
	// now.addDays(-oDate.day());
	//                 now.addMonths(-oDate.month());
	//                 now.addYears(-oDate.year());
	//qWarning() << "temps écoulé " << now.toString();
	ageSpin->setValue(now.year()-oDate.year()+q.value(1).toInt());
      } else {
	qWarning("age query failed");
      }
    }
  }else {
    m_OriginTreeOk=true;
  }

  //if the species of the tree is not choosen yet, let fix it
  if ((oType== kODerivation|| oType==kOLayering|| oType== kOCutting)&& speciesBox->currentIndex()==0){
    int sp=OTUtils::getSpeciesIdOfTree(originTreeBox->itemData(originTreeBox->currentIndex()).toInt());
    //speciesBox->selectMappedItem(sp);
    int index=speciesBox->findData( QVariant( sp ) );
    speciesBox->setCurrentIndex( index );
  }
  checkAcceptButton();
}

void OTNewTreeDlg::checkSpeciesSlot() {
  int spId=speciesBox->itemData(speciesBox->currentIndex() ).toInt();
  if (spId>=1) {
    m_SpeciesOk=true;
  } else {
    m_SpeciesOk=false;
  }
  checkOriginTreeSlot();
  //checkAcceptButton();
}

void OTNewTreeDlg::checkStyleSlot() {
  int spId=styleBox->itemData(styleBox->currentIndex() ).toInt();
  if (spId>=1) {
    //        m_StyleOk=true;
  } else {
    //    m_StyleOk=false;
  }
  checkAcceptButton();
}

void OTNewTreeDlg::checkOriginSlot() {
  int spId=originBox->itemData( originBox->currentIndex() ).toInt();
  if (spId>=1) {
    //    m_OriginOk=true;
  } else {
    // m_OriginOk=false;
  }
  checkAcceptButton();
}

void OTNewTreeDlg::checkAcceptButton() {
  qWarning("m_NameOk %d  m_SpeciesOk %d", (int)m_NameOk, (int)m_SpeciesOk );
  acceptButton->setEnabled( (m_NameOk && m_SpeciesOk && m_OriginTreeOk) || m_Mode==SearchTree );
}

void OTNewTreeDlg::setEditValues() {
  QSqlQuery query;
  QString sql, msg;
  sql.setNum(m_TreeId);
  sql="SELECT * FROM ttd_trees WHERE treeId='"+sql+"'";
  //qWarning(sql);
  if (query.exec(sql)) {
    query.next();
    nameEdit->setText(query.value(2).toString());
    //speciesBox->selectMappedItem(query.value(3).toInt());
    int index=speciesBox->findData( query.value(3) );
    speciesBox->setCurrentIndex( index );
    numberSpin->setValue(query.value(4).toInt());
    int item=query.value(14).toInt();
    treeType->setCurrentIndex(item-2);
    //OTUtils::getStyle(query.value(5).toInt(), msg);
    //styleBox->selectMappedItem(query.value(5).toInt());
    index=styleBox->findData( query.value(5) );
    styleBox->setCurrentIndex( index );
    //OTUtils::getOrigin(query.value(6).toInt(), msg);
    //originBox->setCurrentText(msg);
    //originBox->selectMappedItem(query.value(6).toInt());
    index=originBox->findData(query.value(6) );
    originBox->setCurrentIndex( index );
    saleEdit->setText(query.value(8).toString());
    placeEdit->setText(query.value(7).toString());
    dateEdit->setDate(query.value(9).toDate());
    ageSpin->setValue(query.value(10).toInt());
    priceSpin->setValue(query.value(11).toInt());
    noteEdit->insertPlainText(query.value(13).toString());
    // now initiate the originTreeBox
    int oType=query.value(6).toInt();
    msg.setNum(oType);
    msg=" oType="+ msg;
    qWarning() << msg;
    if (oType== kOLayering || oType==kOCutting || oType== kODerivation ) {
      //derivation, cutting or air layering
      originTreeLabel->setEnabled(true);
      originTreeBox->setEnabled(true);
      m_CanHaveOriginTree=true;
      int otId=query.value(12).toInt();
      qWarning("ot name");
      msg.setNum(otId);
      qWarning() << msg;
      OTUtils::getTreeName(otId, msg);
      qWarning() << msg;
      index=originTreeBox->findData( QVariant( otId ) );
      originTreeBox-> setCurrentIndex( index );
    }
    //set picture
    m_DefaultPic=query.value( 15 ).toInt();
    m_ShowPic=OTUtils::getLastTreePic(m_TreeId, msg);
    if(m_ShowPic) {
      msg=OTUtils::imDir+"/"+msg;
      QPixmap thu(msg);
      treePic->setPixmap(thu);
    }
    // disable choose button if no picture or only one avail
    QString sql;
    QSqlQuery q;
    sql.setNum(m_TreeId);
    sql="SELECT COUNT(*) AS nb FROM ttd_photos WHERE kind=1 and refId='"+sql+"'";
    if ( q.exec(sql)) {
      q.next();
      int nb=q.value(0).toInt();
      choosePicture->setEnabled(nb >= 1);
      if(m_Mode == EditTree) {
	connect( treePic, SIGNAL( contextMenuRequested( const QPoint & ) ),
		 this, SLOT( picContextMenuSlot( const QPoint & ) ) );
	connect( treePic, SIGNAL( doubleClickRequested( const QPoint & ) ),
		 this, SLOT( choosePicSlot( ) ) );
      }
    }
  }

}

void OTNewTreeDlg::disableEditing() {
  nameEdit->setEnabled(false);
  ageSpin->setEnabled(false);
  priceSpin->setEnabled(false);
  treeType->setEnabled(false);
  originTreeLabel->setEnabled(false);
  originTreeBox->setEnabled(false);
  originBox->setEnabled(false);
  saleEdit->setEnabled(false);
  placeEdit->setEnabled(false);
  speciesBox->setEnabled(false);
  styleBox->setEnabled(false);
  numberSpin->setEnabled(false);
  noteEdit->setEnabled(false);
  dateEdit->setEnabled(false);
}

void  OTNewTreeDlg::choosePicSlot() {
  OTChooseDefaultPic myDlg(m_TreeId,this);
  if (myDlg.execAndProceed()) {
    m_PicModified=true;
    m_ShowPic=myDlg.m_ShowPic;
    m_DefaultPic=myDlg.m_RefPic;
    QString msg;
    msg.setNum(  myDlg.m_ShowPic );
    qWarning() << " show pic "+msg;
    msg.setNum( myDlg.m_RefPic );
    qWarning() << " default pic "+msg;
    setShowPic(myDlg.m_ShowPic);
  }
}

void OTNewTreeDlg::picContextMenuSlot( const QPoint &globalPos ) {
  //    QPopupMenu menu( this );
  // #if defined(Q_OS_MACX)
  //     menu.insertItem( tr("Reveal in Finder"), this, SLOT(revealPicInFinderSlot()) );
  //     menu.insertItem( tr("Open with Finder"), this, SLOT(openPicWithFinderSlot()) );
  //     menu.insertSeparator();
  // #endif
  //     // insert the pic icons in the popup menu
  //     int itemId,itemIdxAt0 = 0;
  //     QSqlQuery q;
  //     QString sql,msg;
  //     sql.setNum(m_TreeId);
  //     sql="SELECT photoId,title,file_name FROM ttd_photos WHERE kind='1' AND refId='"+sql+"'";
  //     q.exec(sql);
  //     for(int i=menu.count(); q.next(); i++) {
  //         itemId = q.value(0).toInt();
  //         msg = q.value(2).toString();
  //         msg=OTUtils::thumbDir+"thu_"+msg;
  //         QImage thu(msg);
  // //		menu.insertItem( QPixmap(thu.smoothScale(QSize(64,64), QImage::ScaleMin)), itemId);
  //         menu.insertItem( QIconSet(thu.smoothScale(QSize(32,32), QImage::ScaleMin)), q.value(1).toString(), itemId);
  //         if(itemId == m_DefaultPic) {
  //             itemIdxAt0 = i;
  //             menu.setItemChecked(itemId, TRUE);
  //         }
  //     }
  //     menu.setMouseTracking( TRUE );
  //     itemId = menu.exec( globalPos, itemIdxAt0 );
  //     if(itemId > 0)
  //         setRefPic(itemId);
}

void OTNewTreeDlg::setShowPic(int photoId) {
  QSqlQuery q;
  QString sql;
  QString path;
  sql.setNum( photoId );
  sql="SELECT file_name FROM ttd_photos WHERE photoId='"+sql+"'";
  if ( q.exec(sql)) {
    q.next();
    path=OTUtils::imDir+"/"+q.value(0).toString();
    qWarning() << path;

  }
  QPixmap pix( path );
  treePic->setPixmap(pix );
}



void OTNewTreeDlg::revealPicInFinderSlot( ) {
#if defined(Q_OS_MACX)
  OTUtils::revealPicInFinder(m_DefaultPic);
#endif
}

void OTNewTreeDlg::openPicWithFinderSlot( ) {
#if defined(Q_OS_MACX)
  OTUtils::openPicWithFinder(m_DefaultPic);
#endif
}

int OTNewTreeDlg::execAndProceed() {
  int result = exec();
  if(result == QDialog::Accepted) {
    QSqlQuery query,q;
    QString name, species, number, style, status, okind, olocation, ovendor,
      odate, oage, oprice, otree, notes, treeId, sql, refpic;
    int cont=0;
    treeId.setNum(m_TreeId);
    if(m_Mode != DeleteTree) {
      name=nameEdit->text();
      OTUtils::cleanString(name);
      species.setNum(speciesBox->itemData( speciesBox->currentIndex() ).toInt());
      number.setNum(numberSpin->value());
      int tmp=styleBox->itemData( styleBox->currentIndex()).toInt() ;
      if ( tmp==-1 ) {
	//style not choosen : set it to "undefined"
	tmp=1;
      }

      style.setNum(tmp );
      tmp=treeType->currentIndex();
      if ( tmp==-1 ) {
	//status not choosen set it "plant"
	tmp=0;
      }
      status.setNum(tmp+2);
      tmp= (originBox->itemData( originBox->currentIndex()) ).toInt();
      if ( tmp==-1 ) {
	//origin not choosen set it to "gift"
	tmp=2;
      }

      okind.setNum( tmp );
      olocation=placeEdit->text();
      OTUtils::cleanString(olocation);
      ovendor=saleEdit->text();
      OTUtils::cleanString(ovendor);
      odate =dateEdit->date().toString(Qt::ISODate);
      oage.setNum(ageSpin->value());
      oprice.setNum(priceSpin->value());
      otree.setNum(originTreeBox->itemData( originTreeBox->currentIndex()).toInt() );
      // if otree=-1 the value should be set to null in the db ie "";
      if (otree=="-1") {
	otree="";
      }
      notes=noteEdit->toPlainText();
      OTUtils::cleanString(notes);
      if (m_DefaultPic>0) {
	// a pic has been defined
	refpic.setNum(m_DefaultPic);
      }
    }

    switch(m_Mode) {
    case NewTree: {
      //slite and mySql have slightly different ways of using autoincrement so let
      //use something common to both
      sql="SELECT (MAX(treeId)+1) FROM ttd_trees";
      if ( query.exec( sql ) ) {
	query.next();
	// set the new treeId in the query string
	int newId= query.value( 0 ).toInt();
	//sometimes weird things may appear when id=0 because
	// at the same time this NULL
	if ( newId<1 ) {
	  newId=1;
	}

	QString id;
	id.setNum(newId );
	qWarning() << id;
	sql="INSERT INTO ttd_trees (treeId, userId,name,species,number,style,";
	//sql= "INSERT INTO ttd_trees (userId,name,species,number,style,";
	sql+="origin_kind,origin_location,origin_vendor,origin_date,";
	sql+="origin_age,origin_price,origin_tree,notes,status,refpic)";
	sql+=" VALUES ("+id ;
	sql+=",0,'"+name+"','"+species+"','"+number+"'";
	sql+=",'"+style+"','"+okind+"','"+olocation+"','"+ovendor+"',";
	sql+="'"+odate+"','"+oage+"','"+oprice+"','"+otree+"','"+notes+"','"+status+"','NULL')";
	qWarning() << "new tree "+sql;
	if (query.exec(sql)) {
	  OTUtils::setLastCommit();
	  OTAddTreeEvent* e =new OTAddTreeEvent(newId);
	  QCoreApplication::postEvent(OTUtils::getMainWindow(),e);

	  if (okind.toInt()== kODerivation) {
	    int treeNum=OTUtils::getTreeNum(originTreeBox->itemData( originTreeBox->currentIndex() ).toInt() );
	    treeNum-=numberSpin->value();
	    sql.setNum(treeNum);
	    sql="UPDATE `ttd_trees` SET number='"+sql+"' WHERE treeId='"+otree+"'";
	    //qWarning(sql);
	    if(!q.exec(sql)){
	      qWarning("update of origin tree failed");
	    } else {
	      OTUtils::setLastCommit();
	      // post update event for the origin tree
	      OTBasicDataTreeEvent* uE= new OTBasicDataTreeEvent(treeNum);
	      QCoreApplication::postEvent(OTUtils::getMainWindow(),uE);
	    }
	  }
	}
      } else {
	qWarning( "select ttd_tree max+1 failed" );
      }
    }
      break;
    case EditTree:{
      sql="UPDATE ttd_trees SET name='"+name+"',species='"+species;
      sql+="',number='"+number+"',style='"+style+"',origin_kind='"+okind+"',";
      sql+="origin_location='"+olocation+"',origin_date='"+odate+"',origin_age='";
      sql+=oage+"',origin_price='"+oprice+"',origin_tree='"+otree+"',";
      sql+="origin_vendor='"+ovendor+"', notes='"+notes+"',status='"+status+"'";
      if (m_DefaultPic>0) {
	// a pic has been defined
	sql+=",refpic='"+refpic+"'";
      } else {
	sql+=", refpic='NULL'";
      }
      sql+=" WHERE treeId='"+treeId+"'";
      qWarning() << sql;
      if (query.exec(sql)){
	OTUtils::setLastCommit();
	//post update event for the tree
	OTBasicDataTreeEvent* uE= new OTBasicDataTreeEvent(treeId.toInt());
	QCoreApplication::postEvent(OTUtils::getMainWindow(),uE);
	if (m_PicModified){
	  //default pic of the tree has been modified
	  OTUtils::getMainWindow()->potViewUpdateAfterPicUpdate(m_TreeId);
	}
      } else {
	qWarning("updating tree failed");
      }
    }
      break;
    case DeleteTree: {
      cont=QMessageBox::warning(this,tr("Confirmation"),
				tr("Really delete this tree from the collection?"),
				QMessageBox::Yes,
				QMessageBox::No);
      if (cont==QMessageBox::Yes) {
	OTDeleteTreeEvent* event = new OTDeleteTreeEvent(m_TreeId);
	QString tt;
	tt.setNum(m_TreeId);
	qWarning() << "m_TreeId " +tt;

	qWarning() << "deleting tree id "+treeId;
	//load the event with the event to be deleteed
	sql="SELECT eventId FROM ttd_events WHERE treeId='"+treeId+"'";
	if (query.exec(sql)){
	  while (query.next()){
	    event->addEventId(query.value(0).toInt());
	  }
	} else {
	  qWarning("cant  select event to be deleted");
	}
	// delete the events
	sql="DELETE FROM ttd_events WHERE treeId='"+treeId+"'";
	//qWarning(sql);
	if (!query.exec(sql)) {
	  qWarning("pb when deleting the treeEvents");
	}
	//load the event with the pics id
	sql="SELECT photoId FROM ttd_photos WHERE refId='"+treeId+"' AND kind='1'";
	if (query.exec(sql)){
	  while(query.next()){
	    event->addPicId(query.value(0).toInt());
	  }
	} else {
	  qWarning("cant  select pics to be deleted");
	  qWarning() << "query " +sql;
	}
	sql="DELETE FROM ttd_photos WHERE refId='"+treeId+"' AND kind='1'";
	//qWarning(sql);
	if (!query.exec(sql)) {
	  qWarning("pb when deleting the photos");
	}
	sql="DELETE FROM ttd_trees WHERE treeId='"+treeId+"'";
	//qWarning(sql);
	if (!query.exec(sql)) {
	  qWarning("pb when deleting the tree");
	}
	QCoreApplication::postEvent(OTUtils::getMainWindow(),event);
	qWarning("delete event posted");
      } else
	result = QDialog::Rejected;
    }
      break;
    case SearchTree:
      // TO DO
      break;
    }
  }
  return result;
}

void OTNewTreeDlg::checkTypeSlot()
{
  int type=treeType->currentIndex()+2;
  if ( type==5 ) {// 5 =kusamono
    int index=styleBox->findData ( QVariant( 1 ) );
    styleBox->setCurrentIndex( index ) ;
    styleBox->setEnabled( false );
  } else {
    styleBox->setEnabled( true );
  }
}
