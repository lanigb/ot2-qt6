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
#ifndef OTCHECKBOX_H
#define OTCHECKBOX_H

#include <QLabel>
#include <QCheckBox>
#include <QHBoxLayout>

/**
A QLabel with a checkbox inside

	@author A.Bertrand <alainbe@free.fr>
*/
class OTCheckBox : public QLabel
{
    Q_OBJECT
public:
    OTCheckBox(QWidget* parent);

    ~OTCheckBox();
    void setChecked ( bool );
    void hideBox();

public slots:
 void   boxStateChanged( int state );
signals:
    void stateChanged ( int state );
protected:
    virtual void resizeEvent( QResizeEvent * );
    QCheckBox* m_Box;
};

#endif
