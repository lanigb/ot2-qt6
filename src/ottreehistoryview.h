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
#ifndef OTTREEHISTORYVIEW_H
#define OTTREEHISTORYVIEW_H

#include "otutils.h"
#include "otlistview.h"


/**
   A class to display a tree history.

   @author A.Bertrand <alainbe@free.fr>
*/
class OTListViewItem;
class OTTreeHistoryView : public OTListView
{
  Q_OBJECT
  public:
  OTTreeHistoryView(int treeId, QWidget* parent);

  ~OTTreeHistoryView();
  virtual void buildNavWidget();
  virtual bool canPrint();
  void updateTopWidget();
  int getRecordId();



protected:
  virtual OTListViewItem* buildTopWidget();
  virtual QString getQuerySentence();
  virtual void resizeEvent( QResizeEvent * event );
  virtual QString getSelectClause();
  virtual QString getOrderClause();
  virtual QString getWhereClause();
  virtual QString getSelectClause1();
  virtual QString getSelectClause2();
  virtual QString getWhereClause1();
  virtual QString getWhereClause2();

  /** init specifically the navWidget with the good values*/
  virtual void initNavWidget();
  /** countTotalRecords recomputes the total number of records
      retrieved with unlimited query */
  virtual int countTotalRecords();
  /** returns the number of records of the count query s*/
  int countResults( QString s );
  /** buildRecordWidget creates a widget for the current sql record */
  /* the widget should have background as its parent */
  /* this virtual must be implemented in the sub classes */
  virtual QWidget* buildRecordWidget(const QSqlQuery &q);
  /** build record widget checks wether this is the last page
   * of the history, if so, it call returnBottomWidget*/
  virtual OTListViewItem* buildBottomWidget();
  /** returnBottomWidget ALWAYS return a widget that shows
   * the event do do for this tree*/
  virtual OTListViewItem* returnBottomWidget();
  int m_RecordId;
  QList<OTTreePeriod>m_TreeAncestors;

};

#endif
