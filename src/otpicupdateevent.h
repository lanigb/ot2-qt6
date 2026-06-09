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
#ifndef OTPICUPDATEEVENT_H
#define OTPICUPDATEEVENT_H



#include <QEvent>
#include "otutils.h"


/**
   A custom event to signal changed to the pic picId of the tree or pot id

   @author A.Bertrand <alainbe@free.fr>
*/
class OTPicEvent : public QEvent
{
public :
  OTPicEvent(int picId, int tId, TPicType picType, Type type =(Type)1000);
 // tId =target id

  virtual ~OTPicEvent();
  TPicType picType();
  int picId();
  int targetId();
protected:
  int m_PicId;
  int m_TargetId;
  TPicType m_Type;


};


class OTPicUpdateEvent : public OTPicEvent
{
public:
  OTPicUpdateEvent(int picId, int tId, TPicType type);
 
  virtual ~OTPicUpdateEvent();
};
  

class  OTPicDeleteEvent : public OTPicEvent
{
public:
  OTPicDeleteEvent(int picId, int tId, TPicType type);
   virtual ~OTPicDeleteEvent();
};

class   OTPicAddEvent : public OTPicEvent
{
public :
  OTPicAddEvent(int picNum,int picId, int tId, TPicType picType);
  virtual ~OTPicAddEvent();
  int picNum();
protected :
  int m_PicNum;
};
 
#endif
