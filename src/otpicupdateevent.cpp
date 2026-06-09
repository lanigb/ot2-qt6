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
#include "otpicupdateevent.h"

OTPicEvent::OTPicEvent(int picId, int id, TPicType picType,Type type):QEvent(type)
{
  m_PicId=picId;
  m_TargetId=id;
  m_Type=picType;
}


OTPicEvent::~OTPicEvent()
{
}

TPicType OTPicEvent::picType()
{
  return (TPicType)m_Type;
}

int OTPicEvent::picId()
{
  return m_PicId;
}



int OTPicEvent::targetId()
{
  return m_TargetId;
}


OTPicUpdateEvent::OTPicUpdateEvent(int picId, int tId, TPicType picType):OTPicEvent(picId, tId, picType,(Type)1001)
{
}
OTPicUpdateEvent::~OTPicUpdateEvent()
{
}
OTPicDeleteEvent::OTPicDeleteEvent(int picId, int tId, TPicType picType):OTPicEvent(picId, tId, picType,(Type)1002)
{
}
OTPicDeleteEvent::~OTPicDeleteEvent()
{
}

OTPicAddEvent::OTPicAddEvent(int picNum,int picId, int tId, TPicType picType):OTPicEvent(picId, tId, picType,(Type)1003)
{
  m_PicNum=picNum;
}
OTPicAddEvent::~OTPicAddEvent()
{
}
int OTPicAddEvent::picNum(){
  return m_PicNum;
}
