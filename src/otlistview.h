/***************************************************************************
 *  Copyright (C)(C) 2004 by Jean-Christophe Godart  jc@freesoft.be
 *  Copyright (C) 2005 by A.Bertrand                                      *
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
#ifndef OTLISTVIEW_H
#define OTLISTVIEW_H

#include <QWidget>
#include <QSqlQuery>
#include <QScrollArea>
#include <QVBoxLayout>
#include "otflowlayout.h"
#include <QList>
#include <QPrinter>


class OTAbstractNavWidget;
class QPushButton;
class OTMainWindow;
class OTListViewItem;
class QPrinter;
/**
   The base class of any widget in the tabview.

   @author Jean-Christophe Godart,
   modified A.Bertrand 2005
*/
class OTListView : public QWidget
{
  Q_OBJECT
  friend class OTMainWindow;
public:
  OTListView(QWidget *parent = nullptr);

  virtual    ~OTListView();
  virtual bool canPrint();
  virtual void doPrint();
  /** im dir is the directory of images, how is an enum
   * to precise how to manage the build*/
  virtual QString loadForHtml(QString imDir,QPrinter* pr =0 , int colNum=1 );
  /** look whether a list view item  needs to be updated*/
  void checkItems(int itemsId);

  void incNav(int steps=1);
  /** acces functions to nav bar values*/
  int sort();
  int type();
  int num();
  int start();
  int eventKind();
  /** whether the order is asc or desc*/
  bool asc();
public slots :
  /** loadPage (re)builds the scroll view's content
      the default implementation builds the SQL query,
      calls buildRecordWidget() for each row retrieved
      and adds the returned widget to the scroll view's layout
      Usually it does not need to be overwritten */
  virtual void loadPage();
  virtual void dbChangedSlot( bool status );
  /* virtual slots : must be implemented in sub classes */
  virtual void newRecordSlot();
  virtual void buildNavWidget();
protected:
  /** return "<tr>" or not depending of col */
  virtual QString checkBeginRow( int col );
  /** return </tr> or not depending of col, if needed
   * set col to 0 */
  virtual QString checkEndRow( int& col, int colNum );
  /** finishes the row of the print table*/
  virtual QString finishRow(  int col,  int colNum);
  virtual OTListViewItem* buildTopWidget();
  virtual OTListViewItem* buildBottomWidget();
  virtual QString exportToHtml();
  virtual QString getImDir();

  virtual void resizeEvent( QResizeEvent * event );
  OTAbstractNavWidget* m_NavWidget;
  /*** SQL related ***/
  virtual QString getQuerySentence();

  /** getSelectClause returns the SQL SELECT ... FROM ... clause */
  /* the default implementation selects all fields in the table */
  virtual QString getSelectClause();

  /** getSelectClause returns the SQL FROM ... clause */
  /* this virtual must be implemented in the sub classes */
  virtual QString getFromClause();

  /** getWhereClause returns the SQL WHERE ... clause */
  /* the default implementation doesn't restrict selection */
  /* sub classes should return the clause corresponding to the current filterBox item */
  virtual QString getWhereClause();

  /** getOrderClause returns the SQL ORDER BY ... clause */
  /* the default implementation doesn't sort */
  /* sub classes should
     void doPrint();
     void doPrint(); return the clause corresponding to the current sortingBox item */
  /* Note : the sorting order is automatically added by this base class */
  virtual QString getOrderClause();

  /** getLimitClause returns the SQL LIMIT ... clause */
  /* the default implementation uses the value & step in the navBar */
  /* Usually it does not need to be overwritten */
  virtual QString getLimitClause();

  /** countTotalRecords recomputes the total number of records
      retrieved with unlimited query */
  virtual int countTotalRecords();
  int getTotalRecords() { return totalResult; }
  void setTotalRecords(int n);

  /** buildRecordWidget creates a widget for the current sql record */
  /* the widget should have background as its parent */
  /* this virtual must be implemented in the sub classes */
  virtual QWidget* buildRecordWidget(const QSqlQuery &q);

  /** topListWidget & bottomListWidget may creates a widget at the top & bottom of the list */
  /* the default implementation return NULL and no widget is added */
  /* the widget should have background as its parent */
  /* this virtual may be implemented in the sub classes (used for history views) */
  // virtual QWidget *topListWidget();
  //     virtual QWidget *bottomListWidget();

  /** delete all the rows' widgets in the scroll view */
  /** used by loadPage */
  void deleteAllRows();
  /** init specifically the navWidget with the good values*/
  virtual void initNavWidget();



  QScrollArea* m_ScrollArea;
  OTFlowLayout* m_Layout;
  QWidget* m_ScrollBg;
  QPushButton* m_NewButton;
  OTListViewItem* m_TopWidget;
  QList<OTListViewItem*>m_ItemList;
  QPrinter* m_Printer;

  /** total number of records retrieved with unlimited query */
  int totalResult;
private:
  /*used to prevent loadPage to do its work twice for one loading*/
  bool m_IsLoading;


};

#endif
