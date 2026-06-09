/***************************************************************************
 *   Copyright (C) 2007 by alain   *
 *   alainbe@free.fr   *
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
#ifndef OTRESIZINGTHREAD_H
#define OTRESIZINGTHREAD_H

#include <QThread>
#include <QImage>
#include "otpicturelistwidget.h"



/**
   A class to resize a QImage to a defined size, whether with fast transform or not

   @author alain <alainbe@free.fr>
*/
class OTResizingThread : public QThread {
public:
  OTResizingThread(QObject* parent);
  OTResizingThread(sImInfo info, int newW,int newH, bool fast, QObject* parent);

  ~OTResizingThread();
  void init(sImInfo info, int newW,int newH, bool fast,bool mkThumb);
  sImInfo m_Info;
protected :
  void run();
  bool m_Fast;
  bool m_MakeThumb;
  int m_NewW;
  int m_NewH;


};

#endif
