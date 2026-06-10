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
#include <QTranslator>
#include <QImage>
#include <QDir>
#include <QMenuBar>
#include <QSettings>
#include <QSqlQuery>
#include <QVariant>
#include <algorithm>
#include <QToolButton>
#include <QList>
#include <QFileDialog>
#include <QFile>
#include <QProgressDialog>
#include <QStringList>
#include <QMessageBox>
#include <QTextStream>
#include <QFileInfo>
#include <QEvent>
#include <QSqlDatabase>


#include "otmainwindow.h"
#include "otutils.h"
#include "otdbprefpane.h"
#include "otapplication.h"
#include "otprefwizard.h"
#include "otlistview.h"
#include "otnavwidget.h"
#include "otprefdlg.h"
#include "ottreeview.h"
#include "otnewtreedlg.h"
#include "oteventview.h"
#include "otpicview.h"
#include "otpotview.h"
#include "ottreehistoryview.h"
#include "otpothistoryview.h"
#include "otfullsizepicview.h"
#include "otnewspeciesdlg.h"
#include "otneweventdlg.h"
#include "otnewpotdlg.h"
#include "otnewpicdlg.h"
#include "otexceptions.h"
#include "otabout.h"
#include "otmanual.h"
#include "othtmlexportdlg.h"
#include "otsheetwidget.h"
#include "otsheetlist.h"
#include "otpicupdateevent.h"
#include "otupdatetreehistoryevent.h"
#include "otupdatepothistoryevent.h"
#include "ottreeevent.h"
#include "otpothevent.h"
#include "oteventdisplayview.h"
#include "otexportcollectionwizard.h"
#include "otimportcollectionwizard.h"
#include "otresizingwizard.h"

using std::max;

OTMainWindow::OTMainWindow(QWidget *parent, Qt::WindowFlags flags)
  :  QMainWindow(parent, flags)
{
  setObjectName("MainWindow");
  //setupUi(this);
  setWindowTitle(tr("OT2 : free software for your bonsai collection"));

  initActions();
  initMenuBar();
  splitter= new QSplitter( this );
  leftTabWidget=new QTabWidget( this );
  leftTabWidget->setMinimumWidth( 310 );
  connect( leftTabWidget, SIGNAL( currentChanged ( int )),
	   this,  SLOT(leftTabChangedSlot(int) ) );
  rightTabWidget=new QTabWidget( this );
  connect( rightTabWidget, SIGNAL( currentChanged ( int )),
	   this,  SLOT(rightTabChangedSlot(int) ) );
  m_CloseButton= new QToolButton(rightTabWidget );
  m_CloseButton->setIcon( QIcon(":/close_tab.png" ) );
  rightTabWidget->setCornerWidget(m_CloseButton );
  connect( m_CloseButton,  SIGNAL( clicked( bool ) ), this, SLOT( closeCurrentTab( bool ) ) );
  m_TreeView= new OTTreeView( 0);
  m_TreeView->buildNavWidget();
  m_EventView=new OTEventView( 0 );
  m_EventView->buildNavWidget();
  m_PicView=new OTPicView( 0 );
  m_PicView->buildNavWidget();
  m_PotView= new OTPotView( 0 );
  m_PotView->buildNavWidget();
  m_SheetView = new OTSheetList( 0 );
  m_SheetView->makeConnections(this);
  //tabWidget->addChild( treeView ) );
  splitter->addWidget( leftTabWidget );

  splitter->addWidget( rightTabWidget );
  int leftTabWidth= 320 ;
  QList<int> list;
  list.append( leftTabWidth );
  list.append( width()-10  );
  splitter->setSizes( list );
  //     //splitter->setStretchFactor( 1, 2 );
  leftTabWidget->addTab( m_TreeView, tr( "Trees" ) );
  leftTabWidget->addTab( m_EventView, tr( "Events" ) );
  leftTabWidget->addTab( m_PicView, tr( "Pictures" ) );
  leftTabWidget->addTab( m_PotView, tr( "Pots" ) );
  leftTabWidget->addTab( m_SheetView, tr( "Botanical sheets" ) );
  m_TreeView->setFocus( Qt::OtherFocusReason );



}


OTMainWindow::~OTMainWindow()
{
  OTApplication* app=dynamic_cast<OTApplication*>(QApplication::instance());
  app->writeSettings();
  //qWarning( "not crashed here" );

}
void OTMainWindow::initMenuBar()
{
  ///////////////////////////////////////////////////////////////////
  // MENUBAR
  ///////////////////////////////////////////////////////////////////

  // menuBar entry pFileMenu
  pFileMenu=menuBar()->addMenu(tr("&File"));
  //pThisProgramMenu= menuBar()->addMenu(tr("This Program"));
  // newTreeView->addTo(pFileMenu);
  //     newEventView->addTo(pFileMenu);
  //     newPicView->addTo(pFileMenu);
  //     newPotView->addTo(pFileMenu);
  //     fileOpen->addTo(pFileMenu);
  //     fileClose->addTo(pFileMenu);
  //     pFileMenu->insertSeparator();
  //     fileSave->addTo(pFileMenu);
  //     fileSaveAs->addTo(pFileMenu);
  //     pFileMenu->insertSeparator();

  pFileMenu->addAction( filePrint );
  pFileMenu->addAction( exportToHtml );
  pFileMenu->addAction(exportToRemovableMedia);
  pFileMenu->addAction(importFromRemovableMedia);
  pFileMenu->addSeparator();
  pFileMenu->addAction( closeTab );
#if !defined(Q_OS_MACX)
  pFileMenu->addSeparator();
  connect( pFileMenu, SIGNAL( aboutToShow() ), this, SLOT( fileMenuShowSlot() ) );
  pFileMenu->addAction(fileQuit);//->addAction(pFileMenu);
  pFileMenu->addSeparator();
#endif

  // menuBar entry editMenu
  pEditMenu=menuBar()->addMenu(tr("&Edit"));
  pEditMenu->addAction( newTree );
  pEditMenu->addAction( newPicture );
  pEditMenu->addAction( newEvent );
  pEditMenu->addAction( newPot );
  pEditMenu->addSeparator();

//#if !defined(Q_OS_MACX)
  pEditMenu->addAction(mainPref);
//#endif
  //pEditMenu->addAction(addSpecies);
  //    pEditMenu->addAction(editFont);

  //     // menuBar entry viewMenu
  //     pViewMenu=new QMenu();
  //     //pViewMenu->setCheckable(true);
  //     pViewMenu->addAction(viewToolBar);
  //     //viewStatusBar->addAction(pViewMenu);

  // EDIT YOUR APPLICATION SPECIFIC MENUENTRIES HERE
  pToolMenu =menuBar()->addMenu(tr("&Tools"));
  pToolMenu->addAction(manageThumbnails);
  pToolMenu->addAction( runWizard );

  pDatabaseMenu=menuBar()->addMenu( tr( "Database" ) );
  pDatabaseMenu->addAction( manageSpecies );
  pDatabaseMenu->addAction( manageTreeTypes );
  pDatabaseMenu->addAction( manageEventTypes );
  pDatabaseMenu->addAction( managePhotoTypes );
  pDatabaseMenu->addAction( manageTreeStyles );
  pDatabaseMenu->addAction( managePotShapes );

  pHelpMenu=menuBar()->addMenu( tr( "&Help" ) );
  pHelpMenu->addAction( seeManual );
  pHelpMenu->addSeparator();
  pHelpMenu->addAction( seeAbout );

//#if defined(Q_OS_MACX)
 // EnableMenuCommand(NULL, kHICommandPreferences);
  //MenuRef appMenu = NULL;
  //if(GetIndMenuItemWithCommandID(NULL, kHICommandPreferences, 1, &appMenu, NULL) == noErr)
   // {
      //InsertMenuItemTextWithCFString(appMenu, CFStringCreateWithCString(NULL,(const char*)tr("About...").toUtf8(),kCFStringEncodingUTF8 ), 0, 0, kHICommandAbout);
     // InsertMenuItemTextWithCFString(appMenu, CFSTR("-"), 1, kMenuItemAttrDisabled, 0);
  //  }
//#endif
}
/** launch the export to removable media dlg*/
void   OTMainWindow::exportToRemovableMediaSlot(){
  OTExportCollectionWizard* w= new OTExportCollectionWizard(this);
  (void)w->exec();
}
/** launch the inmport to removable media dlg*/
void   OTMainWindow::importFromRemovableMediaSlot(){
  OTImportCollectionWizard* w= new OTImportCollectionWizard(this);
  (void)w->exec();
}

void OTMainWindow::initActions()
{
  QPixmap openIcon, saveIcon, newIcon, treeViewIcon, eventViewIcon,picViewIcon, potViewIcon;


  fileQuit = new QAction(tr("Exit"), this);
  fileQuit->setShortcut(tr("Ctrl+Q"));
  fileQuit->setStatusTip(tr("Quits the application"));
  fileQuit->setWhatsThis(tr("Exit\n\nQuits the application"));
  connect(fileQuit, SIGNAL(triggered()), this, SLOT(slotFileQuit()));

  closeTab = new QAction( tr( "Close tab" ), this );
  closeTab->setShortcut( tr( "Ctrl+W" ) );
  closeTab->setStatusTip( tr( "Close the current tab" ) );
  connect( closeTab,  SIGNAL(triggered()), this, SLOT(closeCurrentTab() ) );


  filePrint= new QAction( tr( "Print" ), this );
  filePrint->setShortcut(tr("Ctrl+P"));
  connect(filePrint, SIGNAL(triggered()), this, SLOT(slotFilePrint()));

  exportToHtml= new QAction( tr( "Export data to HTML" ), this );
  connect( exportToHtml, SIGNAL(triggered()), this, SLOT(slotExportToHtml() ) );
  exportToRemovableMedia =new QAction(tr("Export to removable media"),this);
  connect(exportToRemovableMedia,SIGNAL(triggered()),this,SLOT(exportToRemovableMediaSlot()));; 
importFromRemovableMedia =new QAction(tr("Import From removable media"),this);
 
  connect(importFromRemovableMedia,SIGNAL(triggered()),this,SLOT(importFromRemovableMediaSlot()));

  newTree =new QAction(tr("Add a tree"), this);
  newPicture=new QAction(tr("Add a picture"), this);
  newEvent=new QAction(tr("Add an event"), this);
  newPot=new QAction(tr("Add a pot"), this);
  connect( newTree, SIGNAL(triggered()), this, SLOT(newTreeSlot(  ) ) );
  connect( newPicture, SIGNAL(triggered()), this, SLOT(newPictureSlot(  ) ) );
  connect( newEvent, SIGNAL(triggered()), this, SLOT(newEventSlot(  ) ) );
  connect( newPot, SIGNAL(triggered()), this, SLOT(newPotSlot( ) ) );


  mainPref = new QAction(tr("Preferences..."), this);
#if !defined(Q_OS_MACX)
  mainPref->setStatusTip(tr("Sets the preferences of the application"));
  mainPref->setWhatsThis(tr("Sets the preferences of the application"));
#endif
#if defined (Q_OS_MACX)
	mainPref->setMenuRole(QAction::PreferencesRole);
#endif
  connect(mainPref, SIGNAL(triggered()), this, SLOT(slotMainPref()));


	
  //     editFont = new QAction(tr("Set Font..."), tr("&Set Font..."), 0, this);
  //     editFont->setStatusTip(tr("Sets the font of the application"));
  //     editFont->setWhatsThis(tr("Sets the font of the application"));
  //     connect(editFont, SIGNAL(triggered()), this, SLOT(slotEditFont()));

  manageThumbnails = new QAction(tr("Generate thumbnails"), this);
  manageThumbnails->setStatusTip(tr("Regenerate thumbnails of pictures in the database"));
  manageThumbnails->setWhatsThis(tr("Regenerate thumbnails of pictures in the database"));
  connect(manageThumbnails, SIGNAL(triggered()), this, SLOT(slotManageThumbnails()));

  // newTree= new QAction( tr( "New tree" ), this );
  //     newTree->setStatusTip( tr( "Add a new tree to the database" ) );
  //     newTree->setWhatsThis( tr( "Add a new tree to the database" ) );
  //     connect( newTree, SIGNAL( triggered() ) ,this, SLOT( newTreeSlot() ) );

  manageSpecies = new QAction( tr("Manage species list"), this);
  manageSpecies->setStatusTip(tr("Add and edit species of the database"));
  manageSpecies->setWhatsThis(tr("Add and edit species of the database"));
  connect(manageSpecies, SIGNAL(triggered()), this, SLOT(slotAddSpecies()));

  manageTreeTypes = new QAction( tr("Manage tree types"), this);
  manageTreeTypes->setStatusTip(tr("Add and edit tree types"));
  manageTreeTypes->setWhatsThis(tr("Add and edit tree types"));
  connect(manageTreeTypes, SIGNAL(triggered()), this, SLOT(slotManageTreeTypes()));



  managePhotoTypes = new QAction( tr("Manage picture types"), this);
  managePhotoTypes->setStatusTip(tr("Add and edit pictures types"));
  managePhotoTypes->setWhatsThis(tr("Add and edit pictures types"));
  connect(managePhotoTypes, SIGNAL(triggered()), this, SLOT(slotManagePhotoTypes()));

  manageEventTypes = new QAction( tr("Manage event types"), this);
  manageEventTypes->setStatusTip(tr("Add and edit event types"));
  manageEventTypes->setWhatsThis(tr("Add and edit event types"));
  connect(manageEventTypes, SIGNAL(triggered()), this, SLOT(slotManageEventTypes()));

  manageTreeStyles = new QAction( tr("Manage tree styles"), this);
  manageTreeStyles->setStatusTip(tr("Add and edit tree styles"));
  manageTreeStyles->setWhatsThis(tr("Add and edit tree styles"));
  connect(manageTreeStyles, SIGNAL(triggered()), this, SLOT(slotManageTreeStyles()));


  managePotShapes = new QAction( tr("Manage pot shapes"), this);
  managePotShapes->setStatusTip(tr("Add and edit pot shapes"));
  managePotShapes->setWhatsThis(tr("Add and edit pot shapes"));
  connect(managePotShapes, SIGNAL(triggered()), this, SLOT(slotManagePotShapes()));


  runWizard= new QAction( tr("Run setup wizard" ), this );
  connect( runWizard, SIGNAL( triggered() ), this, SLOT( runWizardSlot() ) );

  seeManual=new QAction( tr( "Read the manual..." ), this );
  connect( seeManual, SIGNAL( triggered() ), this,SLOT(slotSeeManual() ) );
  seeAbout=new QAction( tr( "About OT2..." ), this );
#if defined (Q_OS_MACX)
	seeAbout->setMenuRole(QAction::AboutRole);
#endif
  connect( seeAbout, SIGNAL( triggered() ), this,SLOT(slotSeeAbout() ) );


  // #if !defined(Q_OS_MACX)
  //     helpAboutApp = new QAction(tr("About"), tr("&About..."), 0, this);
  //     helpAboutApp->setStatusTip(tr("About the application"));
  //     helpAboutApp->setWhatsThis(tr("About\n\nAbout the application"));
  //     connect(helpAboutApp, SIGNAL(triggered()), this, SLOT(slotHelpAbout()));
  // #endif
}
void OTMainWindow::slotFileQuit(){
  OTApplication* app=dynamic_cast<OTApplication*>( qApp );
  if ( app ) {
    app->writeSettings();
  }
  OTApplication::instance()->quit();
  //qWarning( "no crash here2" );
}
void OTMainWindow::checkConfig(){

}
/**launch the config wizard*/
void OTMainWindow::launchConfigWizard(){

}

void OTMainWindow::slotMainPref(){
  OTPrefDlg pref;
  ( void )pref.exec();

}
void   OTMainWindow::checkPrefs(){
  //just for debug
  if (!OTUtils::dbConnected && !OTUtils::pathPrefs ){//|| !OTUtils::helpApps){
    //qWarning("checks pref");
    OTPrefWizard* w= new OTPrefWizard(0);
    ( void )w->exec() ;
  }
}

void OTMainWindow::resizeEvent ( QResizeEvent * event ){
  splitter->setGeometry( 0, 30, width(), height()-30);
  QWidget::resizeEvent(event);
}

void OTMainWindow::slotManageThumbnails()
{
  QSqlQuery query;
  QImage img, thumb;
  QString picPath, thumbPath, picName;
  //TO DO : progress bar
  query.exec("SELECT file_name FROM `ttd_photos` WHERE 1");
  while (query.next()) {
    picName=query.value(0).toString();
    thumbPath=OTUtils::thumbDir+"/"+"thu_"+picName;
    //qWarning() << thumbPath;
    QFile file(thumbPath);
    if (!file.open(QIODevice::ReadOnly)) {
      //the file can't be opened, let's make a thumbnail
      picPath=OTUtils::imDir+"/"+picName;
      //qWarning() << picPath;
      img.load(picPath);
      thumb=img.scaled(150,100,Qt::KeepAspectRatio,Qt::SmoothTransformation );
      thumb.save(thumbPath,"JPEG");
    }
  }
}



void OTMainWindow::treeHistoryNewTab( int recordId )
{
  OTTreeHistoryView* hView= new OTTreeHistoryView( recordId, 0 );
  m_HistoryList.insert( recordId, hView );
  hView->buildNavWidget();
  connect(hView, &OTTreeHistoryView::picFullSizeNewTabSig,
          this, &OTMainWindow::picFullSizeNewTab);
  //qWarning( "new tab created" );
  QString msg;
  OTUtils::getTreeName( recordId, msg );
  rightTabWidget->addTab( hView, msg );
  hView->loadPage();
  rightTabWidget->setCurrentWidget( hView );
  updateCloseTabButton();

}



void OTMainWindow::potHistoryNewTab( int recordId )
{
  OTPotHistoryView* hView= new OTPotHistoryView( recordId, 0 );
  hView->buildNavWidget();
  connect(hView, &OTPotHistoryView::picFullSizeNewTabSig,
          this, &OTMainWindow::picFullSizeNewTab);
  connect(hView, &OTPotHistoryView::treeHistoryNewTabSig,
          this, &OTMainWindow::treeHistoryNewTab);
  //qWarning( "new tab created" );
  m_PotViewList.insert( recordId, hView );
  QString msg;
  OTUtils::getPotName( recordId, msg );
  rightTabWidget->addTab( hView, msg );
  hView->loadPage();
  rightTabWidget->setCurrentWidget( hView );
  updateCloseTabButton();
}

void OTMainWindow::updateCloseTabButton()
{
  QString msg;
  msg.setNum( rightTabWidget->count() );
  //qWarning() << "tab num" + msg;
  if ( rightTabWidget->count()>0 ) {
    m_CloseButton->show() ;
  } else {
    m_CloseButton->hide();
  }
}

void OTMainWindow::closeCurrentTab(bool )
{
  closeView( rightTabWidget->currentWidget());
}

/* close the tab with the widget w after checking its type
   and removing it from the map it belongs to*/
void  OTMainWindow::closeView(QWidget* w){
  OTSheetWidget* sheet=dynamic_cast<OTSheetWidget*>(w);
  if ( sheet ) {
    //delete the view from the map
    int key =sheet->getSheetId();
    m_SheetList.remove( key );
  } else {
    OTTreeHistoryView* hView=dynamic_cast<OTTreeHistoryView*>(w);
    if ( hView ) {
      m_HistoryList.remove( hView->getRecordId() , hView );
    } else {
      OTFullSizePicView* fView=dynamic_cast<OTFullSizePicView*>(w);
      if ( fView ) {
	m_PicViewList.remove( fView->getRecordId(), fView ) ;
      } else {
	OTEventDisplayView* eView=dynamic_cast<OTEventDisplayView*>(w);
	if(eView){
	  m_EventDisplayViewList.remove(eView->getRecordId(),eView);
	} else {
	  OTPotHistoryView* pView= dynamic_cast<OTPotHistoryView*>(w);
	  if (pView){
	    m_PotViewList.remove(pView->getRecordId(),pView);
	  }
	}
      }
    }
  }

  delete w;//rightTabWidget->currentWidget();
  //rightTabWidget->removeTab( rightTabWidget->currentIndex() );
  updateCloseTabButton();

}

void OTMainWindow::picFullSizeNewTab( int recordId )
{
  QString s;
  QSqlQuery q;
  OTFullSizePicView* hView= new OTFullSizePicView(recordId, 0 );
  s.setNum( recordId );
  s="SELECT * FROM ttd_photos WHERE photoId='"+s+"'";
  if ( q.exec( s ) ) {

    q.next();
    rightTabWidget->addTab( hView, q.value( 6 ).toString()  );
    rightTabWidget->setCurrentWidget( hView );
    m_PicViewList.insert( recordId, hView );
    updateCloseTabButton();
  }
}

void OTMainWindow::slotAddSpecies()
{
  OTNewSpeciesDlg myDlg(this ) ;
  //myDlg.makeConnections();
  ( void )( myDlg.exec() );
}

void OTMainWindow::newTreeSlot()
{
  OTNewTreeDlg  myDlg(  OTNewTreeDlg::NewTree , this );
  (void)myDlg.execAndProceed();
  //  ) {
  //     m_TreeView->m_NavWidget->incRange();
  //     m_TreeView->loadPage();
  //   }
}

void OTMainWindow::newPictureSlot()
{
  OTNewPicDlg  myDlg;
  (void) myDlg.execAndProceed();
  // ) ) {
  //     m_PicView->m_NavWidget->incRange();
  //     m_PicView->loadPage();
  //   }
}

void OTMainWindow::newEventSlot()
{
  OTNewEventDlg  myDlg;
  (void)  myDlg.execAndProceed();
  // ) {
  //     m_EventView->m_NavWidget->incRange();
  //     m_EventView->loadPage();
  //   }
}

void OTMainWindow::newPotSlot()
{
  OTNewPotDlg  myDlg;
  (void) myDlg.execAndProceed();
  //  ) {
  //     m_PotView->m_NavWidget->incRange();
  //     m_PotView->loadPage();
  //   }
}

void OTMainWindow::runWizardSlot()
{
  OTPrefWizard myDlg( this );
  if ( myDlg.exec() ) {
    //do my stuff
  }
}

void OTMainWindow::fileMenuShowSlot()
{
  //enable print menu or not
  QWidget* w,  *me;
  OTSheetWidget* sw=0;
  OTListView* lw=0;
  me= this ;
  w=QApplication::focusWidget();
  if ( w!=0 ) {
    do {
      lw= dynamic_cast<OTListView*>( w );
      if ( lw !=0 ) {
	//qWarning( "list view has focus" );
	break;
      }
      sw=dynamic_cast<OTSheetWidget*>(w);
      if (sw !=0){
	break;
      }
      if ( w==this ) {
	//qWarning( "main window has focus" );
	break;
      }

      w= dynamic_cast<QWidget*>(  w->parent() );
    }while ( w!=me && w!=lw && w!=0 );
  }

  if ( lw!=0 ) {
    filePrint->setEnabled( lw->canPrint() );
  } else if (sw!=0){
    filePrint->setEnabled(sw->canPrint());}
  else {
    filePrint->setEnabled( false );
  }

  // enable close tab or not
  closeTab->setEnabled( rightTabWidget->count()>0 );
}
void OTMainWindow::slotFilePrint()
{
  QWidget* w,  *me;
  OTListView* lw=0;
  OTSheetWidget* sw=0;
  me= this ;
  w=QApplication::focusWidget();
  if ( w!=0 ) {
    do {
      lw= dynamic_cast<OTListView*>( w );
      if ( lw !=0 ) {
	//qWarning( "list view has focus" );
	break;
      }
      sw =dynamic_cast<OTSheetWidget*>(w);
      if (sw!=0){
	break;
      }
      if ( w==this ) {
	//qWarning( "main window has focus" );
	break;
      }

      w= dynamic_cast<QWidget*>(  w->parent() );
    }while ( w!=me && w!=lw && w!=0 );
  }

  if ( lw!=0 ) {
    lw->doPrint() ;
  } else if (sw!=0){
    sw->doPrint();
  }
}

void OTMainWindow::rightTabChangedSlot(int index)
{
  QWidget* w= rightTabWidget->currentWidget();
  if ( w!=0 ) {
    w->setFocus( Qt::OtherFocusReason );
  }
}

void OTMainWindow::leftTabChangedSlot( int index ) {
  QWidget* w= leftTabWidget->currentWidget();
  if ( w!=0 ) {
    w->setFocus( Qt::OtherFocusReason );
  }
}

void OTMainWindow::slotExportToHtml()
{
  OTHtmlExportDlg dlg(this );
  QString fileName, backGround;
  backGround="";
  QString orig,  copy;
  bool useSheet=false;
  if ( dlg.exec() == QDialog::Accepted ) {
    try{
      fileName=dlg.m_DirPath->text();
      if (dlg.m_UseImg->isChecked() ) {
	orig=dlg.m_ImgPath->text();
	QFileInfo info( orig );
	copy=fileName+"/"+info.fileName();
	backGround=" style=\"background-image: url(./"+info.fileName()+")\"";

	if ( !QFile::copy( orig, copy ) ) {
	  throw fileException();
	}
      }
      if ( dlg.m_UseStyleSheet->isChecked() ) {
	orig=dlg.m_StyleSheetPath->text();
	copy=fileName+"/style.css";
	useSheet=true;
	if ( !QFile::copy( orig, copy ) ) {
	  throw fileException();
	}
      }


      QFileInfo info( fileName );
      if (info.exists()&& info.isWritable ()){

	QList<int> treeList=getTreeIdList();
	exportPicturesForHtml( dlg.m_PicSize->value(), treeList,fileName );
	createHtmlFiles( treeList, fileName,backGround,useSheet );
	QString msg=tr("Exportation to html ended with success");
	(void) QMessageBox::information(this, tr("Success"),msg,
					QMessageBox::Ok);
      } else {
	throw fileException();
      }
    }

    catch (fileException  ) {
      QString msg=tr("At least one directory or file could not be created");
      msg+=tr("Check that you have read and write  \n access to the directory");
      (void) QMessageBox::critical(this, tr("Can't create directory"),msg,
				   QMessageBox::Ok);
    }
    catch (userCancel ) {
      QString msg=tr("The user cancelled the process.");
      msg+=tr("It is almost certain that the web pages obtained are inconsistent");
      (void) QMessageBox::critical(this, tr("User cancel"),msg,
				   QMessageBox::Ok);

      //to be done later
    }
  }
}



QList<int> OTMainWindow::getTreeIdList()
{
  QString s;
  QSqlQuery q;
  QList<int> result;
  s="SELECT treeId FROM ttd_trees";
  if ( q.exec( s ) ) {
    while ( q.next() ) {
      result.append( q.value( 0 ).toInt() );
    }
  } else {

    qWarning( "this query should not fail" );
    throw OTUnknowDbErr();

  }
  return result;
}


void OTMainWindow::exportPicturesForHtml(int picSize,QList<int> treeList,QString siteRoot )
{
  QDir dir(siteRoot ) ;
  QString msg;
  QStringList thuList, picList;
  QImage img, red;
  msg.setNum( treeList.size() );
  //qWarning() << " tree num "+msg;
  QString thumbDir,  imDir;
  thumbDir= siteRoot+tr( "/thumbnails" );
  imDir=siteRoot+tr( "/images" );
  if (! dir.mkpath(thumbDir ) ) {
    throw fileException();
  }
  if (! dir.mkpath(imDir ) ) {
    throw fileException();
  }
  //qWarning( "directory created" );
  QProgressDialog progress(tr( "Copying picture files..." ),
			   tr( "Abort Copy" ), 0,treeList.size(), this);

  for ( int i=0;i<treeList.size();i++ ) {
    progress.setValue(i);
    qApp->processEvents();

    QString s;
    QSqlQuery q;
    s.setNum( treeList[i] );
    s="SELECT file_name FROM ttd_photos WHERE (kind='1' AND refId='"+s+"' )";
    if ( q.exec( s ) ) {
      while ( q.next() ) {
	QString orig,  copy;
	bool ok=true;
	orig=OTUtils::imDir+"/"+ q.value(0 ).toString();
	img= QImage(orig);
	// save original
	copy=imDir+"/"+ q.value(0 ).toString();
	if ( !img.save( copy ) ) {
	  ok=false;
	}
	red=img.scaled( picSize, picSize, Qt::KeepAspectRatio,Qt::SmoothTransformation);
	copy=imDir+"/red_"+ q.value(0 ).toString();
	if (!red.save(copy)){
	  ok=false;
	}
	if (! ok){
	  picList.append(  q.value(0 ).toString() );
	}
	  
	orig=OTUtils::thumbDir+"/thu_"+ q.value(0 ).toString();
	copy=thumbDir+"/thu_"+ q.value(0 ).toString();
	if ( !QFile::copy( orig, copy ) ) {
	  thuList.append("thu_"+q.value(0 ).toString() );
	}
      }
    } else {
      throw OTUnknowDbErr();
    }
    if (progress.wasCanceled()) {
      throw userCancel();
    }


  }
  msg="";
  if ( picList.size()>0 ) {
    for ( int j=0;j<picList.size();j++ ) {
      msg+= " "+picList[j];
    }
    QString adv=tr( "The following pictures were missing. \n" );
    adv+=tr( "Try to find them, copy them in OT2 image directory \n" );
    adv+=tr( "and run this wizard again. \n" );
    adv+tr( "Missing pictures : " )+msg;
    (void) QMessageBox::critical(this, tr("Missing pictures"),msg,
				 QMessageBox::Ok);


  }
  msg="";
  if ( thuList.size()>0 ) {
    for ( int j=0;j<thuList.size();j++ ) {
      msg+= " "+thuList[j];
    }
    QString adv=tr( "The following thumbnails were missing. \n" );
    adv+=tr( "Check that their original pictures are present \n" );
    adv+=tr("Choose \"generate thumbnails\"in the tool menu and run this wizard again. \n" );
    adv+tr( "Missing thumbnails : " )+msg;
    (void) QMessageBox::critical(this, tr("Missing thumbnails"),msg,
				 QMessageBox::Ok);


  }
}

void OTMainWindow::createHtmlFiles(QList<int> treeList,QString siteRoot,QString imgFile,bool useStyleSheet )
{
//  QProgressDialog progress(tr( "Creating HTML files..." ),
//			   tr( "Abort Process" ), 0,treeList.size()+1, this);
//  progress.setValue(0);
//  qApp->processEvents();
//  QString rcFile=":/header.htm";
//  QFile file(rcFile);
//  file.open(QIODevice::ReadOnly | QIODevice::Text);
//  QString head=QString::fromUtf8( file.readAll() );
//  QString title;
//  QString s=head;
//  file.close();
//  s+="<title>"+tr("Index of bonsai collection" )+"</title> \n ";
//  if ( useStyleSheet ) {
//    s+="<style type=\"text/css\" media=\"all\">@import \"./style.css\";</style>\n";
//
//  }
//
//  s+=" </head>\n";
//  if (imgFile.isEmpty()){
//    s+="<body>";
//  } else {
//  s+="<body "+  imgFile+"\"> ";
//  }
//
//  s+=m_TreeView->loadForHtml( siteRoot+tr( "/thumbnails" ), 0, 4 );
//  s+="<div style=\"text-align: right;\"><small><small><small><small><small></small></small></small><a href=\"http://otetsudaiqt.sourceforge.net\">made with OT2 </a></small></small></div>";
//
//  s+="</body></html>";
//  QFile data(siteRoot+"/index.htm");
//  if (data.open(QFile::WriteOnly | QFile::Truncate)) {
//    data.write(s.toUtf8() );
//  }
//
//  for ( int i=0;i<treeList.size();i++ ) {
//    s=head;
//    progress.setValue(i+1);
//    qApp->processEvents();
//    OTUtils::getTreeName(  treeList[i], title );
//    s+="<title>"+title+"</title> \n";
//    if ( useStyleSheet ) {
//      s+="<style type=\"text/css\" media=\"all\">@import \"./style.css\";</style>\n";
//
//    }
//
//    s+="</head>";
//    s+="<body "+imgFile+">";
//    OTTreeHistoryView* view = new OTTreeHistoryView( treeList[i], 0 );
//    s+=view->loadForHtml( siteRoot+tr( "/images" ) );
//
//    s+="<div style=\"text-align: right;\"><small><small><small><small><small></small></small></small><a href=\"http://otetsudaiqt.sourceforge.net\">made with OT2 </a></small></small></div>";
//    s+="</body></html>";
//    delete view;
//    if (progress.wasCanceled()) {
//      throw userCancel();
//    }
//    QFile page( siteRoot+"/"+title+".htm" );
//    if (page.open(QFile::WriteOnly | QFile::Truncate)) {
//      page.write(s.toUtf8() );
//    }else {
//      QString adv;
//      qWarning() << "file_name " << (siteRoot+"/"+title+".htm");
//      OTUtils::getTreeName(  treeList[i],adv );
//      qWarning() << " tree problem " << adv << s;
//      throw fileException();
//    }
//  }
}

void OTMainWindow::slotSeeAbout()
{
  OTAbout*  ab= new OTAbout(this );
  ab->show();
}

void OTMainWindow::slotSeeManual()
{
  OTManual* manual = new OTManual;
  manual->show();

}

void OTMainWindow::setCurrentTabName(QString newName )
{
  int index= rightTabWidget->currentIndex();
  rightTabWidget->setTabText(index, newName );
}

void OTMainWindow::closeCurrentTab()
{
  closeCurrentTab( true );
}

void OTMainWindow::slotManageTreeTypes()
{
  OTNewSpeciesDlg myDlg(this,kEditTrees ) ;
  ( void )( myDlg.exec() );
}

void OTMainWindow::slotManagePhotoTypes()
{
  OTNewSpeciesDlg myDlg(this,kEditPictures ) ;
  ( void )( myDlg.exec() );
}

void OTMainWindow::slotManageEventTypes()
{
  OTNewSpeciesDlg myDlg(this,kEditEvents ) ;
  ( void )( myDlg.exec() );
}

void OTMainWindow::slotManagePotShapes()
{
  OTNewSpeciesDlg myDlg(this,kEditPotShapes ) ;
  ( void )( myDlg.exec() );
}

void OTMainWindow::slotManageTreeStyles()
{
  OTNewSpeciesDlg myDlg(this,kEditTreeStyles ) ;
  qWarning("manage tree styles triggered");
  ( void )( myDlg.exec() );
}

void OTMainWindow::openSheetSlot( int sheetId )
{
  OTSheetWidget* hView;
  if ( m_SheetList.contains( sheetId ) ) {
    hView=m_SheetList.value( sheetId );
    qWarning( "contains sheet" );
  } else {
    hView = new OTSheetWidget( sheetId );
    m_SheetList.insert( sheetId, hView );
    QString s;
    QSqlQuery q;
    s.setNum( sheetId );
    s="SELECT speciesId FROM ttd_bdata WHERE sheetId="+s;
    if ( q.exec( s ) && q.next() ) {
      int spId= q.value( 0 ).toInt();
      OTUtils::getSpeciesFullName( spId, s );
    } else {
      s=tr( "unknown species" ) ;
      qWarning( "species name not found" );
    }
    rightTabWidget->addTab( hView,s );

    hView->init();
  }
  rightTabWidget->setCurrentWidget( hView );
  updateCloseTabButton();
}

void OTMainWindow::newSheetSlot()
{
  qWarning( "new sheet slot" );
  OTSheetWidget* hView= new OTSheetWidget;
  rightTabWidget->addTab( hView, tr( "New botanical sheet" ) );
  rightTabWidget->setCurrentWidget( hView );
  connect( hView, SIGNAL( setSheetMap( int,  OTSheetWidget* ) ), this, SLOT( setSheetMap( int, OTSheetWidget* ) ) );
  hView->init();
  updateCloseTabButton();
}

void OTMainWindow::setSheetMap( int sheetId, OTSheetWidget* w )
{

}

void OTMainWindow::updateSheetList()
{
  m_SheetView->load();
}

void OTMainWindow::updateEventTypes()
{
  //m_EventView->
}

void OTMainWindow::updateTreeTypes()
{
  QComboBox* box= m_TreeView->m_NavWidget->getWhatBox();
  OTUtils::insertTreeType( box );
}

void OTMainWindow::updatePictureTypes()
{
  QComboBox* box= m_PicView->m_NavWidget->getWhatBox();
  OTUtils::insertPhotoTypeChoice( box );
}

void OTMainWindow::customEvent( QEvent * event )
{
  OTPicEvent* pEvent= dynamic_cast<OTPicEvent*>(event);
  if (pEvent){
    handlePicEvent(pEvent);
  } else {
    OTUpdateTreeHistoryEvent* eEvent=dynamic_cast< OTUpdateTreeHistoryEvent*>(event);
    if (eEvent){
      handleTreeHistoryEvent(eEvent);
    } else {
      OTTreeEvent* tEvent=dynamic_cast<OTTreeEvent*>(event);
      if (tEvent){
	handleTreeEvent(tEvent);
      } else {
	OTPotHEvent* ptEvent=dynamic_cast<OTPotHEvent*>(event);
	if (ptEvent){
	  handlePotEvent(ptEvent);
	} else {
	  qWarning("unknown event class in OTMainWindow::customEvent");
	}
      }
    }
  }
}

void OTMainWindow::transmitEvent(QEvent* e){
  customEvent( e );
} 
void OTMainWindow::handlePicEvent (OTPicEvent* e)
{   
  QString t;  
  t.setNum(e->type());   
  qWarning() << "type of event " +t;  
  switch( e->type()) {   
  case  1001 : {     //pic update event    
    qWarning( "pic update event" );     QString bv;    
    bv.setNum((int)e->picType());     qWarning() << "pic type in event"+bv;     
    //update every pic full size view    
    QList<OTFullSizePicView*>fViewList= m_PicViewList.values(e->targetId());    
    for (int i = 0; i < fViewList.size(); ++i){      
      fViewList.at(i)->update();     }     
    switch (e->picType()){     
    case kTreePicType : {       //update tree history views       
      qWarning("kTreePicType");       
      QList<OTTreeHistoryView*> hViewList=m_HistoryList.values(e->targetId());
      QString msg;      
      msg.setNum(hViewList.size());       
      qWarning() << "number of pages "+msg;       
      for (int i = 0; i < hViewList.size(); ++i){
	hViewList.at(i)->loadPage();       }       
      //check whether somesummaries should be reloaded      
      m_TreeView->checkItems(e->targetId());       
      //check whether some pot view history should be reloaded      
      potViewUpdateAfterPicUpdate(e->targetId());
    }       break;  
    case kPotPicType :       
      { 	qWarning(" kPotPicType");
	QList<OTPotHistoryView*>pViewList=
	  m_PotViewList.values(e->targetId()); 	
	for (int i = 0; i <pViewList.size(); ++i){ 
	  pViewList.at(i)->loadPage(); 	}
	//check whether some summaries should be reloaded
	m_PotView->checkItems(e->targetId());
      }
      break;
    default:
      qWarning("default");
    }
  }
    break;
  case  1002 :
    {	
      // delete pic

      //reload picView
      m_PicView->loadPage();
    
      //delete every pic full size view

      QList<OTFullSizePicView*>fViewList= m_PicViewList.values(e->targetId());
      for (int i = 0; i < fViewList.size(); ++i){
	closeView(fViewList.at(i));          ;
      }

      switch (e->picType()){
      case kTreePicType : {

	//update tree history views

	qWarning(" kTreePicType");
	QList<OTTreeHistoryView*> hViewList= m_HistoryList.values(e->targetId());
	QString msg;
	msg.setNum(hViewList.size());
	qWarning() << "number of pages " +msg;
	for (int i = 0; i < hViewList.size(); ++i){
	  hViewList.at(i)->loadPage();
	}
	//check whether some summaries should be reloaded
	m_TreeView->checkItems(e->targetId());
	//check whether some pot view history should be reloaded
	potViewUpdateAfterPicUpdate(e->targetId());
      }
	break;
      case kPotPicType :
	{
	  qWarning(" kPotPicType");
	  QList<OTPotHistoryView*>pViewList= m_PotViewList.values(e->targetId());
	  for (int i = 0; i < pViewList.size(); ++i){
	    pViewList.at(i)->loadPage();
	  }
	}//check whether some summaries should be reloaded
	m_PotView->checkItems(e->targetId());
	break;
      default:
	qWarning("default");
	break;
      }
    }
    
  case  1003 : {
    int incStep=0;
    //this is an a picAdd event
    qWarning("picAdd event");
    OTPicAddEvent* aEvent= dynamic_cast<OTPicAddEvent*>(e);    
    if (aEvent){
      incStep=aEvent->picNum();
      m_PicView->incNav(incStep);
      m_PicView->loadPage();

      switch (e->picType()){
      case kTreePicType : {

	//update tree history views

	qWarning(" kTreePicType");
	QList<OTTreeHistoryView*> hViewList= m_HistoryList.values(e->targetId());
	QString msg;
	msg.setNum(hViewList.size());
	qWarning() << "number of pages " +msg;
	for (int i = 0; i < hViewList.size(); ++i){
	  //hViewList.at(i)->incNav(incStep);
	  hViewList.at(i)->loadPage();
	}
	//check whether some summaries should be reloaded
	m_TreeView->checkItems(e->targetId());	
	//check whether some pot view history should be reloaded
	potViewUpdateAfterPicUpdate(e->targetId());
      }
	break;
      case kPotPicType :
	{
	  qWarning(" kPotPicType");
	  QList<OTPotHistoryView*>pViewList= m_PotViewList.values(e->targetId());
	  for (int i = 0; i < pViewList.size(); ++i){
	    //pViewList.at(i)->incNav(incStep);
	    pViewList.at(i)->loadPage();
	  }
	  //check whether some summaries should be reloaded
	  qWarning("potview...checking items");
	  m_PotView->checkItems(e->targetId());
	}
	break;
      default:
	qWarning("default -in 1003 ");
      }
    }
  }
  default:
    qWarning("default- in handle pic event");  
  }
  
}
void OTMainWindow::handleTreeHistoryEvent(OTUpdateTreeHistoryEvent* e)
{
  switch(e->type()){
  case 1011 :
    {
      //update event to a tree
      //update tree history views
      QList<OTTreeHistoryView*>hViewList=m_HistoryList.values(e->treeId());
      for (int i = 0; i < hViewList.size(); ++i){
	hViewList.at(i)->loadPage();
      }
      m_EventView->loadPage();
      //update opened event display view
      QList<OTEventDisplayView*> eViewList =m_EventDisplayViewList.values(e->eventId());
      for (int i =0; i <eViewList.size();i++){
	eViewList.at(i)->fillValues();
      }
      break;
    }
  case 1012 :
    {
      //delete one event
      QList<OTTreeHistoryView*>hViewList=m_HistoryList.values(e->treeId());
      for (int i = 0; i < hViewList.size(); ++i){
	hViewList.at(i)->loadPage();
      }
      m_EventView->loadPage();
      //close opened event display view
      QList<OTEventDisplayView*> eViewList =m_EventDisplayViewList.values(e->eventId());
      for (int i =0; i <eViewList.size();i++){
	closeView(eViewList.at(i));
      }
      break;
    }
  case 1013 :
    {
      //add one or several events
      OTAddTreeEventEvent* aEvent=dynamic_cast<OTAddTreeEventEvent*>(e);
      m_EventView->incNav(aEvent->eventNum());
      for (int j=0; j <aEvent->eventNum();j++)
	{
	  //
	  QList<OTTreeHistoryView*>hViewList=m_HistoryList.values(aEvent->targetAt(j));
	  for (int i = 0; i < hViewList.size(); ++i){
	    hViewList.at(i)->loadPage();
	  }
	}
    }
    break;
  default :
    qWarning("default in switch");
  }
}

void OTMainWindow::handlePotEvent(OTPotHEvent* e)
{
  qWarning("handling pot event");
  if (e->type()==1031){
    qWarning("adding pot event");
    // add event nothing much to do
    m_PotView->incNav(1);
    m_PotView->loadPage();
  } else if (e->type() == 1032){
    qWarning("updating pot event");
    //update event
    //look opened pot history view
    QList<OTPotHistoryView*> pViewList=m_PotViewList.values(e->potId());
    for ( int i=0; i<pViewList.size();i++){
      pViewList.at(i)->loadPage();
      qWarning("found out one");
    }
    m_PotView->checkItems(e->potId());
  } else if( e->type() == 1033){
    qWarning("deleting pot event");
    //delete event
    OTDelPotHEvent* delEvent= dynamic_cast<OTDelPotHEvent*>(e);
    //first close pot history view for this pot
    QList<OTPotHistoryView*> pViewList=m_PotViewList.values(delEvent->potId());
    for (int i = 0; i < pViewList.size(); ++i){
      closeView(pViewList.at(i));
    }
    //then  closes the fullsize pic view for this pot
    for (int j=0; j<delEvent->picNum();j++){
      QList<OTFullSizePicView*>fViewList=m_PicViewList.values(delEvent->picIdAt(j));
      for (int i = 0; i < fViewList.size(); ++i){
	closeView(fViewList.at(i));
      }
    }
    if (delEvent->picNum()>0){
      //some pics deleted
      m_PicView->loadPage();
    }
    //by the way update the potview
    m_PotView->loadPage();
    //and finally update tree history views where it might appear
    for (int j=0; j<delEvent->treeNum();j++){
      QList<OTTreeHistoryView*>hViewList=m_HistoryList.values(delEvent->treeIdAt(j));
      for (int i = 0; i < hViewList.size(); ++i){
	hViewList.at(i)->loadPage();
      }
    }
  }					             
}
void OTMainWindow::handleTreeEvent(OTTreeEvent* e)
{
  if (e->type()==1021){
    //add event. Nothing much to do
    m_TreeView->incNav(1);
    m_TreeView->loadPage();
  } else if (e->type() == 1022) {
    //basic data of a tree has changed
    //first get all the opened tree history view
    QList<OTTreeHistoryView*> hViewList= m_HistoryList.values(e->treeId());
    //get tree name
    QString newName;
    OTUtils::getTreeName(e->treeId(),newName);
    for (int i = 0; i < hViewList.size(); ++i){
      // set tab title to new value
      int index= rightTabWidget->indexOf(hViewList.at(i));
      rightTabWidget->setTabText(index,newName);
      // call fillValues for each top widget
      //hViewList.at(i)->updateTopWidget();
    }
  }  else if (e->type()==1023){
    OTDeleteTreeEvent* delEvent=dynamic_cast<OTDeleteTreeEvent*>(e);
    // first close the history views for this tree
    QList<OTTreeHistoryView*> hViewList= m_HistoryList.values(delEvent->treeId());
    for (int i = 0; i < hViewList.size(); ++i){
      closeView(hViewList.at(i));
    }
    //next close the fullsizepic view for this tree
    for (int j=0; j<delEvent->picNum();j++){
      QList<OTFullSizePicView*>fViewList=m_PicViewList.values(delEvent->picIdAt(j));
      for (int i = 0; i < fViewList.size(); ++i){
	closeView(fViewList.at(i));
      }
    }
    if (delEvent->picNum()>0){
      //some pics deleted
      m_PicView->loadPage();
    }
    //next closes the event opened for this tree
    for (int j=0; j<delEvent->eventNum();j++){
      QList<OTEventDisplayView*>eViewList=m_EventDisplayViewList.values(delEvent->picIdAt(j));
      for (int i = 0; i < eViewList.size(); ++i){
	closeView(eViewList.at(i));
      }
    }
    if (delEvent->eventNum()>0){
      //some events deleted
      m_EventView->loadPage();
    }
    m_TreeView->loadPage();
    // Fix-me : no update on pot history view					        
  }
}

void OTMainWindow::eventDisplayViewNewTab(int recordId)
{
  QString s;
  QSqlQuery q;
  OTEventDisplayView* eView= new OTEventDisplayView(recordId, 0 );
  eView->fillValues();
  s.setNum( recordId );
  rightTabWidget->addTab( eView, tr("Event : ")+s  );
  rightTabWidget->setCurrentWidget( eView );
  m_EventDisplayViewList.insert( recordId, eView );
  updateCloseTabButton();
}


void OTMainWindow::potViewUpdateAfterPicUpdate(int treeId){
  QString s;
  QSqlQuery q;
  s.setNum(treeId);
  s="SELECT potId FROM ttd_potevents WHERE treeId='"+s+"'";
  if (q.exec(s)){
    while (q.next()){
      QList<OTPotHistoryView*> pViewList=m_PotViewList.values(q.value(0).toInt());
      for ( int i=0; i<pViewList.size();i++){
	pViewList.at(i)->loadPage();
      }
    }
  }
}


/**launch a dialog to resize and export a picture*/
void OTMainWindow::resizeAndExportPicture(int picId,bool useOriginal)
{
  OTResizingWizard dlg(picId, useOriginal, this);
  (void)dlg.exec();
}
 
