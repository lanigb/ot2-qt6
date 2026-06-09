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
#include <QHBoxLayout>
#include <QString>

#include "otabout.h"
#include "otutils.h"

OTAbout::OTAbout(QWidget* parent):QDialog( parent )
{
  QTextEdit* edit=new QTextEdit;  
  QString s= tr("<html><body><h3>OT2 1.1 a free software to manage your bonsai collection.</h3>Author : Alain Bertrand (alainbe@free.fr)<br>Parts of code : &copy; Jean-Christophe Godart (jc@freesoft.be)<br><div style=\"text-align: justify;\"><br>This program is free software; you  are encouraged to copy, redistribute it and/or modify&nbsp;&nbsp;&nbsp;it under the terms of the GNU General Public License as published by&nbsp;&nbsp;the Free Software Foundation. See the&nbsp;COPYING file in the distribution folder.<br><br>Questions concerning this software should be adressed to alainbe@free.fr.</div></body></html>");
  s+=tr("<p>Sincere thanks to Luc Froidefont, Laurent Messines, Yves Veau, Yves Khaazar, Petit-Arbre for their  tests and suggestions. <br>");
  s+=tr("<p>Dutch translation by Raymond Punt, spanish translation by Jesus F. Rodriguez. Many thanks for their works.");
    edit->insertHtml( s );
    QHBoxLayout* layout= new QHBoxLayout;
    layout->addWidget( edit );
    edit->setReadOnly( true );
    setMinimumWidth( 500 );
    setMinimumHeight( 300 );
    setLayout( layout );
}


OTAbout::~OTAbout()
{
}


