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
#ifndef OTMISCPREFPANE_H
#define OTMISCPREFPANE_H

#include <QString>
#include <QWidget>
#include<QComboBox>

/**
A class to manage miscellaneous preferences

	@author A.Bertrand <alainbe@free.fr>
*/
class OTMiscPrefPane : public QWidget
{
    Q_OBJECT
public:
    OTMiscPrefPane(QWidget* parent);

    virtual ~OTMiscPrefPane();
    //write pref
    void writePrefs();
    QComboBox* m_LangBox;
    int m_OrigLang;

};

#endif
