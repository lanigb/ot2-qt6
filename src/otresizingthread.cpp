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
#include "otresizingthread.h"

OTResizingThread::OTResizingThread(sImInfo info, int newW,int newH, bool fast, QObject* parent):QThread(parent)
{
  m_NewW= newW;
  m_NewH = newH;
  m_Fast = fast;
  m_Info=info;
  m_MakeThumb =true;

}
OTResizingThread::OTResizingThread(QObject* parent):QThread(parent){
}


OTResizingThread::~OTResizingThread()
{
}

void OTResizingThread::run()
{
  if ( m_NewH>0 ) {
    m_Info.m_Resized=m_Info.m_Orig.scaled( m_NewW, m_NewH, Qt::KeepAspectRatio,
					   ( Qt::TransformationMode ) ( !m_Fast ) );
  } else {
    m_Info.m_Resized=m_Info.m_Orig;
  }

  if (m_MakeThumb){
    m_Info.m_Thumb=m_Info.m_Resized.scaled(150,100,  Qt::KeepAspectRatio,
					   ( Qt::TransformationMode ) ( !m_Fast ) );
  }

}



void OTResizingThread::init(sImInfo info, int newW,int newH, bool fast,bool mkThumb){
 m_NewW= newW;
  m_NewH = newH;
  m_Fast = fast;
  m_Info=info;
  m_MakeThumb = mkThumb;
}
