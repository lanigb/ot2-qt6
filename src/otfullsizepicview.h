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
#ifndef OTFULLSIZEPICVIEW_H
#define OTFULLSIZEPICVIEW_H

#include <QString>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QSqlQuery>
#include <QVariant>
#include <QWidget>
#include <QLabel>
#include <QList>
#include <QAction>

/**
   A widget to show a picture on a tab

   @author A.Bertrand <alainbe@free.fr>
*/
class OTFullSizePicView : public QWidget
{
  Q_OBJECT
  public:
  OTFullSizePicView(int recordId, QWidget* parent=0);

  ~OTFullSizePicView();
  int getRecordId();
  void update();
public slots:
  void picEditSlot();
  void picDelSlot();
protected:
  /** create the labels and fill the values*/
  void fillValues();
  /** incremente the values of row,col to put the widget
   * on a grid with 2 column*/
  void checkRowCol ( int& row,  int& col );
  QAction* editPic;
  QAction* delPic;
  int m_RecordId;
  QList<QWidget*> m_WidgetList;
  QGridLayout* gLayout;
  QVBoxLayout* mainLayout;
protected slots:
  void contextMenuEvent ( QContextMenuEvent * e );

};

#endif
