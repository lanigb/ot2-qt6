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
#ifndef OTLOADIMAGETHREAD_H
#define OTLOADIMAGETHREAD_H

#include <QThread>
#include <QImage>
#include <QString>

/**
   A class to  load and resize a Qimage

   @author A.Bertrand <alainbe@free.fr>
*/
class OTLoadImageThread : public QThread
{
    Q_OBJECT
public:
    OTLoadImageThread(QString path,int newH,
                      int newW,  bool fast,
                      QObject* parent);

    ~OTLoadImageThread();
    bool getStatus();
    QImage m_Resized;
    QImage m_Image;

protected:
    virtual void run();

    QString m_Path;
    bool m_Status;
    bool m_Fast;
    int m_NewW;
    int m_NewH;

};

#endif
