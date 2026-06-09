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
#ifndef OTPREFDLG_H
#define OTPREFDLG_H

#include <QWidget>
#include <QDialog>

#include "otutils.h"
//#include "ui_basedialog.h"

/**
   Preference dialog for OT2

   @author A.Bertrand
*/

class OTDbPrefPane;
class OTPathPrefPane;
class QTabWidget;
class QPushButton;
class QHBoxLayout;
class QSpacerItem;
class OTResizingPref;
class OTMiscPrefPane;

class OTPrefDlg : public QDialog
{
  Q_OBJECT
  public:
  OTPrefDlg(QWidget *parent = nullptr );

  ~OTPrefDlg();
  OTDbPrefPane *dbPrefPane;
  OTPathPrefPane *pathPrefPane;
  OTResizingPref *resizingPane;
  OTMiscPrefPane *miscPrefPane;

  QTabWidget *tabWidget;


  QHBoxLayout* layout1;
  QPushButton* cancelButton;
  QPushButton* okButton;
  QSpacerItem* HSpace;
public slots:
  //call
  virtual void accept();
protected:
  void setupDbPane();
  void fillDbValues();
  void setupPathPane();
  void fillPathValues();

};

#endif
