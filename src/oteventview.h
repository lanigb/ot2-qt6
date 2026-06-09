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
#ifndef OTEVENTVIEW_H
#define OTEVENTVIEW_H

#include <QWidget>
#include <QResizeEvent>

#include <otlistview.h>

/**
   A class which display a list of OTEventSummary

   @author A.Bertrand
*/
class OTEventView : public OTListView
{
  Q_OBJECT
  public:
  OTEventView(QWidget *parent = nullptr);

  ~OTEventView();
  bool canPrint();
public slots:
  virtual void newRecordSlot();
  virtual void buildNavWidget();
protected:
  virtual void resizeEvent( QResizeEvent * event );
  virtual QString getSelectClause();
  virtual QString getFromClause();
  virtual QString getWhereClause();
  virtual QString getLimitClause();
  virtual QString getOrderClause();
  /** init specifically the navWidget with the good values*/
  virtual void initNavWidget();
  /** buildRecordWidget creates a widget for the current sql record */
  /* the widget should have background as its parent */
  /* this virtual must be implemented in the sub classes */
  virtual QWidget *buildRecordWidget(const QSqlQuery &q);


};

#endif
