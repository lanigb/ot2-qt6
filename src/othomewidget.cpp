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
#include <QTextEdit>
#include <QDir>
#include <QTextStream>
#include <QHBoxLayout>


#include "othomewidget.h"
#include "otutils.h"
OTHomeWidget::OTHomeWidget( QWidget* parent ): QWidget( parent )
{
    QTextEdit* edit=new QTextEdit;
   
    QString s=tr("<h3>Welcome to OT2</h3><br><br>On the next screen you wil have to answer to three questions to configure your installation of OT2 with standard settings.<br>If you want a custom installation (e.g. use a mySql server) just click cancel, and then choose \"preferences \" in the edit menu to &nbsp;define your settings.<br> We hope that you'll find OT2 useful and we encourage you to send us your suggestions and critics.");
    edit->insertHtml( s );
    edit->setReadOnly( true );
    QHBoxLayout* layout= new QHBoxLayout;
    layout->addWidget( edit );
    setLayout( layout );
}

OTHomeWidget::~OTHomeWidget()
{

}


OTEndWidget::OTEndWidget( QWidget* parent ): QWidget( parent )
{
    QTextEdit* edit=new QTextEdit;
    
    QString s=tr(" <p align=\"center\"><h3>Configuration was successful</h3></p><br><br>Now OT2 is ready to be used. Most of the functionnalities are accessible with a right click. So, don't hesitate !");
    edit->insertHtml( s );
    edit->setReadOnly( true );
    QHBoxLayout* layout= new QHBoxLayout;
    layout->addWidget( edit );
    setLayout( layout );
}

OTEndWidget::~OTEndWidget()
{

}
