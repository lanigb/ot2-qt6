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
#include <QSqlDatabase>
#include <QString>
#include <QSqlQuery>
#include <QCoreApplication>
#include <QProgressDialog>
#include <QDir>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QVariant>
#include <QAbstractButton>
#include <QSettings>
#include <QFileInfo>
#include <QDir>

#include "oticwizardpage1.h"
#include "otapplication.h"
#include "otutils.h"


OTICWizardPage1::OTICWizardPage1(QWidget *parent)
 : QWizardPage(parent)
{
setTitle(tr("Importing the collection from removable media"));
  setMaximumWidth(600);
  QString s=tr("This assistant will help you to import back into the main repository of  your collection. Remember that if you have committed changes in the main repository between the export and now, these changes will be lost. In case you make an error, OT2 will create a back up folder.");
  QLabel* label=new QLabel(s);
  label->setWordWrap(true);
  QVBoxLayout* vbl =new QVBoxLayout;
  vbl->addWidget(label);
  QHBoxLayout* hbl= new QHBoxLayout;
  hbl = new QHBoxLayout;
  label = new QLabel(tr("location : "));
  hbl->addWidget(label);
  pathEdit = new QLineEdit;
  pathEdit->setReadOnly(true);
  hbl->addWidget(pathEdit);
  QPushButton* p= new QPushButton(tr("Choose"));
  connect(p,SIGNAL(clicked()),this,SLOT(chooseLocationSlot()));
  hbl->addWidget(p);
  vbl->addLayout(hbl);
  setLayout(vbl);
  registerField("path*", pathEdit);
}


OTICWizardPage1::~OTICWizardPage1()
{
}


void OTICWizardPage1::chooseLocationSlot()
{
  QString s=QFileDialog::getExistingDirectory(this, tr("Choose Directory"),
					      "",
					      QFileDialog::ShowDirsOnly);
  pathEdit->setText(s);
}


bool OTICWizardPage1::validatePage()
{ //first check that the db is a sqlite db
  QString msg;
  bool result=true;
  TDbType type=OTUtils::dbType;
  if (type !=kSqlite){
    qWarning("Can't export mySql database");
    QString msg=tr("OT2 doesn't currently support importation to a mysql database.");
    (void)QMessageBox::warning(this,tr("Database not fully supported"),msg);
    result=false;

    // stops here
    return result;
  }
  //next check whether database name, folder name are the same in the 
  //collection repository and in the import folder
  QString siteRoot =field("path").toString();
  QFileInfo dbFile(OTUtils::dbPath);
  QString dbName= dbFile.fileName();
  QString newDb=siteRoot+"/"+dbName;
  qWarning() << "import site root "+siteRoot;
  dbFile.setFile(newDb);
  if (!dbFile.exists()){
    result=false;
  }
  QDir dir(OTUtils::thumbDir);
  QString dirPath=siteRoot+"/"+dir.dirName();
  dir.setPath(dirPath);
  qWarning() << " import dir path "+ dirPath;
  if (!dir.exists()){
    result=false;
  }
  dir.setPath(OTUtils::imDir);
  dirPath=siteRoot+"/"+dir.dirName();
  dir.setPath(dirPath);
  qWarning() << " import dir path "+ dirPath;
  if (!dir.exists()){
    result=false;
  }
  dir.setPath(OTUtils::picIncDir);
  dirPath=siteRoot+"/"+dir.dirName();
  dir.setPath(dirPath);
  qWarning() << " import dir path "+ dirPath;
  if (!dir.exists() && OTUtils::usePicIncDir){
    result=false;
  }
  dir.setPath(OTUtils::picOutDir);
  dirPath=siteRoot+"/"+dir.dirName();
  dir.setPath(dirPath);
  qWarning() << " import dir path "+ dirPath;
  if (!dir.exists() && OTUtils::usePicOutDir){
    result=false;
  }
  if (!result){
    msg=tr("Some files or folders are missing or have a different name from those you use currently. Please choose a valid folder to import your collection from.");
    (void)QMessageBox::warning(this, tr("Unvalid folder"),msg);
    return result;
  }
  ///checks for date
  QSettings settings(siteRoot+"/ot2.ini", QSettings::IniFormat);
  settings.beginGroup("/dbParam");
  QDateTime expT=settings.value("/exportedDate").toDateTime();
  if (expT.isNull()){
    qWarning("exported date is null");
    result=false;
  }else {
    if (OTUtils::lastCommitted>expT){
      qWarning("last committed to recent");
      result=false;
    }
  }
  if (! result){
    msg=tr("OT2 can't check the export date of the collection or you have made some changes in the main repository since the export. If you proceed with the import now, all modifications done in the main repository will be lost. Really proceed ? ");
    QString title=tr("Collection modified since export");
  int r=  QMessageBox::warning(this,title,msg,QMessageBox::Ok,QMessageBox::Cancel);
    result=(r == QMessageBox::Ok);
  }
  return result;
}
