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
#ifndef OTICWIZARDPAGE2_H
#define OTICWIZARDPAGE2_H

#include <QWizardPage>
#include  <QLabel>
#include <QLineEdit>
#include <QProgressBar>
#include <QEvent>
#include <QString>
#include <QStringList>
#include <QList>

#include "otutils.h"
class OTIDummyEvent : public QEvent {
public :
  OTIDummyEvent():QEvent((Type)1060){}
  virtual ~OTIDummyEvent(){}
};
struct sMovedFile{
  QString m_OldName;
  QString m_NewName;
} ;

/**
   Do the import of the collection by copying the collection folders and the db

   @author A.Bertrand <alainbe@free.fr>
*/
class OTICWizardPage2 : public QWizardPage
{
  Q_OBJECT
  public:
  OTICWizardPage2(QWidget *parent = nullptr);

  ~OTICWizardPage2(); 
  virtual void initializePage ();
  /** set m_Cancel to true to stop the export when the cancel
      button is pushed. Called from 
      OTExportCollectionWizard::reject*/
  void stop();
  virtual bool isComplete()const ;
  TWizPageState getState();
protected :
  /** clean and delete any file or folder created by the wizard*/
  void rollBack();
  void customEvent(QEvent* e);
  /** save collection dir s*/
  void backupCollection();
  /** return true if every piece of the collection is in the same folder*/
  bool allInOneFolder();
  /** backup folder -tries 10 times to save it before throwing and exception*/
  void backupFolder(QString path);
  /** backup file -tries 10 times to save it before throwing and exception*/
  void backupFile(QString path); 
  /** copy without recursion the content of a folder*/
  void copyFolderContent(QString sourceDir,QString targetDir,QString msg);
  /** create folders and copy their content and copy the DB*/
  void copyCollection();
  QLabel* m_Messages;
  QProgressBar* m_Bar;
  QStringList m_RemoveFileList;
  QStringList m_RemoveDirList;
  QList<sMovedFile> m_MovedDir;
  QList<sMovedFile>m_MovedFile;
  bool m_Cancel;
  bool m_AllInOne;
  TWizPageState m_State; 

};

#endif
