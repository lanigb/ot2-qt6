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

#include "oticwizardpage2.h"
#include "otapplication.h"
#include "otexceptions.h"

OTICWizardPage2::OTICWizardPage2(QWidget *parent)
  : QWizardPage(parent)
{
  setMaximumWidth(600);
  setTitle(tr("Progress..."));
  QVBoxLayout* vbl = new QVBoxLayout;
  m_Messages=new QLabel;
  m_Messages->setWordWrap(true);
  vbl->addWidget(m_Messages);
  m_Bar = new QProgressBar;
  vbl->addWidget(m_Bar);
  m_Bar->setMinimum(0);
  vbl->setAlignment(Qt::AlignHCenter);
  setLayout(vbl);
  m_Cancel=false;
  m_State=kStarting;
  
  emit completeChanged();
}


OTICWizardPage2::~OTICWizardPage2()
{
}



TWizPageState OTICWizardPage2::getState()
{
  return m_State;
}

void OTICWizardPage2::stop()
{
  m_Cancel = true;
}

void  OTICWizardPage2::initializePage ()
{

  m_State=kRunning;
  emit completeChanged();
  m_MovedFile.clear();
  m_MovedDir.clear();
  m_RemoveFileList.clear();
  m_RemoveDirList.clear();
  setTitle(tr("Progress..."));
  m_Bar->show();
  OTIDummyEvent* e =new OTIDummyEvent();
  QCoreApplication::postEvent(this,e);
}
/** clean and delete any file or folder created by the wizard*/
void OTICWizardPage2::rollBack()
{
  for (int i =0; i<m_RemoveFileList.size();i++){
    // don't check whether the file could actually be deleted
    // to avoid being trap in a never ending stack of 
    //exceptions
    (void)QFile::remove(m_RemoveFileList[i]);
    qWarning() << "deleting "+ m_RemoveFileList[i];
  }
  //reverse order because a non empty dir can't be removed
  for (int i=m_RemoveDirList.size()-1; i>=0;i--){
    //QDir dir(m_DirList[i]);
    (void)QDir().rmdir(m_RemoveDirList[i]);

    qWarning() << "deleting "+ m_RemoveDirList[i];
  }
  for (int i=0; i<m_MovedFile.size();i++){
    QFile::rename(m_MovedFile[i].m_NewName,m_MovedFile[i].m_OldName);
  }
  QDir dir;
  for (int i=0; i<m_MovedDir.size();i++){
    dir.rename(m_MovedDir[i].m_NewName,m_MovedDir[i].m_OldName);
  }
 
  m_State=kStarting;

}
/** return true if every piece of the collection is in the same folder*/
bool OTICWizardPage2:: allInOneFolder(){
  bool result=true;
  QDir sDir1, sDir2, upDir1, upDir2;
  sDir1=QDir(OTUtils::imDir);
  sDir2=QDir(OTUtils::thumbDir);
  result=result && (sDir2.cdUp() && sDir1.cdUp());
  result=result &&(sDir1.path()==sDir2.path());
  if (OTUtils::usePicIncDir){
    sDir2=QDir(OTUtils::picIncDir);
    result= result && sDir2.cdUp();
    result=result &&(sDir1.path()==sDir2.path());
  }
  if(OTUtils::usePicOutDir){
    sDir2=QDir(OTUtils::picOutDir);
    result= result && sDir2.cdUp();
    result=result &&(sDir1.path()==sDir2.path());
  }
  // check db path
  QFileInfo db(OTUtils::dbPath);
  sDir2= db.dir();
  result= result&& (sDir1.path()==sDir2.path());
  return result;
}



void OTICWizardPage2::customEvent(QEvent* e)
{
  QDir dir(field("path").toString());
  OTApplication* app =dynamic_cast<OTApplication*>( QApplication::instance() );
  QSqlDatabase db=app->getDefaultDbConnexion();
  try {
    db.close();
    backupCollection();
    copyCollection();
    m_State=kFinished;
    
    emit completeChanged();
    m_Messages->setText(tr("Import completed. Click on the finish button to go back to the program."));

  }
  catch(userCancel){
    setTitle(tr("Importation of the collection stopped by user."));
    m_Messages->setText(tr("Push the previous button to choose another location or the cancel button to abort importation."));
    //m_Bar->hide();
    rollBack();
    m_State=kStarting;
    m_Cancel=false;
  }
  catch(fileException){
    QString msg=tr("At least one file could not be copied. The importation failed and OT2 will now try to restore the previous state. ");
    (void)QMessageBox::warning(this,tr("Disk error"),msg);
    rollBack();
  }
  catch(OTIncompatibleDb){
    QString msg=tr("OT2 doesn't currently support importation to a mysql database.");
    (void)QMessageBox::warning(this,tr("Database not fully supported"),msg);
  }
  OTApplication* ot=dynamic_cast<OTApplication*>( QApplication::instance() );
  ot->openDefaultDatabase();
  
}

/** save collection dir s*/
void  OTICWizardPage2::backupCollection(){

  m_AllInOne=allInOneFolder();
  if (m_AllInOne){
    QFileInfo dbFile(OTUtils::dbPath);
    backupFolder(dbFile.dir().path());
  } 
  else {
    // must save each folder
    QFileInfo info(OTUtils::imDir);
    backupFolder(info.path());
    info=QFileInfo(OTUtils::thumbDir);
    backupFolder(info.path());
    if (OTUtils::usePicOutDir){
      info= QFileInfo(OTUtils::picOutDir);
      backupFolder(info.path());
    }
    if (OTUtils::usePicIncDir){
      info= QFileInfo(OTUtils::picIncDir);
      backupFolder(info.path());
    }
    backupFile(OTUtils::dbPath);
  }
      
}
   



/** backup folder */
void OTICWizardPage2::backupFolder(QString path)
{
  QFileInfo start(path);
  QDir myDir =start.dir();
  QString s=start.fileName();
  QString msg;
  // if (!myDir.cdUp()){
//     throw fileException();
//   } 
  
  int i=0;
  bool done=false;
  msg=myDir.path();
  qWarning() << "dir up folder "+ msg;
  QString newDirName= s+"-"+QDateTime::currentDateTime().toString();
  //try ten times to rename the collection folder
  while( i<10 && !done){
    if (myDir.rename(s,newDirName)){
      done=true;
      qWarning(" directory renamed ");
      sMovedFile mF;
      mF.m_OldName=myDir.path()+"/"+s;
      mF.m_NewName=myDir.path()+"/"+newDirName;
      m_MovedDir.append(mF);
    } else {
      newDirName= s+"-"+QDateTime::currentDateTime().toString();
    }
    i++;
  }
  if (i>9){
    //copy failed
    qWarning(" failed in backup folder");
    throw fileException();
  }
}

/** backup file -tries 10 times to save it before throwing and exception*/
void OTICWizardPage2::backupFile(QString path){   
  int i=0;
  bool done=false;
  QString newFileName= path+"-"+QDateTime::currentDateTime().toString();
  //try ten times to rename the file
  while( i<10 && !done){
    if (QFile::copy(path,newFileName)){
      done=true;
      sMovedFile mF;
      mF.m_OldName=path;
      mF.m_NewName=newFileName;
      m_MovedFile.append(mF);
    } else {
      newFileName= path+"-"+QDateTime::currentDateTime().toString();
    }
    i++;
  }
  if (i>9){
    //copy failed
    qWarning("failed in backup file");
    throw fileException();
  }
}

/** copy without recursion the content of a folder*/
void OTICWizardPage2::copyFolderContent(QString sourceDir,QString destDir,QString msg){
  qWarning() << "copyFolderContent " +sourceDir;
  qWarning() << "to "+ destDir;
  m_Messages->setText(msg);
  QFileInfo item;
  QDir destFolder(destDir);
  if (! destFolder.mkpath(destDir)){
    qWarning("failed in copyFolderContent");
    throw fileException();
  } else {
    m_RemoveDirList.append(destDir);
  }
  QDir sourceFolder(sourceDir);
  QFileInfoList sourceList= sourceFolder.entryInfoList(QDir::NoDotAndDotDot | QDir::AllEntries|QDir::Files|QDir::NoSymLinks); 
  qWarning() << "source folder "+sourceFolder.path();
  m_Bar->setMaximum(sourceList.size()-1);
  QString wa;
  for (int i=0; i <sourceList.size(); i++){
    m_Bar->setValue(i);
    qApp->processEvents();
    m_Bar->setValue(i); 
    item=sourceList[i];
    qWarning() << " orig file " +item.filePath();
    if (! QFile::copy(item.filePath(),destDir+"/"+item.fileName())){
      qWarning("copy failed");
      qWarning() << " dest file "+QString(destDir+"/"+item.fileName());
      throw fileException();
    } else {
      m_RemoveFileList.append(destDir+item.fileName());
    }
    if(m_Cancel){
      throw userCancel();
    }
    
  }
}

/** create folders and copy their content and copy the DB*/
void OTICWizardPage2::copyCollection(){ 
  QString siteRoot =field("path").toString();
  QFileInfo dbFile(OTUtils::dbPath);
  QString dbName= dbFile.fileName();
  QString newDb=siteRoot+dbName;
  qWarning() << "import site root "+siteRoot;
  //creates a folder for the collection if everything is in the
  //same folder
  if (m_AllInOne){
    QFileInfo dbInfo(OTUtils::dbPath);
    QDir dbDir=dbInfo.dir();
    if (! dbDir.mkpath(dbDir.path())){
      qWarning("collection folder creation failed");
      qWarning() << " collection folder : "+dbDir.path();
      throw fileException();
    }
  }
  if (!QFile::copy(newDb,OTUtils::dbPath)){
    qWarning("failed in copying db");
    throw fileException();
  }
  QDir dir(OTUtils::thumbDir);
  QString dirPath=siteRoot+dir.dirName();
  copyFolderContent(dirPath,OTUtils::thumbDir,tr("Copying thumbnail folder..."));
  dir.setPath(OTUtils::imDir);
  dirPath=siteRoot+dir.dirName();
  dir.setPath(dirPath);
  copyFolderContent(dirPath,OTUtils::imDir,tr("Copying Image folder..."));
  if (OTUtils::usePicIncDir){
    dir.setPath(OTUtils::picIncDir);
    dirPath=siteRoot+dir.dirName();
    copyFolderContent(dirPath,OTUtils::picIncDir,tr("Copying incoming picture folder..."));
    }
    if (OTUtils::usePicOutDir){
    dir.setPath(OTUtils::picOutDir);
    dirPath=siteRoot+dir.dirName();
    copyFolderContent(dirPath,OTUtils::picOutDir,tr("Copying original picture folder..."));
  }

}
bool OTICWizardPage2::isComplete()const
{
  bool result=false;
  if (m_State==kFinished){
    result=true;
  }
  return result;
}
