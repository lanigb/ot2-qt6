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
#ifndef OTPOTHEVENT_H
#define OTPOTHEVENT_H

#include <QEvent>
#include <QList>

/**
A class to signal addition, deletion of a pot or update of a pot.
As OTPotEvent is unfortunately used, I have added the H in the name.

	@author A.Bertrand <alainbe@free.fr>
*/

class OTPotHEvent : public QEvent
{
public:
  OTPotHEvent(int potId, Type type=(Type)1030);

  virtual ~OTPotHEvent();
  int potId();
protected :
  int m_PotId;

};
  
class OTAddPotHEvent : public OTPotHEvent
{
public:
  OTAddPotHEvent(int potId);

  virtual ~OTAddPotHEvent();

};
class OTUpdatePotHEvent : public OTPotHEvent
{
public:
  OTUpdatePotHEvent(int potId);

  virtual ~OTUpdatePotHEvent();

};
class OTDelPotHEvent : public OTPotHEvent
{
public:
  OTDelPotHEvent(int potId);

  virtual ~OTDelPotHEvent();
  void addPicId(int i);
  void addTreeId(int i);
  int picIdAt(int i);
  int treeIdAt(int i);
  int picNum();
  int treeNum();
protected:
  QList<int>m_PicIds;
  QList<int>m_TreeIds;
  
};

#endif

