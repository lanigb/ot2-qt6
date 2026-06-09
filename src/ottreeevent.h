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
#ifndef OTTREEEVENT_H
#define OTTREEEVENT_H

#include <QEvent>
#include <QList>

/**
A class to signal creation or deletion of a tree

	@author A.Bertrand <alainbe@free.fr>
*/
class OTTreeEvent : public QEvent
{

public:
  OTTreeEvent(int treeId,Type type =(Type)1020);

  virtual  ~OTTreeEvent();
  int treeId();
protected:
  int m_TreeId;
};

class OTAddTreeEvent : public OTTreeEvent
{
public :
 OTAddTreeEvent(int treeId);
  virtual ~OTAddTreeEvent();
};
class OTBasicDataTreeEvent : public OTTreeEvent
{
public:
 OTBasicDataTreeEvent(int treeId);
  virtual ~OTBasicDataTreeEvent();
};

class OTDeleteTreeEvent : public OTTreeEvent
{
public :
  OTDeleteTreeEvent(int treeId);
  virtual ~OTDeleteTreeEvent();
  void addPicId(int picId);
  void addEventId(int eventId);
  int picNum();
  int eventNum();
  int picIdAt(int i);
  int eventIdAt(int i);
 protected :
  QList<int>m_PicIds;
  QList<int>m_EventIds;
};

#endif
