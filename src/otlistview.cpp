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

#include <QDebug>
#include <QVBoxLayout>
#include <QPushButton>
#include <QToolButton>
#include <QPushButton>
#include <QIcon>
#include <QPrintDialog>
#include <QTextEdit>
#include <QPrinter>
#include <QTextDocument>

#include "otlistview.h"
#include "otflowlayout.h"

#include "ui_navwidget.h"
#include "otnavwidget.h"
#include "ottreesummary.h"
#include "otutils.h"
#include "otapplication.h"
#include "otmainwindow.h"
#include "otlistviewitem.h"


OTListView::OTListView(QWidget *parent)
  : QWidget(parent)
{
  //buildNavWidget();
  m_IsLoading=false;
  m_NavWidget=0;
  m_ScrollArea=0;
  m_Printer=0;
  m_Layout=0;
  m_ScrollBg=0;
  m_TopWidget=0;
  m_NewButton= new QPushButton( this);
  //QIcon icon( ":/icon_add.xpm" );
  //m_NewButton->setIcon(QIcon( ":/1/icon_add.xpm"));
  //    connect( m_NewButton, SIGNAL( clicked() ), this, SLOT( newRecordSlot() ) ) );
  connect( m_NewButton, SIGNAL( clicked () ), this, SLOT( newRecordSlot() ) );
  m_NewButton->show();
  OTApplication* otApp= dynamic_cast<OTApplication*>( QApplication::instance() );
  connect( otApp,  SIGNAL(connectionChanged( bool ) ), this, SLOT( dbChangedSlot( bool ) ) );
  m_ScrollArea = new QScrollArea( this );

}


OTListView::~OTListView()
{
}


void OTListView::buildNavWidget() {

  m_NavWidget=new OTNavWidget( this );
  m_NavWidget->setGeometry( 0, 0, width(), 237 );
  connect( m_NavWidget,  SIGNAL( modified() ), this, SLOT( loadPage() ) );
  m_NavWidget->show();

}

void  OTListView::resizeEvent( QResizeEvent * event ) {
  m_NavWidget->setGeometry( QRect( 0, 1, width()-9, 150 ) );
  m_NewButton->setGeometry( QRect( 0, 151, width()-9, 30));
  m_ScrollArea->setGeometry( QRect( 0, 191, width()-9, height() -191 ));
  //qWarning( "list view resized" );
  // QString msg;
  //     msg.setNum( width() );
  //     qWarning() << msg;
  //     msg.setNum( m_NavWidget->startButton->height() );
  //     qWarning() << "butt hei "+msg;
  QWidget::resizeEvent( event );
}

void OTListView::dbChangedSlot( bool status )
{
  //qWarning( "slot Db changed" );
  if ( status ) {
    initNavWidget();
    loadPage();
  }
}
QString OTListView::getSelectClause() {
  return "SELECT *";
}

QString OTListView::getFromClause() {
  qWarning( "OTListView::getFromClause(): Not implemented yet" );
  return QString();
}

QString OTListView::getWhereClause() {
  return "WHERE 1";
}

QString OTListView::getOrderClause() {
  return QString();
}

QString OTListView::getLimitClause() {
  QString result="";
  if ( m_NavWidget!=0 ) {
    QString start,num;
    start.setNum(m_NavWidget->getStartBox()->value());
    num.setNum(m_NavWidget->range());
    result= "LIMIT "+start+","+num;
  }
  return result;
}

void OTListView::loadPage()
{
  OTListViewItem* item;
  if ( !m_IsLoading ) {
    m_IsLoading=true;
    qWarning( "loadPage" );

    countTotalRecords();
    m_ScrollArea->hide();

    if ( m_Layout ) {
      if ( m_TopWidget ) {
	// temp change
	//m_Layout->removeWidget(m_TopWidget );
	//m_TopWidget->setParent( 0 );
	delete m_TopWidget;
	m_TopWidget=0;
      }

      delete m_Layout;
      m_Layout=0;
    }
    if ( m_ScrollBg ) {
      //delete all the widgets
      delete m_ScrollBg;
      m_ScrollBg=0;
    }
    m_ScrollBg=new QWidget(0 );
    m_Layout=new OTFlowLayout( m_ScrollBg, 8, 8, 8 );
    m_ItemList.clear();
    if ( !m_TopWidget ) {
      m_TopWidget =buildTopWidget();
    }
    m_Layout->addWidget(m_TopWidget );
    QString s=getQuerySentence();
    QWidget *rowWidget;
    QSqlQuery q;
    //sqlite doesn't seem to support size() but q.next() valid implicates that size>0
    if(q.exec(s)) {
      while (q.next()) {
	if((rowWidget=buildRecordWidget(q)) != NULL) {
	  m_Layout->addWidget(rowWidget); 
	  item = dynamic_cast<OTListViewItem*>(rowWidget);
	  if (!item){
	    qWarning(" item is not an OTListViewItem* ");
	  } else {
	    m_ItemList.append(item);
	    qWarning("added listview item to list");
	  }
	  rowWidget->show();
	} else {
	  qWarning("buildRecordWidget returned null widget");
	}
      }
    } else {
      QLabel* nothingLabel=new QLabel(tr("Nothing found"), m_ScrollBg);
      m_Layout->addWidget(nothingLabel);
      nothingLabel->show();
    }
    QWidget* botWidget= buildBottomWidget();
    if ( botWidget ) {
      m_Layout->addWidget( botWidget );
    }

    m_ScrollArea->setWidget( m_ScrollBg ) ;
    m_ScrollArea->show();
    m_IsLoading=false;
  }
}

int OTListView::countTotalRecords() {
  QSqlQuery q;
  QString s = getFromClause();
  int n=0;
  //qWarning() << "total query "+s;
  if(!s.isEmpty()) {
    s="SELECT COUNT(*) AS nb "+s+" "+getWhereClause();
    //qWarning() << "count total "+s;
    if(q.exec(s) && q.next()) {
      //q.size()>0 && q.next()) {
      n=q.value(0).toInt();
      //qWarning( "more than one" );
      s.setNum( n );
      //qWarning() << s;
    } else {
      qWarning( "no exec" );
    }

  }
  setTotalRecords(n);
  return n;
}

QWidget * OTListView::buildRecordWidget(const QSqlQuery &)
{
  qWarning( "not implemented" );
  return 0;
}
void OTListView::setTotalRecords(int n) {
  //first check if new item to show
  if (n> totalResult){
    incNav();
  }
  totalResult=n;
  int maxStart=totalResult;
  if (maxStart<0) {
    maxStart=0;
  }
  m_NavWidget->setMaxValue(maxStart);
  QString msg;
  msg.setNum( n );
  //qWarning() << "total record"+ msg;
}

void OTListView::initNavWidget()
{
  qWarning( "not implemented" );
}

void OTListView::newRecordSlot()
{
  qWarning( "not implemented" );
}

OTListViewItem* OTListView::buildTopWidget()
{
  //qWarning( "base top widget" );
  return 0;
}

QString OTListView::getQuerySentence()
{
  QString s;
  s = getOrderClause();
  if(!m_NavWidget->orderAsc() && !s.isEmpty()) {
    s=s.replace( ",", " DESC ," );
    s+=" DESC";
  }
  s = getSelectClause()+" "+getFromClause()+" "+getWhereClause()+" "+s+" "+getLimitClause();
  qWarning() << s;
  return s;
}

OTListViewItem* OTListView::buildBottomWidget()
{
  return 0;
}

QString OTListView::exportToHtml()
{
  return "";
}

bool OTListView::canPrint()
{
  return false;
}

void OTListView::doPrint()
{
  qWarning() << "get imdir "+getImDir(); 
  QPrinter printer(QPrinter::HighResolution);
  printer.setFullPage(true);
  QPrintDialog *dlg = new QPrintDialog(&printer, this);
  //m_Printer = new QPrinter (QPrinter::HighResolution);
  //m_Printer->setFullPage(true);
  //QPrintDialog *dlg = new QPrintDialog(m_Printer, this);
  //QSizeF size=m_Printer->paperSize(QPrinter::Millimeter:);
  if (dlg->exec() == QDialog::Accepted) {
    m_Printer=&printer;
    QString s= loadForHtml( getImDir(),m_Printer );
    qWarning() << "get imdir "+getImDir();
    QTextEdit edit;
    edit.setHtml( s );
    qWarning() << "print string "+ s;
    edit.document()->print(m_Printer);
    delete dlg;
  }
  m_Printer=0;
}

QString OTListView::loadForHtml(QString imDir, QPrinter* pr , int colNum)
{
  QString  result="";
  qWarning( "enterd load for html" );
  OTListViewItem* top= buildTopWidget();
  if ( top ) {
    result+=top->exportToHtml( imDir,pr );
    delete top;
  }
  int col=0;
  result+="<table>";
  QString s = getSelectClause()+" "+getFromClause()+" "
    +getWhereClause()+" "+ getOrderClause();
  qWarning() << s;
  OTListViewItem* rowWidget;
  QSqlQuery q;
  //qWarning() << "export to html query begin " << s.toLatin1( +" end" );
  //sqlite doesn't seem to support size() but q.next() valid implicates that size>0
  if(q.exec(s)) {
    while (q.next()) {
      qWarning( "ici" );
      rowWidget=dynamic_cast<OTListViewItem*>(buildRecordWidget(q) );
      if(rowWidget ) {
	qWarning( "et là" );
	result+=checkBeginRow( col );
	result+="<td>";
	result+=rowWidget->exportToHtml( imDir,pr );
	result+="</td>";
	result+=checkEndRow( col,colNum );
	delete rowWidget;

      }
    }
    finishRow( col, colNum) ;


  }
  result+="</table>";
  OTListViewItem* bot=buildBottomWidget();
  if ( bot ) {
    result+=bot->exportToHtml( imDir,pr );
    delete bot;
  }
  qWarning() << result;
  return result;
}

QString OTListView::checkBeginRow( int col )
{
  QString result="";
  if ( col==0 ) {
    result="<tr>";
  }
  return result;
}

QString OTListView::checkEndRow( int& col,int colNum )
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

QString OTListView::finishRow( int col, int colNum)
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

QString OTListView::getImDir()
{
  return OTUtils::imDir;
}

void OTListView::incNav(int steps)
{
  m_NavWidget->incRange(steps);
  //loadPage();
}

int OTListView::sort()
{
  return m_NavWidget->getSortBox()->currentIndex();
}

int OTListView::type()
{
  return m_NavWidget->getWhatBox()->currentIndex();
}

int OTListView::num()
{
  return m_NavWidget->range();
}

int OTListView::start()
{
  return m_NavWidget->getStartBox()->value();

}

bool OTListView::asc()
{
  return m_NavWidget->orderAsc();
}

int  OTListView::eventKind(){
  return m_NavWidget->eventKind();
}

void OTListView:: checkItems(int itemId){
  // first find children
  qWarning("checking items...");
  for (int i = 0; i < m_ItemList.size(); ++i) {
    OTListViewItem* item = m_ItemList.at(i);
    qWarning("found listviewItem..");
    if (item->getRecordId()==itemId)
      item->update();
    qWarning("found item to update");
  }
}
