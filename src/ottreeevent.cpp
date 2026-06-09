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
#include "ottreeevent.h"

OTTreeEvent::OTTreeEvent(int treeId,Type type):QEvent(type)
{
  m_TreeId=treeId;
}


OTTreeEvent::~OTTreeEvent()
{
}



int OTTreeEvent::treeId()
{
  return m_TreeId;
}
OTAddTreeEvent::OTAddTreeEvent(int treeId):OTTreeEvent(treeId,(Type)1021)
{
}
OTAddTreeEvent::~OTAddTreeEvent()
{
}

OTBasicDataTreeEvent::OTBasicDataTreeEvent(int treeId):OTTreeEvent(treeId,(Type)1022)
{
}
OTBasicDataTreeEvent::~OTBasicDataTreeEvent()
{
}

OTDeleteTreeEvent::OTDeleteTreeEvent(int treeId):OTTreeEvent(treeId,(Type)1023)
{  
}
OTDeleteTreeEvent::~OTDeleteTreeEvent() 
{  
}
void OTDeleteTreeEvent::addPicId(int picId)
{  
  m_PicIds.append(picId);
}
void OTDeleteTreeEvent::addEventId(int eventId) 
{ 
  m_EventIds.append(eventId);
}
int OTDeleteTreeEvent::picNum()
{ 
  return m_PicIds.size();
}
int  OTDeleteTreeEvent::eventNum()
{ 
  return m_EventIds.size();
}
int  OTDeleteTreeEvent::picIdAt(int i)
{ 
  return m_PicIds.at(i);
}
int  OTDeleteTreeEvent::eventIdAt(int i)
{
  return m_EventIds.at(i);
}
