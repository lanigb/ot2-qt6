/***************************************************************************
 *   Copyright (C) 2005 by A.Bertrand * alainbe@free.fr * * This program
 *   is free software; you can redistribute it and/or modify * it under
 *   the terms of the GNU General Public License as published by * the
 *   Free Software Foundation; either version 2 of the License, or * (at
 *   your option) any later version.  * * This program is distributed in
 *   the hope that it will be useful, * but WITHOUT ANY WARRANTY;
 *   without even the implied warranty of * MERCHANTABILITY or FITNESS
 *   FOR A PARTICULAR PURPOSE.  See the * GNU General Public License for
 *   more details.  * * You should have received a copy of the GNU
 *   General Public License * along with this program; if not, write to
 *   the * Free Software Foundation, Inc., * 59 Temple Place - Suite
 *   330, Boston, MA 02111-1307, USA.  *
 ***************************************************************************/

#include <QDebug>
#include <QSettings>
#include <QRect>
#include <QLocale>
#include <QMessageBox>
#include <QString>
#include <QSqlQuery>
#include <QTextStream>
#include <QFile>
#include <QProgressDialog>
#include <QSqlError>
#include <QFileInfo>
#include <QDateTime>
#include "otapplication.h"
#include "otimageprovider.h"
#include <QWebEngineProfile>
#include <QWebEngineProfile>
#include <QWebEngineSettings>
#include "otmainwindow.h"
#include "otutils.h"
#include "otexceptions.h"


OTApplication::OTApplication(int argc, char *argv[]) : QApplication(argc, argv) {
  // Autoriser les fichiers locaux dans tous les QWebEngineView
  // Installer le handler d'images custom ot2img://
  QWebEngineProfile::defaultProfile()->installUrlSchemeHandler(
      "ot2img", new OTImageProvider(this));
  otetsudaiqt = NULL;
  OTUtils::dbConnected=false;
  OTUtils::pathPrefs=false;
  OTUtils::helpApps=false;
#if defined(Q_OS_WIN32 )
  addLibraryPath( applicationDirPath() + "/plugins");
#endif

  //	setFont(QFont("helvetica", 12));

  //     tor = new QTranslator(this);
  //     // set the location where your .qm files are in load() below as the last parameter instead of "."
  //     // for development, use "/" to use the english original as
  //     // .qm files are stored in the base project directory.
  //     tor->load( QString("./otetsudaiqt.") +QTextCodec::locale(), "." );
  //     installTranslator( tor );
  //     QString s= QTextCodec::locale();
  //     QRegExp rx("fr*");
  //     //to do use regular expression here
  //     if(s.contains(rx)){
  //         OTUtils::lang="french";
  //     } else {
  //         OTUtils::lang="english";
  //     }


#if !defined(Q_OS_MACX)
  //assistant = new QAssistantClient(QString(), this, "assistant");
#endif
  readSettings();
  loadTranslator();
  failedNumber=0;
  otetsudaiqt = new OTMainWindow();
  //  if(otetsudaiqt->m_DbConnection != NULL && otetsudaiqt->m_DbConnection->isOpen()) {
  //setMainWidget(otetsudaiqt);
  otetsudaiqt->setGeometry( OTUtils::mainViewGeom);
  otetsudaiqt->show();
  otetsudaiqt->checkPrefs();
  openDefaultDatabase();
  /*  we don't have documents
      if(argc>1)
      otetsudaiqt->openDocumentFile(argv[1]);
      else
      otetsudaiqt->openDocumentFile();
  */
  //   }
}

OTApplication::~OTApplication() {
  if(otetsudaiqt) delete otetsudaiqt;
  if(tor) removeTranslator( tor );
}

void OTApplication::showHelp(const QString &helpPage, const QString& ) {
  // QDir docDir = QDir("./docs/"+QString(QTextCodec::locale()).left(2));
  //     if(!docDir.exists())
  //         docDir = QDir("./docs/en");
  //     QString docPath = docDir.absPath()+"/"+helpPage;

  //     qWarning() << "showHelp " << docPath;

  //#if defined(Q_OS_MACX)
  //   CFStringRef pathRef = CFStringCreateWithCString(NULL, docPath.utf8(), kCFStringEncodingUTF8);
  //   CFStringRef anchorRef = anchor.isEmpty() ? NULL : CFStringCreateWithCString(NULL, anchor.utf8(), kCFStringEncodingUTF8);
  //  if(pathRef) {
  //      AHGotoPage(NULL, pathRef, anchorRef);
  //     CFRelease(pathRef);
  //  }
  //  if(anchorRef)
  //      CFRelease(anchorRef);
  //#else
  //  if(assistant) {
  //   assistant->showPage( docPath );
  //}
  //#endif
}

void OTApplication::writeSettings() {
  //qWarning("write settings");
  //QSettings settings( "logodenn.com", "ot2");
  QSettings*  settings ;
  if (OTUtils::useIniFile){
    //use local pref file
    settings= new QSettings(QCoreApplication::applicationDirPath()+"/ot2.ini", QSettings::IniFormat,this);
  } else {
    settings =new QSettings( "logodenn.com", "ot2",this);
    //settings =new QSettings( "test.com", "ot2",this);
  }
  settings->beginGroup("/ot2");

  settings->beginGroup("/softInit");
  settings->setValue("/dbConnected",OTUtils::dbConnected);
  settings->setValue("/pathprefs",OTUtils::pathPrefs);
  settings->setValue("/helpprefs",OTUtils::helpApps);
  settings->endGroup();//misc prefs

  settings->beginGroup("versions");
  settings->setValue("/prefVersion",1);
  settings->setValue("/dBVersion",1);
  settings->endGroup(); // versions

  settings->beginGroup("/dbParam");
  settings->setValue("/dbType", OTUtils::dbType);
  settings->setValue("/dbPath", OTUtils::dbPath);
  settings->setValue("/dbName", OTUtils::dbName);
  settings->setValue("/userName",OTUtils::userName );
  settings->setValue("/hostName", OTUtils::hostName);
  settings->setValue("/password", OTUtils::password);
  settings->setValue("/lastCommitted",OTUtils::lastCommitted);
  settings->setValue("/exportedDate",QDateTime::currentDateTime());
  settings->endGroup();	// DbParam

  settings->beginGroup("/lang");
  settings->setValue("/choosenLang", OTUtils::choosenLang );
  //     settings->setValue("/styleLang", OTUtils::styleLang );
  settings->endGroup();	// lang

  settings->beginGroup("/path");
  settings->setValue("/imDir",OTUtils::imDir);
  settings->setValue("/thumbDir",OTUtils::thumbDir);
  settings->setValue("/picIncDir",OTUtils::picIncDir);
  settings->setValue("/picOutDir",OTUtils::picOutDir);
  settings->setValue("/usePicIncDir",OTUtils::usePicIncDir);
  settings->setValue("/usePicOutDir",OTUtils::usePicOutDir);
  settings->endGroup();	// path

  // tree view prefs
  settings->beginGroup("/treeView");
  /*settings->setValue("/treeNum", otetsudaiqt->m_TreeView->num());
  settings->setValue("/treeSort",otetsudaiqt->m_TreeView->sort() );
  settings->setValue("/treeType",otetsudaiqt->m_TreeView->type());
  settings->setValue("/treeStart",otetsudaiqt->m_TreeView->start());
  settings->setValue("/treeAsc",otetsudaiqt->m_TreeView->asc());*/
  settings->endGroup();	// treeView

  //event view prefs
  settings->beginGroup("/eventView");
  /*settings->setValue("/eventNum", otetsudaiqt->m_EventView->num());
  settings->setValue("/eventSort",otetsudaiqt->m_EventView->sort());
  settings->setValue("/eventType",otetsudaiqt->m_EventView->type());
  settings->setValue("/eventStart",otetsudaiqt->m_EventView->start());
  settings->setValue("/eventAsc",otetsudaiqt->m_EventView->asc());
  settings->setValue("/eventKind",otetsudaiqt->m_EventView->eventKind());*/
  settings->endGroup();	// eventView

  //pic view prefs
  settings->beginGroup("/picView");
 /* settings->setValue("/picNum", otetsudaiqt->m_PicView->num());
  settings->setValue("/picSort",otetsudaiqt->m_PicView->sort());
  settings->setValue("/picType",otetsudaiqt->m_PicView->type());
  settings->setValue("/picStart",otetsudaiqt->m_PicView->start());
  settings->setValue("/picAsc",otetsudaiqt->m_PicView->asc());*/
  settings->endGroup();	// picView

  //pot view prefs
  settings->beginGroup("/potView");
 /* settings->setValue("/potNum", otetsudaiqt->m_PotView->num());
  settings->setValue("/potSort",otetsudaiqt->m_PotView->sort( ) );
  settings->setValue("/potType",otetsudaiqt->m_PotView->type());
  settings->setValue("/potStart",otetsudaiqt->m_PotView->start());
  settings->setValue("/potAsc",otetsudaiqt->m_PotView->asc());*/
  settings->endGroup();	// potView

  // threading data
  settings->beginGroup( "/threading" );
  settings->setValue( "/coreNum",OTUtils::coreNum );
  settings->endGroup();

  //pic display prefs
  settings->beginGroup("/displayprefs");
  settings->setValue("/picDisplayMaxHeight", OTUtils::picDisplayMaxHeight);
  settings->setValue("/topWidgetPicMaxHeight", OTUtils::topWidgetPicMaxHeight);
  //Helper applications
  settings->beginGroup("/helperapps");
  settings->setValue( "/useGraphicEditor", OTUtils::useGraphicEditor );
  settings->setValue("/graphicEditor", OTUtils::graphicEditor);
  settings->endGroup();
  // main window prefs
  settings->beginGroup("/mainView");
  settings->setValue("/geometry",otetsudaiqt->geometry());
  settings->endGroup();	// mainView

  settings->beginGroup("/resizingPrefs");
  settings->setValue("size",OTUtils::rwSize);
  settings->setValue("tolerance",OTUtils::rwTolerance);
  settings->setValue("rSize1",OTUtils::rSize1);
  settings->setValue("rSize2",OTUtils::rSize2);
  settings->setValue("rSize3",OTUtils::rSize3);
  settings->setValue("rSize4",OTUtils::rSize4);
  settings->setValue("rSize5",OTUtils::rSize5);
  settings->setValue("rSize6",OTUtils::rSize6);
  settings->endGroup();

  settings->endGroup();	// ot2
  delete settings;

  //(void)connectSettingsSeemOk();
}
void OTApplication::readSettings() {
  //qWarning("read  settings");
  //QSettings settings("logodenn.com", "ot2");
  //checks whether there is a .ini file in the app dir.
  QSettings* settings;
  QFileInfo info(QCoreApplication::applicationDirPath()+"/ot2.ini");
  if (info.exists()){
    //use local pref file
    settings= new QSettings(QCoreApplication::applicationDirPath()+"/ot2.ini", QSettings::IniFormat,this);
    qWarning() << "ini file name"+ settings->fileName(); 
    OTUtils::useIniFile=true;
  } else {
    //use registry or .config
    settings =new QSettings( "logodenn.com", "ot2",this);
    //settings =new QSettings( "test.com", "ot2",this);
  }
  settings->beginGroup("/ot2");

  settings->beginGroup("/softInit");
  OTUtils::dbConnected=settings->value("/dbConnected").toBool();
  OTUtils::pathPrefs=settings->value("/pathprefs").toBool();;
  OTUtils::helpApps=settings->value("/helpApps").toBool();
  settings->endGroup();//misc prefs

  //versions
  settings->beginGroup("versions");
  settings->value("/prefVersion",1).toInt();
  settings->value("/dBVersion",1).toInt();
  settings->endGroup(); // versions

  settings->beginGroup("/dbParam");
  OTUtils::dbType=(TDbType)settings->value("/dbType",0).toInt();
  OTUtils::dbPath=settings->value("/dbPath","").toString();
  OTUtils::dbName=settings->value("/dbName", "").toString();
  //qWarning(m_DbName);
  OTUtils::userName=settings->value("/userName", "").toString();
  //qWarning(m_UserName);
  OTUtils::hostName=settings->value("/hostName", "localhost").toString();
  //qWarning(m_HostName);
  OTUtils::password=settings->value("/password", "").toString();
  //qWarning(m_Password);
  OTUtils::lastCommitted=settings->value("/lastCommitted",QDateTime::currentDateTime()).toDateTime();
  settings->endGroup();	// DbParam

  settings->beginGroup("/lang");
  OTUtils::choosenLang=settings->value("/choosenLang", "").toString();
  //    OTUtils::styleLang=settings->value("/styleLang", "french").toString();
  settings->endGroup();	// lang

  //path prefs
  settings->beginGroup("/path");
  OTUtils::imDir=settings->value("/imDir", "").toString();
  OTUtils::thumbDir=settings->value("/thumbDir", "").toString();
  OTUtils::picIncDir=settings->value("/picIncDir", "").toString();
  OTUtils::picOutDir=settings->value("/picOutDir", "").toString();
  OTUtils::usePicIncDir=settings->value("/usePicIncDir", false).toBool();
  OTUtils::usePicOutDir=settings->value("/usePicOutDir", false).toBool();
  settings->endGroup();	// path

  //tree view prefs
  settings->beginGroup("/treeview");
  OTUtils::treeNum=settings->value("/treeNum", 10).toInt();

  OTUtils::treeSort=settings->value("/treeSort", 0).toInt();
  OTUtils::treeType=settings->value("/treeType", 0).toInt();
  OTUtils::treeStart=settings->value("/treeStart", 0).toInt();
  OTUtils::treeAsc=settings->value("/treeAsc", true).toBool();
  settings->endGroup();	// treeview

  //event view prefs
  settings->beginGroup("/eventview");
  OTUtils::eventNum=settings->value("/eventNum", 10).toInt();
  OTUtils::eventSort=settings->value("/eventSort", 0).toInt();
  OTUtils::eventType=settings->value("/eventType", 0).toInt();
  OTUtils::eventStart=settings->value("/eventStart", 0).toInt();
  OTUtils::eventAsc=settings->value("/eventAsc", true).toBool();
  OTUtils::eventKind=settings->value("/eventKind", 0).toInt();
  settings->endGroup();	// eventview

  //pic view prefs
  settings->beginGroup("/picview");
  OTUtils::picNum=settings->value("/picNum", 10).toInt();
  OTUtils::picSort=settings->value("/picSort", 0).toInt();
  OTUtils::picType=settings->value("/picType", 0).toInt();
  OTUtils::picStart=settings->value("/picStart", 0).toInt();
  OTUtils::picAsc=settings->value("/picAsc", true).toBool();
  settings->endGroup();	// picview

  //pot view prefs
  settings->beginGroup("/potview");
  OTUtils::potNum=settings->value("/potNum", 10).toInt();
  OTUtils::potSort=settings->value("/potSort", 0).toInt();
  OTUtils::potType=settings->value("/potType", 0).toInt();
  OTUtils::potStart=settings->value("/potStart", 0).toInt();
  OTUtils::potAsc=settings->value("/potAsc", true).toBool();
  settings->endGroup();	// potview

  // threading data
  settings->beginGroup( "/threading" );
  OTUtils::coreNum=settings->value( "coreNum", 1 ).toInt();
  settings->endGroup();

  //pic display prefs
  settings->beginGroup("/displayprefs");
  OTUtils::picDisplayMaxHeight=settings->value("/picDisplayMaxHeight", 500).toInt();
  OTUtils::topWidgetPicMaxHeight=settings->value("/topWidgetPicMaxHeight", 500).toInt();

  //Helper applications
  QString grEdit="";
#if defined( Q_OS_LINUX )
  grEdit="/usr/bin/gimp-remote";
#endif
  settings->beginGroup("/helperapps");
  OTUtils::useGraphicEditor=settings->value("/useGraphicEditor", true ).toBool();
  OTUtils::graphicEditor=settings->value("/graphicEditor", grEdit).toString();
  settings->endGroup();// helper apps
  // main window prefs
  settings->beginGroup("/mainView");
  OTUtils::mainViewGeom =settings->value("/geometry",QRect(50,50,600,600)).toRect();

  settings->endGroup();	// main view


  settings->beginGroup("/resizingPrefs");
  OTUtils::rwSize=settings->value("size",90).toInt();
  OTUtils::rwTolerance= settings->value("tolerance",10).toInt();
  QString ts;
  ts.setNum( OTUtils::rwSize);
  qWarning() << " rwSize "+ts;
  ts.setNum( OTUtils::rwTolerance);
  qWarning() << " rwTole "+ts;
  OTUtils::rSize1=settings->value("rSize1",0).toInt();
  OTUtils::rSize2=settings->value("rSize2",400).toInt();
  OTUtils::rSize3=settings->value("rSize3",600).toInt();
  OTUtils::rSize4=settings->value("rSize4",800).toInt();
  OTUtils::rSize5=settings->value("rSize5",1000).toInt();
  OTUtils::rSize6=settings->value("rSize6",1200).toInt();
  settings->endGroup();


  settings->endGroup();	// ot2

  //(void)connectSettingsSeemOk();
  delete settings;
}

void OTApplication::loadTranslator(){
  QTranslator qtTranslator;
  qtTranslator.load(":/qt_" + QLocale::system().name());
  installTranslator(&qtTranslator);


  if (OTUtils::choosenLang.isEmpty()){
    QLocale locale = QLocale::system();
    QString loc=QLocale::languageToString(locale.language()).toLower();
    qWarning() << "loc : "+loc;
    if ( loc=="french" ) {
      OTUtils::lang="french";
    } else if ( loc=="dutch" ) {
      OTUtils::lang= "dutch";
    } else if (loc=="spanish"){
      OTUtils::lang="spanish";
    } else {
      OTUtils::lang="english";
    }
    qWarning() << OTUtils::lang;
  } else {
    OTUtils::lang=OTUtils::choosenLang;
  }
  tor=new QTranslator(this);
  tor->load(":/ot2."+OTUtils::lang);
  installTranslator(tor);
}

//myapp.load("myapp_" + QLocale::languageToString(locale.language());



QSqlDatabase OTApplication::getDefaultDbConnexion(){
  return defaultDb;
}
void OTApplication::setDefaultDbConnexion(QSqlDatabase db){
  defaultDb=db;
}

void OTApplication::openDefaultDatabase()
{
  failedNumber++;
  defaultDb.close();
  emit connectionChanged( false );
  try {
    if (OTUtils::dbType==kSqlite){
      defaultDb=QSqlDatabase::addDatabase("QSQLITE");
      if ( OTUtils::dbPath.isEmpty() ) {
	throw OTNoDbPathErr();
      } else {
	defaultDb.setDatabaseName(OTUtils::dbPath);
      }
    } else {
      defaultDb=QSqlDatabase::addDatabase("QMYSQL");
      defaultDb.setHostName(OTUtils::hostName);
      defaultDb.setDatabaseName(OTUtils::dbName);
      defaultDb.setUserName(OTUtils::userName);
      defaultDb.setPassword(OTUtils::password);
    }
    if (defaultDb.open()){
      //qWarning("connected");
      //checks deb version
      bool hasSomeTables=false;
      bool hasAllTables=checkAllTables(defaultDb, hasSomeTables);
      if (hasAllTables){
	checkDbVersion();
	// database seems correct TODO : check integrity of every table?
	OTUtils::dbConnected=true;
	emit connectionChanged( true );
      } else if (hasSomeTables){
	// database is corrupted
	//qWarning( "database corrupted" );
	throw OTDbCorruptedErr();
      } else {
	//empty db
	throw OTDbEmptyErr();
      }
    } else {
      throw  OTDbCantOpenErr();
    }

  }
  catch (OTDbCorruptedErr){
    QString msg=tr("The structure of this database is corrupted - Please choose another.");
    (void)QMessageBox::critical(0, tr("Database is corrupted"),msg,
				QMessageBox::Ok);
    OTUtils::dbConnected=false;
  }
  catch (OTDbCantOpenErr){
    QString msg=tr("The connection to the database could not be established -");
    msg+=tr("Check that you have read and write  \n access to the file");
    msg+=tr(" or that the host, database, user, names and password are correct.");
    (void) QMessageBox::critical(0 , tr("Can't connect to database"),msg,
				 QMessageBox::Ok);
    OTUtils::dbConnected=false;
  }
  catch (OTDbCantInitErr){
    QString msg=tr("Though the connection to the database could be established, \n its ");
    msg+=tr("initialization failed. Please try to repeat this problem \n and contact ");
    msg+=tr("the author of this program");
    (void) QMessageBox::critical(0, tr("Can't initialize database"),msg,
				 QMessageBox::Ok);
    OTUtils::dbConnected=false;
  }
  catch ( OTNoDbPathErr ) {
    QString msg=tr( "There is no default database. Please choose one." );
    (void) QMessageBox::critical(0, tr("No database defined"),msg,
				 QMessageBox::Ok);

  }
  catch ( OTDbEmptyErr ) {
    QString msg;
    msg=tr( "The database file could not be opened.\n" );
    msg+=tr("This software is going to initalize a new one \n" );
    msg+=tr( "but you should check why the file disappeared. \n" );
    msg+=tr( "You may have lost your tree data" );

    (void) QMessageBox::warning(0, tr("Database can't be found"),msg,
				QMessageBox::Ok);
    //init database structure
    QString rcFile;
    if (defaultDb.driverName()=="QSQLITE"){
      rcFile=":/base_sqlite.sql";
    } else {
      rcFile=":/base_mysql.sql";
    }
    QFile file(rcFile);
    file.open(QIODevice::ReadOnly | QIODevice::Text);
    QString s=QString::fromUtf8( file.readAll() );
    QSqlQuery q;
    QStringList queryList=s.split(";");
    QStringList::const_iterator i;
    for (i =queryList.constBegin(); i != queryList.constEnd(); ++i) {
      if (!q.exec(*i)){
	qWarning() << "failed "+(*i);
      }
      //qWarning() << *i;
    

      // if (!q.exec(queryList[i])){
      // 	qWarning(" failed ");
      // 	qWarning() << queryList[i];
      // 	QString msg =tr ("The structure of the database could't be created. \n");
      // 	msg+=tr("Please try to repeat this problem \n ");
      // 	msg+=tr("and contact the author of this program");
      // 	(void)QMessageBox::critical(0, tr("Database error"),msg,
      // 				    QMessageBox::Ok,
      // 				    QMessageBox::NoButton);
      // 	if (defaultDb.driverName()=="QSQLITE"){
      // 	  defaultDb.close();
      // 	  (void) QFile::remove(OTUtils::dbPath);
      // 	}
      //Quit the function here
	
    }
    rcFile=":/base_content.sql";
    file.setFileName(rcFile);
    file.open(QIODevice::ReadOnly | QIODevice::Text);
    s=QString::fromUtf8( file.readAll() );
    queryList=s.split(";");
    QProgressDialog progress(tr( "Initalizing database..." ),
			     tr( "Abort" ), 0,queryList.size(), 0);
    for (int i =0; i <queryList.size(); i++) {
      progress.setValue(i);
      qApp->processEvents();
      if (!q.exec(queryList[i])){
	QString msg =tr ("The content of  the database could't be created. \n");
	msg+=tr("Please try to repeat this problem \n ");
	msg+=tr("and contact the author of this program");
	(void)QMessageBox::critical(0, tr("Database error"),msg,
				    QMessageBox::Ok);
	if (defaultDb.driverName()=="QSQLITE"){
	  defaultDb.close();
	  (void) QFile::remove(OTUtils::dbPath);
	}
	//Quit the function here
	return;
      }
      if (progress.wasCanceled()) {
	QString msg =tr ("You aborted the initialization of the database. \n");
	msg+=tr("This program won't work until you configure it again \n ");
	msg+=tr("by running the configuration wizard or by setting correct \n");
	msg+=tr("parameters in the preferences dialog.");
	(void)QMessageBox::critical(0, tr("Database error"),msg,
				    QMessageBox::Ok);
	if (defaultDb.driverName()=="QSQLITE"){
	  defaultDb.close();
	  (void) QFile::remove(OTUtils::dbPath);
	}
	//Quit the function here
	return;
      }
    }
  
    openDefaultDatabase();
  }
  catch (  OTIncompatibleDb ) {
    QString msg=tr( "The specified database was created by a more" );
    msg+=tr( " recent version of OT2 and thus can't be used. \n" );
    msg+=tr("Please upgrade to the latest version" );
    (void) QMessageBox::critical(0, tr("Program too old"),msg,
				 QMessageBox::Ok);
    OTUtils::dbConnected=false;

  }
  catch (userCancel ) {
    QString msg=tr("The user cancelled the process.");
    msg+=tr("The database wont be usable");
    (void) QMessageBox::critical(0, tr("User cancel"),msg,
				 QMessageBox::Ok);
  }
  //if ( failedNumber<=2 ) openDefaultDatabase();
}
/**check whether all the tables are present*/
bool OTApplication::checkAllTables(QSqlDatabase &db, bool& hasSome){
  QStringList tableNames;
  tableNames.append("ttd_events");
  tableNames.append("ttd_eventtypes");
  tableNames.append("ttd_languages");
  tableNames.append("ttd_origins");
  tableNames.append("ttd_photos");
  tableNames.append("ttd_phototypes");
  tableNames.append("ttd_potevents");
  tableNames.append("ttd_pots");
  tableNames.append("ttd_potshapes");
  tableNames.append("ttd_species");
  tableNames.append("ttd_styles");
  tableNames.append("ttd_trees");
  tableNames.append("ttd_treetypes");
  tableNames.append("ttd_version");
  //.append("ttd_autoinc");
  bool hasTable;
  bool result=true;
  hasSome=false;
  QStringList::const_iterator i;
  for(i=tableNames.constBegin();i!=tableNames.constEnd();++i){
    hasTable=checkTable(db,(*i));
    QString msg;
    result=result &&  hasTable;
    //qWarning() << "table name"+ ( *i );
    hasSome=hasSome ||hasTable;
  }
  if ( !result ) {
    qWarning( "has not all the tables" );
  } else {
    qWarning( "has all the tables" );
  }
  return result;
}
/** check whether one table is here*/
bool OTApplication::checkTable(QSqlDatabase &db,QString name){
  bool result=false;
  QStringList stList=db.tables ( QSql::Tables );
  QStringList::const_iterator i;
  //qWarning() << "checked table name"+ name;
  for (i =stList.constBegin(); i != stList.constEnd(); ++i) {
    //qWarning() << "found table name"+( *i );
    if ((*i)==name){
      result=true;
    }
  }
  return result;
}



bool OTApplication::addBSTable()
{
  QString s;
  bool b;
  QSqlQuery q;
  QSqlError err;
  s= "CREATE TABLE ttd_bdata (sheetId integer primary key,";
  s+="creation_date date, modif_date date,";
  s+="speciesId integer,USDA_zone integer,";
  s+="generalities text,propagation text,care text,";
  s+="esthetics text, phyto text,miscellaneous text)";
  //s="SELECT * FROM ttd_species WHERE speciesId=4";
  qWarning() << s;
  b=q.exec( s );
  err=  q.lastError();
  qWarning() << err.databaseText();
  qWarning() << err. driverText();
  s = err.nativeErrorCode();
  qWarning() << s;
  return b;
}


bool OTApplication::addDutch()
{ 
  bool b=true;
  try{
    addDutchStructure();
    qWarning("d_structure ok");
    addDutchContent();
  }
  catch( OTCantUpdateDb){
    (void)QMessageBox::warning(0, tr("OT2"),
			       tr("Dutch data could not be added to the database.\n"
				  "Please contact the author of this program."),
			       QMessageBox::Ok);
    b=false;
  }
  return b;
}
void  OTApplication::addDutchStructure()
{
  QSqlQuery q;
  QString extra_str="  varchar( 50 ) NULL  ";
  if (defaultDb.driverName()=="QSQLITE"){
    extra_str="";
  }
  QString s;
  s="ALTER TABLE ttd_eventtypes ADD COLUMN dutch"+extra_str;
  if (!q.exec(s)) {
    throw OTCantUpdateDb();
  }
  s="ALTER TABLE ttd_origins ADD COLUMN dutch"+extra_str;
  if (!q.exec(s)) {
    throw OTCantUpdateDb();
  }
  s="ALTER TABLE ttd_phototypes ADD COLUMN dutch"+extra_str;
  if (!q.exec(s)) {
    throw OTCantUpdateDb();
  }
  s="ALTER TABLE ttd_potshapes ADD COLUMN dutch"+extra_str;
  if (!q.exec(s)) {
    throw OTCantUpdateDb();
  }
  s="ALTER TABLE ttd_species ADD COLUMN dutch"+extra_str;
  if (!q.exec(s)) {
    throw OTCantUpdateDb();
  }
  s="ALTER TABLE ttd_styles ADD COLUMN dutch"+extra_str;
  if (!q.exec(s)) {
    throw OTCantUpdateDb();
  }
  s="ALTER TABLE ttd_treetypes ADD COLUMN dutch"+extra_str;
  if (!q.exec(s)) {
    throw OTCantUpdateDb();
  }
}
void OTApplication::addDutchContent()
{
  QFile file;
  QString s;
  QSqlQuery q;
  QStringList queryList;
  qWarning(" dutch content");
  QString rcFile=":/update_base_content_nl.sql";
  file.setFileName(rcFile);
  file.open(QIODevice::ReadOnly | QIODevice::Text);
  s=QString::fromUtf8( file.readAll() );
  queryList=s.split(";");
  QProgressDialog progress(tr( "Initalizing database..." ),
			   tr( "Abort" ), 0,queryList.size(), 0);
  for (int i =0; i <queryList.size(); i++) {
    progress.setValue(i);
    qApp->processEvents();    
    if (!queryList[i].isEmpty()){
      QString tst =queryList[i];
      if (!q.exec(queryList[i])){
	qWarning() << queryList[i];
	throw OTCantUpdateDb();
      }
    }

  }
}

void OTApplication::checkDbVersion(){
  QString s="SELECT * FROM ttd_version";
  //qWarning() << s;
  QSqlQuery q;
  q.exec( s );
  q.next();
  if ( q.value( 1 ).toInt()!=1 ) {
    throw OTIncompatibleDb();
  }

  switch(  q.value( 2 ).toInt() ) {
  case 1:
    q.clear();
    //must add BSTable
    if ( addBSTable() ) {
      s="UPDATE ttd_version SET minor=2 WHERE Id=1 ";
      q.exec( s );
      OTUtils::setLastCommit();
    } else {
      //throw OTCantUpdateDb();
    }// no break because updating must follow

  case 2: 
    if (addDutch()){ 
      s="UPDATE ttd_version SET minor=3 WHERE Id=1 ";
      q.exec( s );
      OTUtils::setLastCommit();
    }
	  
  case 3: if (addSpanish()){ 
      s="UPDATE ttd_version SET minor=4 WHERE Id=1 ";
      q.exec( s );
      OTUtils::setLastCommit();
    } 
  case 4://latest version
    //nothing to do but break;
    break;
  default:
    QString adv=tr( "This database has been created by a more" );
    adv+=tr( "recent version of OT2. It may be used but some \n" );
    adv+=tr( "of the most recent functionnalities may be ignored." );
    (void)QMessageBox::warning(0, tr("Program a little bit too old "),adv,
			       QMessageBox::Ok);
  }
}


void  OTApplication::addSpanishStructure(){
QSqlQuery q;
  QString extra_str="  varchar( 50 ) NULL  ";
  if (defaultDb.driverName()=="QSQLITE"){
    extra_str="";
  }
  QString s;
  s="ALTER TABLE ttd_eventtypes ADD COLUMN spanish"+extra_str;
  if (!q.exec(s)) {
    qWarning() << "query failed" +s;
    throw OTCantUpdateDb();
  }
  s="ALTER TABLE ttd_origins ADD COLUMN spanish"+extra_str;
  if (!q.exec(s)) {
    throw OTCantUpdateDb();
  }
  s="ALTER TABLE ttd_phototypes ADD COLUMN spanish"+extra_str;
  if (!q.exec(s)) {
    throw OTCantUpdateDb();
  }
  s="ALTER TABLE ttd_potshapes ADD COLUMN spanish"+extra_str;
  if (!q.exec(s)) {
    throw OTCantUpdateDb();
  }
  s="ALTER TABLE ttd_species ADD COLUMN spanish"+extra_str;
  if (!q.exec(s)) {
    throw OTCantUpdateDb();
  }
  s="ALTER TABLE ttd_styles ADD COLUMN spanish"+extra_str;
  if (!q.exec(s)) {
    throw OTCantUpdateDb();
  }
  s="ALTER TABLE ttd_treetypes ADD COLUMN spanish"+extra_str;
  if (!q.exec(s)) {
    throw OTCantUpdateDb();
  }
}
void  OTApplication::addSpanishContent(){QFile file;
  QString s;
  QSqlQuery q;
  QStringList queryList;
  qWarning(" dutch content");
  QString rcFile=":/update_base_content_sp.sql";
  file.setFileName(rcFile);
  file.open(QIODevice::ReadOnly | QIODevice::Text);
  s=QString::fromUtf8( file.readAll() );
  queryList=s.split(";");
  QProgressDialog progress(tr( "Initalizing database..." ),
			   tr( "Abort" ), 0,queryList.size(), 0);
  for (int i =0; i <queryList.size(); i++) {
    progress.setValue(i);
    qApp->processEvents();    
    if (!queryList[i].isEmpty()){
      QString tst =queryList[i];
      if (!q.exec(queryList[i])){
	qWarning() << queryList[i];
	throw OTCantUpdateDb();
      }
    }

  }
}
bool  OTApplication::addSpanish(){
  bool b=true;
  try{
    addSpanishStructure();
    qWarning("s_structure ok");
    addSpanishContent();
  }
  catch( OTCantUpdateDb){
    (void)QMessageBox::warning(0, tr("OT2"),
			       tr("Spanish data could not be added to the database.\n"
				  "Please contact the author of this program."),
			       QMessageBox::Ok);
    b=false;
  }
  return b;
}
