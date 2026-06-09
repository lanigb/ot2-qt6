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
#ifndef OTRESIZEROBJECT_H
#define OTRESIZEROBJECT_H

#include <QWidget>
#include <QImage>
#include <QThread>
#include <QMutex>
#include <QString>
#include <QStringList>

#include "otpicturelistwidget.h"

/**
   A persistent class to manage QImage loading and resizing in a multithread context

   @author alain <alainbe@free.fr>
*/
class OTResizerObject : public QObject
{
    Q_OBJECT
    friend class OTPictureListWidget;
public:
    OTResizerObject ( int newW, int newH, bool fast,QObject* parent );
    ~OTResizerObject();
    void startResize();
    void startLoad();
    void addPath(QString newPath);
    void addImages( QList<sImInfo>* list );
    QList<sImInfo>* getPicInfoList();
public slots:
    void oneLoadingThreadEnded();
    void oneResizingThreadEnded();
signals:
    void finished();
protected:
    int  m_ThreadNum;
    int m_NewH;
    int m_NewW;
    bool m_Fast;
    int m_NextTIndex;
    int m_RunningTNum;
    int m_FinishedTNum;
    QList<QImage> m_IncomingPix;
    QList<QImage> m_ResizedPix;
    QList<sImInfo> m_PicInfoList;
    QList<QThread*> m_ThreadList;
    QMutex m_Mut;
    QStringList m_PathList;


};

#endif
