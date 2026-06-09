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

#include "otexportcollectionwizard.h"
#include "otecwizardpage2.h"
#include "otapplication.h"
#include "otexceptions.h"
#include "otutils.h"
#include "otmainwindow.h"
#include "otlistview.h"

OTECWizardPage2::OTECWizardPage2(QWidget *parent)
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


OTECWizardPage2::~OTECWizardPage2()
{
  
}


/** copy pictures for export to removable media*/
void  OTECWizardPage2::exportPictureForRmMedia(QString siteRoot){
  QDir dir(siteRoot ) ;
  QString msg;
  QStringList thuList, picList;
  qWarning( "pictures " );

  // first create the folders
  QString thumbDir,  imDir, picInDir,picOutDir;
  thumbDir= siteRoot+"/"+QDir(OTUtils::thumbDir).dirName();
  qWarning() << "thumbdir "+thumbDir;
  m_DirList.append(thumbDir);
  imDir=siteRoot+"/"+QDir(OTUtils::imDir).dirName();
  m_DirList.append(imDir);
  picInDir=siteRoot+"/"+QDir(OTUtils::picIncDir).dirName();
  m_DirList.append(picInDir);
  picOutDir=siteRoot+"/"+QDir(OTUtils::picOutDir).dirName();
  m_DirList.append(picOutDir);
  if (! dir.mkpath(thumbDir )&& !thumbDir.isEmpty() ) {
    qWarning("failed in thumdir");
    throw fileException();
  }
  if (! dir.mkpath(imDir) && !imDir.isEmpty()  ) {
    qWarning("failed in thumdir");
    throw fileException();
  }
  if (! dir.mkpath(picInDir )&& !picInDir.isEmpty() ) {
    qWarning("failed in thumdir");
    throw fileException();
  }
  if (! dir.mkpath(picOutDir)&& !picInDir.isEmpty() ) {
    qWarning("failed in thumdir");
    throw fileException();
  }
  // copy the files inside every folder
  copyFolderContent(OTUtils::imDir,siteRoot, tr("Copying image folder..."));
  copyFolderContent(OTUtils::thumbDir,siteRoot, tr("Copying image thumbnail folder..."));
  copyFolderContent(OTUtils::picIncDir,siteRoot, tr("Copying incoming picture folder..."));
  copyFolderContent(OTUtils::picOutDir,siteRoot, tr("Copying original picture folder..."));
  //finished
}

/**copy the db to the new site if the back end is sqlite*/
void OTECWizardPage2::exportDbForRmMedia(QString siteRoot){
  TDbType type=OTUtils::dbType;
  if (type !=kSqlite){
    qWarning("Can't export mySql database");
    throw OTIncompatibleDb();
  }
   
  OTApplication* app =dynamic_cast<OTApplication*>( QApplication::instance() );
  QSqlDatabase db=app->getDefaultDbConnexion();
  db.close();
  QFileInfo dbFile(OTUtils::dbPath);
  QString dbName= dbFile.fileName();
  QString newDb=siteRoot+"/"+dbName;
  qWarning() << " new Db "+ newDb;
  if (!QFile::copy(OTUtils::dbPath,newDb)){
    qWarning() << " dbpath "+ OTUtils::dbPath;
    throw fileException();
  } else {
    m_FileList.append(newDb);
  }
  db.open();

}

/** create a new pref file*/
void OTECWizardPage2::exportIniFileForRmMedia(QString siteRoot){
  QSettings settings(siteRoot+"/ot2.ini", QSettings::IniFormat);//(QSettings::IniFormat,QSettings::UserScope,"test.com","ot2");
 
  qWarning() << "settings loc "+settings.fileName();

  settings.beginGroup("/ot2");

  settings.beginGroup("/softInit");
  settings.setValue("/dbConnected",OTUtils::dbConnected);
  settings.setValue("/pathprefs",OTUtils::pathPrefs);
  settings.setValue("/helpprefs",OTUtils::helpApps);
  settings.endGroup();//misc prefs

  settings.beginGroup("versions");
  settings.setValue("/prefVersion",1);
  settings.setValue("/dBVersion",1);
  settings.endGroup(); // versions

  settings.beginGroup("/dbParam");
  settings.setValue("/dbType", OTUtils::dbType);
  //
  QFileInfo info(OTUtils::dbPath);
  settings.setValue("/dbPath", info.fileName());
  settings.setValue("/dbName", OTUtils::dbName);
  settings.setValue("/userName",OTUtils::userName );
  settings.setValue("/hostName", OTUtils::hostName);
  settings.setValue("/password", OTUtils::password);
  settings.setValue("/lastCommitted",OTUtils::lastCommitted);
  settings.setValue("/exportedDate",QDateTime::currentDateTime());
  settings.endGroup();	// DbParam

  settings.beginGroup("/lang");
  settings.setValue("/choosenLang", OTUtils::choosenLang );
  //     settings.setValue("/styleLang", OTUtils::styleLang );
  settings.endGroup();	// lang
  QDir dir;
  settings.beginGroup("/path");
  dir.setPath(OTUtils::imDir);
  settings.setValue("/imDir", dir.dirName()+"/");
  dir.setPath(OTUtils::thumbDir);
  settings.setValue("/thumbDir", dir.dirName() +"/");
  dir.setPath(OTUtils::picIncDir);
  settings.setValue("/picIncDir", dir.dirName() +"/");
  dir.setPath(OTUtils::picOutDir);
  settings.setValue("/picOutDir",dir.dirName() +"/");
  settings.setValue("/usePicIncDir",OTUtils::usePicIncDir);
  settings.setValue("/usePicOutDir",OTUtils::usePicOutDir);
  settings.endGroup();	// path

  // tree view prefs
  settings.beginGroup("/treeView");
  settings.setValue("/treeNum", OTUtils::getMainWindow()->m_TreeView->num());
  settings.setValue("/treeSort",OTUtils::getMainWindow()->m_TreeView->sort() );
  settings.setValue("/treeType",OTUtils::getMainWindow()->m_TreeView->type());
  settings.setValue("/treeStart",OTUtils::getMainWindow()->m_TreeView->start());
  settings.setValue("/treeAsc",OTUtils::getMainWindow()->m_TreeView->asc());
  settings.endGroup();	// treeView

  //event view prefs
  settings.beginGroup("/eventView");
  settings.setValue("/eventNum", OTUtils::getMainWindow()->m_EventView->num());
  settings.setValue("/eventSort",OTUtils::getMainWindow()->m_EventView->sort());
  settings.setValue("/eventType",OTUtils::getMainWindow()->m_EventView->type());
  settings.setValue("/eventStart",OTUtils::getMainWindow()->m_EventView->start());
  settings.setValue("/eventAsc",OTUtils::getMainWindow()->m_EventView->asc());
  settings.setValue("/eventKind",OTUtils::getMainWindow()->m_EventView->eventKind());
  settings.endGroup();	// eventView

  //pic view prefs
  settings.beginGroup("/picView");
  settings.setValue("/picNum", OTUtils::getMainWindow()->m_PicView->num());
  settings.setValue("/picSort",OTUtils::getMainWindow()->m_PicView->sort());
  settings.setValue("/picType",OTUtils::getMainWindow()->m_PicView->type());
  settings.setValue("/picStart",OTUtils::getMainWindow()->m_PicView->start());
  settings.setValue("/picAsc",OTUtils::getMainWindow()->m_PicView->asc());
  settings.endGroup();	// picView

  //pot view prefs
  settings.beginGroup("/potView");
  settings.setValue("/potNum", OTUtils::getMainWindow()->m_PotView->num());
  settings.setValue("/potSort",OTUtils::getMainWindow()->m_PotView->sort( ) );
  settings.setValue("/potType",OTUtils::getMainWindow()->m_PotView->type());
  settings.setValue("/potStart",OTUtils::getMainWindow()->m_PotView->start());
  settings.setValue("/potAsc",OTUtils::getMainWindow()->m_PotView->asc());
  settings.endGroup();	// potView

  // threading data
  settings.beginGroup( "/threading" );
  settings.setValue( "/coreNum",OTUtils::coreNum );
  settings.endGroup();

  //pic display prefs
  settings.beginGroup("/displayprefs");
  settings.setValue("/picDisplayMaxHeight", OTUtils::picDisplayMaxHeight);
  settings.setValue("/topWidgetPicMaxHeight", OTUtils::topWidgetPicMaxHeight);
  //Helper applications
  settings.beginGroup("/helperapps");
  settings.setValue( "/useGraphicEditor", false );
  settings.setValue("/graphicEditor", "");
  settings.endGroup();
  // main window prefs
  settings.beginGroup("/mainView");
  settings.setValue("/geometry",OTUtils::getMainWindow()->geometry());
  settings.endGroup();	// mainView


  settings.beginGroup("/resizingPrefs");
  settings.setValue("size",OTUtils::rwSize);
  settings.setValue("tolerance",OTUtils::rwSize);
  settings.setValue("rSize1",OTUtils::rSize1);
  settings.setValue("rSize2",OTUtils::rSize2);
  settings.setValue("rSize3",OTUtils::rSize3);
  settings.setValue("rSize4",OTUtils::rSize4);
  settings.setValue("rSize5",OTUtils::rSize5);
  settings.setValue("rSize6",OTUtils::rSize6);
  settings.endGroup();


  settings.endGroup();	// ot2


}
/** create a folder wih the dll needed to run ot2*/
void OTECWizardPage2::createRunFolderForRmMedia(QString siteRoot){
#if !defined(Q_OS_LINUX) 
  recursifCopyFolderContent(QCoreApplication::applicationDirPath(),siteRoot);
 
# else 
  QFile::copy(QCoreApplication::applicationDirPath()+"/ot2",siteRoot+"/ot2");
  QString msg =QCoreApplication::applicationDirPath()+"/ot2";
  
#endif
}

void  OTECWizardPage2::initializePage ()
{

  emit completeChanged();
  m_FileList.clear();
  m_DirList.clear();
  setTitle(tr("Progress..."));
  m_Bar->show();
  m_State=kRunning;
  OTDummyEvent* e =new OTDummyEvent();
  QCoreApplication::postEvent(this,e);
}

void OTECWizardPage2::customEvent(QEvent* e){

  QDir dir(field("path").toString());

  try{
    if (! dir.mkpath(field("name").toString())){
      throw fileException();
    }
    QString path=field("path").toString()+field("name").toString();
    m_DirList.append(path);
    qWarning() << "path = " +path;
    exportDbForRmMedia(path);
    exportPictureForRmMedia(path);
    createRunFolderForRmMedia(path);
    exportIniFileForRmMedia(path);
    m_Messages->setText(tr("Export completed. Click on the finish button to go back to the program or click on the back button to export the collection to another location."));
    m_State=kFinished;
    
    emit completeChanged();
  }
  catch(userCancel){
    setTitle(tr("Exportation of the collection stopped by user."));
    m_Messages->setText(tr("Push the previous button to choose another location or the cancel button to abort exportation."));
    //m_Bar->hide();
    rollBack();
    m_State=kStarting;
    m_Cancel=false;
  }
  catch(fileException){
    QString msg=tr("At least one file could not be copied. The exportation failed and all the files will be now deleted. Please check that you have write access to the choosen folder.");
    (void)QMessageBox::warning(this,tr("Disk error"),msg);
    rollBack();
  }
  catch(OTIncompatibleDb){
    QString msg=tr("OT2 doesn't currently support exportation from mysql database.");
    (void)QMessageBox::warning(this,tr("Database not fully supported"),msg);
  }
  
}
void OTECWizardPage2::rollBack()
{
  QDir dir;
  for (int i =0; i<m_FileList.size();i++){
    // don't check whether the file could actually be deleted
    // to avoid being trap in a never ending stack of 
    //exceptions
    (void)QFile::remove(m_FileList[i]);
    qWarning() << "deleting "+ m_FileList[i];
  }
  //reverse order because a non empty dir can't be removed
  for (int i=m_DirList.size()-1; i>=0;i--){
    //QDir dir(m_DirList[i]);
    (void)QDir().rmdir(m_DirList[i]);

    qWarning() << "deleting "+ m_DirList[i];
  }
  m_State=kStarting;
}
 
bool OTECWizardPage2::isComplete()const
{
  bool result=false;
  if (m_State==kFinished){
    result=true;
  }
  return result;
}
void OTECWizardPage2::stop()
{
  m_Cancel=true;
} 

TWizPageState OTECWizardPage2::getState(){
  return m_State;
}

void  OTECWizardPage2::copyFolderContent(QString dirPath,QString siteRoot,QString msg){
  qWarning() << "copyFolderContent " +dirPath;
  m_Messages->setText(msg);
  QFileInfo item;
  QString destDir;
  QDir sourceFolder(dirPath);
  QString folderName=sourceFolder.dirName();
  destDir=siteRoot+"/"+folderName+"/";
  qWarning() << "dest dir " +destDir;
  QFileInfoList sourceList= sourceFolder.entryInfoList(QDir::NoDotAndDotDot | QDir::AllEntries); 
  qWarning() << "source folder "+sourceFolder.path();
  m_Bar->setMaximum(sourceList.size()-1);
  QString wa;
  for (int i=0; i <sourceList.size(); i++){
    m_Bar->setValue(i);
    qApp->processEvents();
    m_Bar->setValue(i); 
    item=sourceList[i];
    qWarning() << " orig file " +item.filePath();
    if (! QFile::copy(item.filePath(),destDir+item.fileName())){
      qWarning("copy failed");
      qWarning() << " dest file "+QString(destDir+item.fileName());
      //throw fileException();
    } else {
      m_FileList.append(destDir+item.fileName());
    }
    if(m_Cancel){
      throw userCancel();
    }
    
  }
}


/** copy recursively the content of a folder*/
void  OTECWizardPage2::recursifCopyFolderContent(QString dirPath,QString localRoot){
  QFileInfo item;
  QString destDir;
  QDir sourceFolder(dirPath);
  QString folderName=sourceFolder.dirName();
  destDir=localRoot;
  qWarning() << "dest dit " + destDir;
  QFileInfoList sourceList= sourceFolder.entryInfoList(QDir::NoDotAndDotDot | QDir::AllEntries);
  for (int i=0; i <sourceList.size(); i++){
    qApp->processEvents();
    item=sourceList[i];
    qWarning() << item.filePath();
 
    if (item.isDir()){
      QString newRoot=localRoot+"/"+item.fileName();
      QDir newDir(newRoot);
      if (newDir.mkpath(newRoot)){
	qWarning("new dir created");
	m_DirList.append(newRoot);
	qWarning() << "new root " + newRoot;
	recursifCopyFolderContent(item.filePath(),newRoot);
      } else {
	qWarning("new dir failed");
      }
    } else {
      if (! QFile::copy(item.filePath(),destDir+"/"+item.fileName())){
	qWarning("copy failed !");
	qWarning() << "dest file "+QString(destDir+item.fileName());
	throw fileException();
      } else {
	m_FileList.append(destDir+"/"+item.fileName());
      }
    }

    if(m_Cancel){
      throw userCancel();
    }
  }
}
