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
#ifndef OTPATHPREFPANE_H
#define OTPATHPREFPANE_H

#include <QLineEdit>
#include <QPushButton>
#include <QGroupBox>
#include <QWidget>

/**
A pane to manage path preferences

@author A.Bertrand
*/
class OTPathPrefPane : public QWidget
{
Q_OBJECT
public:
    OTPathPrefPane(QWidget *parent = nullptr);

    ~OTPathPrefPane();
    QGroupBox* incDirBox;
    QGroupBox* outDirBox;
    QGroupBox* graphicEditorBox;

    QPushButton* editImDirButton;
    QPushButton* editThumbDirButton;
    QPushButton* incDirButton;
    QPushButton* outDirButton;
    QPushButton* graphEditButton;

    QLineEdit* imDirEdit;
    QLineEdit* thumbDirEdit;
    QLineEdit* incDirEdit;
    QLineEdit* outDirEdit;
    QLineEdit* graphEdit;

public slots:

    virtual void imButtonClickedSlot();
    virtual void thumbButtonClickedSlot();
    /** incDirButton has been clicked*/
    virtual void incButtonClickedSlot();
    /** outDirButton has been clicked*/
    virtual void outButtonClickedSlot();
    /** choose graphic editor*/
    virtual void graphEditButtonClickedSlot();
    /** checks whether at least imDir and thumDir are defined*/
    bool validateData();
signals:
    void pathOk(bool ok );
protected:
    /** check if the dir can be read and pop a warning window if not and silent is false*/
    bool checkCanWrite(QString path, bool silent=false);

};

#endif
