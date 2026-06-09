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
#ifndef OTEVENTDISPLAYVIEW_H
#define OTEVENTDISPLAYVIEW_H

#include <QWidget>
#include <QSqlQuery>
#include <QVariant>
#include <QString>
#include <QLabel>
#include <QList>
#include <QAction>
#include <QVBoxLayout>
#include <QVariant>

/**
A class to display an event characteristics

	@author A.Bertrand <alainbe@free.fr>
*/
class OTEventDisplayView : public QWidget
{
Q_OBJECT
public:
  OTEventDisplayView(int recordId,QWidget *parent = nullptr);

    ~OTEventDisplayView();
  int getRecordId();
public slots :
  void eventEditSlot();
  void eventDelSlot();
  void fillValues();
protected :
  int m_RecordId;
  QAction* editEvent;
  QAction* delEvent;
  QLabel* treeL;
  QLabel* typeL;
  QLabel* plannedL;
  QLabel* doneL;
  QLabel* potL;
  QLabel* notesL;
  QVBoxLayout* box;

protected slots :
  void contextMenuEvent(QContextMenuEvent* e);

};

#endif
