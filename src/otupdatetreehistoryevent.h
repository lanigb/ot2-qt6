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
#ifndef OTUPDATETREEHISTORYEVENT_H
#define OTUPDATETREEHISTORYEVENT_H

#include <QEvent>
#include <QList>


/**
   A custom event to signal a modification to the basic data of a tree

   @author A.Bertrand <alainbe@free.fr>
*/
class OTUpdateTreeHistoryEvent : public QEvent
{
public:
  OTUpdateTreeHistoryEvent(int eventId,int treeId, Type type = (Type)1010);

  ~OTUpdateTreeHistoryEvent();
  int treeId();
  int eventId(); 
protected:
  int m_TreeId;
  int m_EventId;
};

class OTUpdateTreeEventEvent: public OTUpdateTreeHistoryEvent
{
public :
  OTUpdateTreeEventEvent(int eventId, int treeId,Type type = (Type)1011);
  ~OTUpdateTreeEventEvent();
};
class OTDeleteTreeEventEvent :public OTUpdateTreeHistoryEvent
{
public : 
  OTDeleteTreeEventEvent(int eventId, int treeId,Type type =  (Type)1012);
  ~OTDeleteTreeEventEvent();
};

class OTAddTreeEventEvent : public OTUpdateTreeHistoryEvent
{
public : OTAddTreeEventEvent(Type type = (Type) 1013);
  ~OTAddTreeEventEvent();
  void addRecord(int targetId);
  int eventNum();
  int targetAt(int i);
protected :
  QList<int>m_Records;
};

#endif
