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
#ifndef OTECWIZARDPAGE2_H
#define OTECWIZARDPAGE2_H

#include <QWizardPage>
#include <QLabel>
#include <QLineEdit>
#include <QProgressBar>
#include <QEvent>

#include "otutils.h"
class OTDummyEvent : public QEvent {
public :
  OTDummyEvent():QEvent((Type)1050){}
  virtual ~OTDummyEvent(){}
};

class OTExportCollectionWizard;

/**
   @author A.Bertrand <alainbe@free.fr>
*/
class OTECWizardPage2 : public QWizardPage
{
  Q_OBJECT
  public:
  OTECWizardPage2(QWidget *parent = nullptr);

  ~OTECWizardPage2();

  virtual void initializePage ();
  /** set m_Cancel to true to stop the export when the cancel
      button is pushed. Called from 
      OTExportCollectionWizard::reject*/
  void stop();
  virtual bool isComplete()const ;
  TWizPageState getState();
protected:
  /** clean and delete any file or folder created by the wizard*/
  void rollBack();
  void customEvent(QEvent* e);
  /** copy pictures for export to removable media*/
  void exportPictureForRmMedia(QString siteRoot);
  /**copy the db to the new site if the back end is sqlite*/
  void exportDbForRmMedia(QString siteRoot);
  /** create a new pref file*/
  void exportIniFileForRmMedia(QString siteRoot);
  /** create a folder wih the dll needed to run ot2*/
  void createRunFolderForRmMedia(QString siteRoot);
  
  /** copy without recursion the content of a folder*/
  void copyFolderContent(QString dirPath,QString siteRoot,QString msg);
  /** copy recursively the content of a folder*/
  void recursifCopyFolderContent(QString dirPath,QString localRoot);
  QLabel* m_Messages;
  QProgressBar* m_Bar;
  QStringList m_FileList;
  QStringList m_DirList;
  bool m_Cancel;
  TWizPageState m_State;



};

#endif
