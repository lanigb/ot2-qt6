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
#ifndef OTRESIZINGPREF_H
#define OTRESIZINGPREF_H

#include <QWidget>
#include <QList>

class QSpinBox;

/**
A widget to set the prefs for resizing pictures

	@author A.Bertrand <alainbe@free.fr>
*/
class OTResizingPref : public QWidget
{
Q_OBJECT
public:
    OTResizingPref(QWidget *parent = nullptr);

    ~OTResizingPref();
  QSpinBox* m_DefaultExport;
  QSpinBox* m_DefautTolerance;
  QList<QSpinBox*> m_SpinList;
public slots:
  void sort();


};

#endif
