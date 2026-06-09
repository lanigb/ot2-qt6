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
#ifndef OTNEWPICBOX_H
#define OTNEWPICBOX_H

#include <QFrame>
#include <QString>
#include <QImage>
#include <QTimer>
#include "otutils.h"
#include "otpicturelistwidget.h"


class QCheckBox;
class QLabel;
class QLineEdit;
class QAction;
class QTextEdit;
class OTPixLabelNoDistort;



/**
A class to display a pic that should be imported in the db

	@author A.Bertrand <alainbe@free.fr>
*/
class OTNewPicBox : public QFrame
{
    Q_OBJECT
public:
    OTNewPicBox(QString path,TPicType type=kUnknownPicType, QWidget * parent = 0 );

    ~OTNewPicBox();
    bool titleSet();
    void showDefault(bool state);
    QString pixPath();
    /** set pixmap using external data to avoid*/
    /* constructing twice the same pixmap*/
    void setPixmap(QImage img);
    QString title();
    QString notes();
    bool isDefault();
    /** uncheck box if sender !=this do nothing if sender==this*/
    void updateCheckbox(OTNewPicBox* box);
signals:
    void picFileChanged(sImInfo );
    void deleteMe(OTNewPicBox*);
    void titleChanged();
    void boxClicked( OTNewPicBox* sender );
public slots:
    void slotRemovePic();
    void slotEditPic();
    void slotSetDefault();
    void slotFileChanged(QString s);
    void slotTitleChanged();
    void slotCheckBoxClicked();

    //check whether the file size has finished changing
    void timerSlot();
protected slots:
    void contextMenuEvent ( QContextMenuEvent * e );

protected:
    /** set pix map using internal data*/
    QAction* m_RemovePic;
    QAction* m_EditPic;
    QString m_PixPath;
    OTPixLabelNoDistort* m_PixLabel;

    //to wait for the pic file to be written
    QTimer* m_Timer;
    qint64 m_FileSize;
    //
    //QLabel* m_PixLabel;
    QCheckBox* m_Box;
    QLabel* m_SetDefault;
    QLineEdit* m_Title;
    QTextEdit* m_Notes;


};

#endif
