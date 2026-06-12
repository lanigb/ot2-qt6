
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
#ifndef OTMAINWINDOW_H
#define OTMAINWINDOW_H


#include <QTranslator>
#include <QMainWindow>
#include <QActionGroup>
#include <QAction>
#include <QMenu>
#include <QTabWidget>
#include <QList>
#include <QMap>
#include <QMultiMap>
#include <QEvent>
//#include "ui_mainwind

/**
   @author A.Bertrand
*/

#include "otutils.h"

class OTTreeHistoryView;
class QToolButton;
class OTHtmlListView;
class OTTreeView;
class OTPicView;
class OTPotView;
class OTEventView;
class OTApplication;
class OTSheetList;
class OTSheetWidget;
class OTPotHistoryView;
class OTFullSizePicView;
class OTPotHistoryView;
class OTPicEvent;
class OTUpdateTreeHistoryEvent;
class OTPotHEvent;
class OTTreeEvent;
class OTEventDisplayView;

class OTMainWindow : public  QMainWindow
{
  friend class OTApplication;
  friend class OTECWizardPage2;
  Q_OBJECT
  public:
  OTMainWindow(QWidget *parent = nullptr,  Qt::WindowFlags flags = {});

  ~OTMainWindow();
  void transmitEvent(QEvent* e);
  /** check prefs and launch set-up wizard if one of the prefs is not set*/
  void checkPrefs();
  void updateSheetList();
  void updateEventTypes();
  void updateTreeTypes();
  void updatePictureTypes();
  /**launch a dialog to resize and export a picture*/
  void resizeAndExportPicture(int picId, bool useOriginal =true);

public slots:
  /** exits the application */
  void slotFileQuit();
  /** launch the print dialog*/
  void slotFilePrint();

  /** launch the export to Html routine*/
  void slotExportToHtml();
  /**launch the pref menu*/
  void slotMainPref();


  /**launch the config wizard*/
  void launchConfigWizard();
  /** recreate all the thumbnails*/
  void slotManageThumbnails();
  /** launch the export to removable media menu*/
  void exportToRemovableMediaSlot();
  /** launch the import to removable media menu*/
  void importFromRemovableMediaSlot();

  void slotSeeAbout();

  void slotSeeManual();
  /** load a tree history view in a new tab*/
  void treeHistoryNewTab( int recordId );
  /** load a pot history view in a new tab*/
  void potHistoryNewTab( int recordId );
  /** load a picture info in a new tab*/
  void picFullSizeNewTab( int recordId );
  /** open a event display view in a new tab*/
  void eventDisplayViewNewTab(int recordId);


  /** in fact manage species*/
  void slotAddSpecies();
  void slotManageTreeTypes();
  void slotManagePhotoTypes();
  void slotManageEventTypes();
  void slotManagePotShapes();
  void slotManageTreeStyles();

  void closeCurrentTab(bool );
  void closeCurrentTab();
  /* close the tab with the widget w after checking its type
     and removing it from the map it belongs to*/
  void closeView(QWidget* w);
  void newTreeSlot();
  void newPictureSlot();
  void newEventSlot();
  void newPotSlot();
  void runWizardSlot();
  void fileMenuShowSlot();
  void tabChangedSlot(int);
  void setCurrentTabName(QString newName );

  void newSheetSlot();
  void openSheetSlot( int sheetId );
  void setSheetMap( int sheetId,  OTSheetWidget* w );
  /** checks whether a pot history view should be updated when 
      a tree pic has been added or updated*/
  void potViewUpdateAfterPicUpdate(int treeId);


protected:
  virtual void resizeEvent ( QResizeEvent * event );
  /**checks whether show or not the right tab close button*/
  void updateCloseTabButton();
  /** return the list of the tree whose data should
   * be exported to html*/
  QList<int> getTreeIdList();
  void handlePicEvent (OTPicEvent* e);
  void handleTreeHistoryEvent(OTUpdateTreeHistoryEvent* e);
  void handlePotEvent(OTPotHEvent* e);
  void handleTreeEvent(OTTreeEvent* e);


  /** copy the images to the right folder to export
   * to HTML*/
  void exportPicturesForHtml(int picSize,QList<int> treeList,QString siteRoot );
  /** creates the html files for each exported tree*/

  void createHtmlFiles(QList<int> treeList,QString siteRoot,QString imgFile,bool useStyleSheet );

 
  void customEvent ( QEvent * event ) ;
  QTabWidget* m_TabWidget;
  int m_NFixedTabs;  ///< nombre d'onglets fixes non fermables

private:
  /**checks whether the app should launch the config wizard*/
  void checkConfig();
  /** initializes all QActions of the application */
  void initActions();
  /** initMenuBar creates the menu_bar and inserts the menuitems */
  void initMenuBar();

  QMap<int,OTSheetWidget*> m_SheetList;
  QMultiMap<int, OTTreeHistoryView*> m_HistoryList;
  QMultiMap<int, OTPotHistoryView*> m_PotViewList;
  QMultiMap<int, OTFullSizePicView*> m_PicViewList;
  QMultiMap<int,OTEventDisplayView*>m_EventDisplayViewList;
  /** file_menu contains all items of the menubar entry "File" */
  QMenu *pFileMenu;

  /** edit_menu contains all items of the menubar entry "Edit" */
  QMenu *pEditMenu;
  /** contains all the items of the menubar entry "Tools" */
  QMenu *pToolMenu;
  /** view_menu contains all items of the menubar entry "View" */
  QMenu *pViewMenu;
  /** view_menu contains all items of the menubar entry "Help" */
  QMenu *pHelpMenu;
  /** the window menu */
  QMenu *pWindowMenu;

  QMenu* pDatabaseMenu;

  QMenu* pBotanicalDataMenu;

  QToolBar *fileToolbar;
  QAction *fileQuit;
  QAction* filePrint;
  QAction* exportToHtml;
  QAction* closeTab;

  // QAction *editUndo;
  //     QAction *editCut;
  //     QAction *editCopy;
  //     QAction *editPaste;

  QAction* newTree;
  QAction* newPicture;
  QAction* newEvent;
  QAction* newPot;
  //#if !defined(Q_OS_MACX)
  QAction *mainPref;
  //#endif

  QAction *manageThumbnails;
  QAction *runWizard;
  QAction* exportToRemovableMedia;
  QAction* importFromRemovableMedia;

  QAction* seeManual;
  QAction* seeAbout;

  QAction *viewToolBar;
  QAction *viewStatusBar;

  QActionGroup *windowAction;
  QAction *windowNewWindow;
  QAction *windowTile;
  QAction *windowCascade;

  QAction *manageSpecies;
  QAction *managePhotoTypes;
  QAction *manageEventTypes;
  QAction *manageTreeTypes;
  QAction *managePotShapes;
  QAction *manageTreeStyles;

  QAction *newSheet;

#if !defined(Q_OS_MACX)
  QAction *helpAboutApp;
#endif
  QToolButton *m_CloseButton;
  bool m_ConnectSettingsSeemOk;
  OTTreeView*      m_TreeView;
  OTEventView*     m_EventView;
  OTPicView*       m_PicView;
  OTPotView*       m_PotView;
  OTSheetList* m_SheetView;

};




#endif
