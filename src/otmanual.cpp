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
#include <QTextBrowser>
#include <QDir>
#include <QHBoxLayout>
#include <QString>


#include "otmanual.h"
#include "otutils.h"

OTManual::OTManual(QWidget* parent): QWidget( parent )
{
    QTextBrowser* browser=new QTextBrowser;
    browser->setOpenExternalLinks(true);
    QString s=tr("<!DOCTYPE html PUBLIC \"-//W3C//DTD HTML 4.01 Transitional//EN\"><html><head><meta content=\"text/html; charset=UTF-8\" http-equiv=\"content-type\"><title>manual-english</title></head><body><h3>OT2 manual</h3><br>For the moment, the manual is to be read on the web <a href=\"http://otetsudaiqt.sourceforge.net/doc.html\">on the web</a></body></html>");
    browser->insertHtml( s );
    QHBoxLayout* layout= new QHBoxLayout;
    layout->addWidget( browser );
    //browser->setReadOnly( true );
    setMinimumWidth( 600 );
    setMinimumHeight( 500 );
    setLayout( layout );
}


OTManual::~OTManual()
{
}


