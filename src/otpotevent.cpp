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
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSqlQuery>
#include <QString>
#include <QFrame>
#include <QLabel>
#include <QVariant>
#include <QPixmap>
#include <QToolButton>
#include <QFont>
#include <QIcon>
#include <QSize>
#include <QContextMenuEvent>

#include "otutils.h"
#include "otpotevent.h"
#include "otmainwindow.h"

OTPotEvent::OTPotEvent(QWidget *parent, int recordId):OTListViewItem( parent, recordId )
{
  m_TreeId=0;
  openTree=0;
  QSqlQuery q;
  QString sql;
  QHBoxLayout* layout =new QHBoxLayout;
  QVBoxLayout* mainLayout= new QVBoxLayout;
  QLabel* label;
  sql.setNum(m_RecordId);
  sql="SELECT * FROM ttd_potevents WHERE potEventId=\""+sql+"\"";

  if ( q.exec(sql) ) {
    q.next();
    label= new QLabel( q.value(2).toDate().toString(QLocale().dateFormat(QLocale::ShortFormat)));
    layout->addWidget( label );
    m_LabelList.append( label );
    label= new QLabel( q.value(3).toDate().toString(QLocale().dateFormat(QLocale::ShortFormat)));
    layout->addWidget( label );
    m_LabelList.append( label );
    QString msg;
    OTUtils::getTreeName(q.value(4).toInt(), msg);
    if ( msg.isEmpty() ) {
      msg= tr("Empty ");
      label= new QLabel(msg);
      layout->addWidget(label);
      m_LabelList.append(label);
    }else {
      m_TreeId =q.value(4).toInt();
      openTree =new QAction(tr("Open current tree history"),this);
      connect(openTree,SIGNAL(triggered()), this,SLOT(openTreeHistorySlot()));
      QToolButton* button= new QToolButton;
      button->setText(msg);
      button->setToolTip(tr ("Click to see history"));
      layout->addWidget( button );
      QFont font=button->font();
      font.setItalic(true);
      button->setFont(font);
      connect(button,SIGNAL(clicked()),this,SLOT(openTreeHistorySlot()));
      QString tName;
      int defaultPic;
      //label->setAlignment(Qt::AlignLeft );
      defaultPic = OTUtils::getLastTreePic(q.value(4).toInt(), tName);
      if(tName != "") {
	button->setIconSize(QSize(60,60));
	//  button->setMinimumHeight(60);
	// 	  button->setMinimumWidth(60);
	tName=OTUtils::thumbDir+"/"+"thu_"+tName;
	button->setToolButtonStyle(Qt::ToolButtonIconOnly);
	button->setIcon(QIcon(QPixmap(tName)));
      }
      m_LabelList.append( button );
    }
  } else {
    qWarning( "Query for pot event failed" );
  }
  mainLayout->addLayout( layout );
  QFrame* line = new QFrame(0);
  line->setObjectName(QString::fromUtf8("line"));
  line->setFrameShape(QFrame::HLine);
  mainLayout->addWidget( line );
  setLayout( mainLayout );
}


OTPotEvent::~OTPotEvent()
{
}

QString OTPotEvent::exportToHtml(QString ,QPrinter*)
{
  QString result="<table><tr><td>";
  result+=readText(m_LabelList[0])+"</td><td>"+readText(m_LabelList[1])+"</td></tr>";
  result+="<tr><td>"+readText(m_LabelList[2])+"</td><td></td></tr></table>";
  return result;
}



void   OTPotEvent::openTreeHistorySlot(){
  OTUtils::getMainWindow()->treeHistoryNewTab(m_TreeId);

}

void  OTPotEvent::contextMenuEvent ( QContextMenuEvent * e ){
  if (m_TreeId>0){ 
    QMenu menu(this);
    menu.addAction( openTree );
    menu.exec(e->globalPos () );
  }
}
