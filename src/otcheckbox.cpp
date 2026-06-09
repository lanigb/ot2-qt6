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
#include "otcheckbox.h"

OTCheckBox::OTCheckBox(QWidget* parent):QLabel(parent)
{
    m_Box=new QCheckBox( this );
    setStyleSheet("border:none; background: white");
    connect( m_Box, SIGNAL(stateChanged(int) ),
             this, SLOT( boxStateChanged( int ) ) );
}


OTCheckBox::~OTCheckBox()
{
}

void OTCheckBox::boxStateChanged( int state )
{
    emit stateChanged( state );
}

void OTCheckBox::setChecked( bool check )
{
    m_Box->setChecked( check );
}

void OTCheckBox::resizeEvent( QResizeEvent * )
{
    int boxWidth=height();
    m_Box->setGeometry( width()/2-boxWidth/2, 0, boxWidth, height() );
}

void OTCheckBox::hideBox()
{
    m_Box->hide();
}


