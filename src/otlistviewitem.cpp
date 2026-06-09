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
#include <QLabel>
#include <QAbstractButton>
#include "otlistviewitem.h"

OTListViewItem::OTListViewItem(QWidget *parent, int recordId)
  : QWidget(parent)
{
  m_RecordId=recordId;
}


OTListViewItem::~OTListViewItem()
{
}

QString OTListViewItem::exportToHtml(QString , QPrinter*)
{
  qWarning( "not implemented" );
  return "";
}




QString OTListViewItem::checkBeginRow( int col )
{
  QString result="";
  if ( col==0 ) {
    result="<tr>";
  }
  return result;
}

QString OTListViewItem::checkEndRow( int& col, int colNum )
{
  QString result="";
  if ( col==colNum-1 ) {
    result="</tr>";
    col=0;
  }else {
    col++;
  }
  return result;
}

QString OTListViewItem::finishRow( int col, int colNum)
{
  QString result="";
  if ( col>0 ) {
    for (int i=col;i<colNum;i++ ) {
      result+=checkBeginRow( col );
      result+="<td> </td>";
      result+=checkEndRow( col,colNum );
    }
  }
  return result;
}


int OTListViewItem::getRecordId(){
  return m_RecordId;
}

void OTListViewItem::fillValues(){
  qWarning("using doing nothing function..");
}
void OTListViewItem::update()
{
  fillValues();
}

QString  OTListViewItem::readText(QWidget* w)
{
  QAbstractButton* aB;
  QLabel* l;
  QTextEdit* tE;
  QString result="";
  l=dynamic_cast<QLabel*>(w);
  if (l){
    result=l->text();
  } else {
    aB= dynamic_cast<QAbstractButton*>(w);
    if (aB){
      result=aB->text();
    } else {
      tE=dynamic_cast<QTextEdit*>(w);
      if (tE){
	result=tE->toPlainText();
      } else {
	qWarning("unknown widget type in  OTListViewItem::readText");
      }
    }
  }
  return result;
}
