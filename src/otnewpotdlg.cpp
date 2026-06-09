/***************************************************************************
                          otnewpotdlg.cpp  -  description
                             -------------------
    begin                : dim nov 16 2003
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
#include <QDateTimeEdit>
#include <QDateTime>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QSpinBox>
#include <QCheckBox>
#include <QTextEdit>
#include <QSqlQuery>
#include <QCoreApplication>
#include <QEvent>
#include <QCompleter>
#include <QStringList>

#include "otnewpotdlg.h"
#include "otutils.h"
#include "otpixlabelnodistort.h"
#include "otapplication.h"
#include "otpothevent.h"
#include "otmainwindow.h"


OTNewPotDlg::OTNewPotDlg(QWidget *parent):  QDialog( parent) {
  setupUi( this );
  m_PotId=0;
  if ( OTUtils::lang=="french" ) {
    dateEdit->setDisplayFormat("dd-MM-yyyy");
  }
  dateEdit->setDate( QDate::currentDate() );

  setupPicLabel();
  m_PicLabel->setText(tr("No picture yet."));
  // m_PicLabel->setScaledContents(true);
  //     m_PicLabel->setAlignment( int( QLabel::AlignCenter ) );
  OTUtils::insertShapeChoice(shapeBox);

  //connections
  connect( shapeBox, SIGNAL( activated(int) ), this, SLOT(canAcceptSlot()));
  connect( buttonCancel, SIGNAL( clicked() ), this, SLOT( reject() ) );
  connect( buttonOk, SIGNAL( clicked() ), this, SLOT( accept() ) );
  connect( nameEdit, SIGNAL( textChanged(const QString&) ), this, SLOT( canAcceptSlot() ) );
  canAcceptSlot();
}

OTNewPotDlg::OTNewPotDlg(int potId, QWidget *parent): QDialog(parent ) {
  setupUi( this );
  m_PotId=potId;
  QSqlQuery q;
  QString sql;
  sql.setNum(potId);
  OTUtils::insertShapeChoice(shapeBox);
  if ( OTUtils::lang=="french" ) {
    dateEdit->setDisplayFormat("dd-MM-yyyy");
  }

  setupPicLabel();
  //dateEdit->setDate( QDate::currentDate() );
  m_PicLabel->setText(tr("No picture yet."));
  // m_PicLabel->setScaledContents(true);
  // 	m_PicLabel->setAlignment( int( QLabel::AlignCenter ) );

  sql="SELECT * FROM ttd_pots WHERE potId='"+sql+"'";
  //qWarning(sql);
  if (q.exec(sql)) {
    q.next();
    depthBox->setValue(q.value(5).toInt());
    checkBox->setChecked(q.value(8).toBool());
    volumeBox->setValue(q.value(6).toInt());
    lengthBox->setValue(q.value(3).toInt());
    nameEdit->setText(q.value(2).toString());
    widthBox->setValue(q.value(4).toInt());
    colorEdit->setText(q.value(9).toString());
    priceBox->setValue(q.value(10).toInt());
    originEdit->setText(q.value(12).toString());
    potterEdit->setText(q.value(13).toString());
    textEdit->setPlainText(q.value(14).toString());
    int shapeId=q.value(7).toInt();
    int index=shapeBox->findData( shapeId );
    shapeBox->setCurrentIndex(index);
    dateEdit->setDate(q.value(11).toDate());
  }
  qWarning( "jusqu'ici" );
  QString msg;
  OTUtils::getLastPotPic(potId, msg);
  if(msg!="") {
    msg=OTUtils::imDir+msg;
    QPixmap thu(msg);
    m_PicLabel->setPixmap(thu);
  }

  //connections
  qWarning( "dlg connexions" );
  connect( shapeBox, SIGNAL( activated(int) ), this, SLOT(canAcceptSlot()));
  connect( buttonCancel, SIGNAL( clicked() ), this, SLOT( reject() ) );
  connect( buttonOk, SIGNAL( clicked() ), this, SLOT( accept() ) );
  connect( nameEdit, SIGNAL( textChanged(const QString&) ), this, SLOT( canAcceptSlot() ) );
  canAcceptSlot();
}

OTNewPotDlg::~OTNewPotDlg(){
}

void OTNewPotDlg::canAcceptSlot() {
  bool canAccept=(!nameEdit->text().isEmpty() && dateEdit->date().isValid());
  buttonOk->setEnabled(canAccept);
}

int OTNewPotDlg::execAndProceed() {
  int result = exec();
  if(result == QDialog::Accepted) {
    qWarning( "proceed" );
    QSqlQuery q;
    QString sql;
    // the strings are not requested to make it work but make the code
    //easier to read
    QString name, length, width, depth,  volume, shapeId, glazed,
      color, price, date, origin, potter, notes, potId;

    name=nameEdit->text();
    //clean the string
    OTUtils::cleanString(name);
    length.setNum(lengthBox->value());
    width.setNum(widthBox->value());
    depth.setNum(depthBox->value());
    volume.setNum(volumeBox->value());
    shapeId.setNum(shapeBox->itemData( shapeBox->currentIndex() ).toInt());
    glazed.setNum(checkBox->isChecked());
    color=colorEdit->text();
    //clean the string
    OTUtils::cleanString(color);
    price.setNum(priceBox->value());
    date=dateEdit->date().toString(Qt::ISODate);
    origin=originEdit->text();
    //clean the string
    OTUtils::cleanString(origin);
    potter=potterEdit->text();
    //clean the string
    OTUtils::cleanString(potter);
    notes=textEdit->toPlainText();
    //clean the string
    OTUtils::cleanString(notes);

    if(m_PotId) {
      // update pot
      potId.setNum(m_PotId);
      sql="UPDATE ttd_pots SET name='"+name+"',length='"+length+"',depth='"+depth+"',";
      sql+="volume='"+volume+"',shapeId='"+shapeId+"',glazed='"+glazed+"',color='"+color+"',";
      sql+="price='"+price+"',date='"+date+"',origin='"+origin+"',potter='"+potter+"',";
      sql+="notes='"+notes+"'";
      sql+=" WHERE potId='"+potId+"'";
      qWarning() << sql;
      if(!q.exec(sql)){
	result = QDialog::Rejected;
      } else {
	OTUtils::setLastCommit();
      }
      OTUpdatePotHEvent* e= new OTUpdatePotHEvent(m_PotId);
      QCoreApplication::postEvent(OTUtils::getMainWindow(),e);
    } else {
      // new pot
      // insert the pot in the db
      sql="SELECT (MAX(potId)+1) FROM ttd_pots";
      qWarning() << "max potId" +sql;
      if ( q.exec( sql ) ) {
	q.next();
	QString potId;
	int ind=q.value( 0 ).toInt();
	if ( !ind>=1 ) {
	  ind=1;
	}
	potId.setNum(ind );

	qWarning ("sql insert" );
	qWarning() << "potId "+potId;
	sql="INSERT INTO ttd_pots (potId,name,length, width,depth,volume,shapeId,";
	sql+="glazed,color,price,date,origin,potter,notes) ";
	sql+="VALUES ("+potId+", '"+name+"', '"+length+"','"+width+"','"+depth+"','";
	sql+= volume+"','"+shapeId+"','";
	sql+=glazed+"','"+color+"','"+price+"','"+date+"','"+origin+"','";
	sql+=potter+"','"+notes+"')";
	qWarning() << sql;
	if (q.exec(sql)) {
	  OTUtils::setLastCommit();
	  OTAddPotHEvent* e= new OTAddPotHEvent(ind);
	  QCoreApplication::postEvent(OTUtils::getMainWindow(),e);
	  // now we must insert a pot event where start_date=today
	  // end date=000-00-00 and no tree
	  qWarning("creating potEvent");
	  // checks the id of the inserted pot
	  sql="SELECT potId from ttd_pots ORDER BY potId DESC LIMIT 0,1";
	  if (q.exec(sql)) {
	    q.next();
	    m_PotId=q.value(0).toInt();
	    potId.setNum(m_PotId);
	    sql="INSERT INTO ttd_potevents (potId,start_date) ";
	    sql+=" VALUES ('"+potId+"','"+date+"')";
	    //qWarning(sql);
	    if(!q.exec(sql))
	      result = QDialog::Rejected;
	  } else {
	    OTUtils::setLastCommit();
	    result = QDialog::Rejected;
	  }
	}  else {
	  result = QDialog::Rejected;
	}
      } else {

	result = QDialog::Rejected;
      }


    }

  }
  return result;
}

void OTNewPotDlg::setupPicLabel()
{
  //m_Grid=new QGridLayout( this );
  m_PicLabel= new OTPixLabelNoDistort( this);
  m_PicLabel->setMinimumWidth( 200 );
  m_PicLabel->setMaximumWidth( 400 );
  gridLayout->addWidget(m_PicLabel, 0, 1, 1, 1);
  // m_Grid->addLayout(gridLayout1, 0, 0, 12, 1 );
  //     m_Grid->addWidget( m_PicLabel, 0, 1, 12, 1 );
  //     m_Grid->addLayout( hboxLayout, 12, 0, 2, 2 );
  //     m_Grid->addLayout( hboxLayout1, 14, 0, 1, 2 );
}

void  OTNewPotDlg::initCompleters()
{
  QSqlQuery q;
  QStringList list;
  QString s;
  s="SELECT DISTINCT potter from ttd_pots";
  if (q.exec(s)){
    while (q.next()){
      list.append(q.value(0).toString());
    }
  }
  QCompleter* comp = new QCompleter(list,this);
  potterEdit->setCompleter(comp);
  list.clear();
  s="SELECT DISTINCT origin from ttd_pots";
  if (q.exec(s)){
    while (q.next()){
      list.append(q.value(0).toString());
    }
  }
  comp= new QCompleter(list,this);
  originEdit->setCompleter(comp);
  s="SELECT DISTINCT color from ttd_pots";
  if (q.exec(s)){
    while (q.next()){
      list.append(q.value(0).toString());
    }
  }
  comp= new QCompleter(list,this);
  colorEdit->setCompleter(comp);
	
}
