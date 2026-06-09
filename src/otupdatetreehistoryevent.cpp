/***************************************************************************
 *   Copyright (C) 2008 by A.Bertrand                                      *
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

#include "otupdatetreehistoryevent.h"

OTUpdateTreeHistoryEvent::OTUpdateTreeHistoryEvent(int eventId,int treeId,Type type):QEvent(type)
{
  m_TreeId=treeId;
  m_EventId=eventId;
}

OTUpdateTreeHistoryEvent::~OTUpdateTreeHistoryEvent()
{

}

int OTUpdateTreeHistoryEvent::treeId()
{
  return m_TreeId;
}
  int  OTUpdateTreeHistoryEvent::eventId()
{
  return m_EventId;
}
OTUpdateTreeEventEvent::OTUpdateTreeEventEvent(int eventId, int treeId,Type type):OTUpdateTreeHistoryEvent(eventId,treeId,type)
{
}
OTUpdateTreeEventEvent::~OTUpdateTreeEventEvent()
{

}
OTDeleteTreeEventEvent::OTDeleteTreeEventEvent(int eventId, int treeId,Type type):OTUpdateTreeHistoryEvent(eventId,treeId,type)
{
}

OTDeleteTreeEventEvent::~OTDeleteTreeEventEvent()
{
}
OTAddTreeEventEvent::OTAddTreeEventEvent(Type type):OTUpdateTreeHistoryEvent(0,0,type)
{

}

OTAddTreeEventEvent::~OTAddTreeEventEvent()
{
}
int OTAddTreeEventEvent::eventNum()
{
  return m_Records.size();
}

void OTAddTreeEventEvent::addRecord(int targetId){
 m_Records.append(targetId);
}
int OTAddTreeEventEvent::targetAt(int i)
{
  return m_Records.at(i);
}
