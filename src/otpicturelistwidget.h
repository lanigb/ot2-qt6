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
#ifndef OTPICTURELISTWIDGET_H
#define OTPICTURELISTWIDGET_H

#include <QScrollArea>
#include <QLayout>
#include <QList>
#include <QImage>
#include <QDate>
#include <QProgressBar>
#include "otutils.h"

#include "otutils.h"

class OTNewPicBox;
class OTResizerObject;


/**
A class to display the list of pictures that should be added to the database.

	@author A.Bertrand <alainbe@free.fr>
*/
class OTPictureListWidget : public QScrollArea
{
    Q_OBJECT
public:
    OTPictureListWidget(QWidget* parent=0);

    ~OTPictureListWidget();
    /**perfom geometry configuration*/
    void init();
    /** hide or show the defaults boxes*/
    void canSetDefault(bool state);
    void addPictureList( QStringList& picList );
    bool allTitleSet();
    bool hasPicture();
    void commitPictures(QDate date,int type,int ref,int resize );
    void commitOnePicture(int picIndex, QString date,int  type,int ref,int resize );
    QStringList fileNameList();
signals:
    void oneTitleChanged();
    void fileCommitted( QString fileName );
public slots:
    /** iterate to through the list of pix boxes to uncheck all of
     * them but the sender*/
    void checkBoxClicked(OTNewPicBox* sender );
    void removePicBox( OTNewPicBox* box );
    /** to be called when any title box text has changed*/
    void slotTitleChanged();
    /** called when pic resizing for preview has ended*/
    void thumbResizingEnded();
    /** update the picinfo list for the corresponding path*/
    void slotUpdatePicInfo( sImInfo info );

protected:
    /** return the resized picture*/
    int computeResize(int resize);
    //QStringList m_Filtered;
    QWidget* m_Bg;
    QHBoxLayout* m_Layout;
    QList<OTNewPicBox*> m_WidgetList;
    //OTResizerObject* m_Resizer;
    QList<sImInfo> m_PicInfo;
    int m_InitialSize;
    //QProgressBar* m_Bar;
    /** let the object loop while m_Wait is true*/
    bool m_Wait;


};

#endif
