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
#include <QDebug>
#include "otloadimagethread.h"

OTLoadImageThread::OTLoadImageThread(QString path,int newH,
                                     int newW,  bool fast,
                                     QObject* parent): QThread(parent)
{
    m_Path= path;
    m_Status=false;
    m_Fast= fast;
    m_NewH=newH;
    m_NewW=newW;

}


OTLoadImageThread::~OTLoadImageThread()
{
}

void OTLoadImageThread::run()
{
    QString msg;
    msg.setNum(m_Status);
    qWarning() << " status "+ msg;
    m_Status=m_Image.load(m_Path);
    m_Resized=m_Image.scaled( m_NewW, m_NewH,Qt::KeepAspectRatio, ( Qt::TransformationMode ) !m_Fast );
    qWarning() << m_Path;
    qWarning("thread ended");
    msg.setNum(m_Status);
    qWarning() << " status "+ msg;

}

bool OTLoadImageThread::getStatus()
{
    return m_Status;
}


