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
#ifndef OTTREEVIEW_H
#define OTTREEVIEW_H

#include <otlistview.h>

/**
   A class which display a list of OTTreeSummary

   @author A.Bertrand
*/
class OTTreeView : public OTListView
{
  Q_OBJECT
  public:
  OTTreeView(QWidget *parent = nullptr);

  ~OTTreeView();
  bool canPrint();
  /** im dir is the directory of images, how is an enum
   * to precise how to manage the build*/
  virtual QString loadForHtml(QString imDir, QPrinter* pr=0, int colNum=1 );

public slots:
  virtual void newRecordSlot();
protected:
  virtual QString getSelectClause();
  virtual QString getFromClause();
  virtual QString getWhereClause();
  virtual QString getImDir();

  virtual QString getOrderClause();
  /** init specifically the navWidget with the good values*/
  virtual void initNavWidget();
  /** buildRecordWidget creates a widget for the current sql record */
  /* the widget should have background as its parent */
  /* this virtual must be implemented in the sub classes */
  virtual QWidget *buildRecordWidget(const QSqlQuery &q);

};

#endif
