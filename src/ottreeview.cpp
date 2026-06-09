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

#include <QComboBox>
#include <QTextStream>
#include <QFile>
#include <QPushButton>
#include <QList>
#include "ottreeview.h"
#include "otutils.h"
#include "otnavwidget.h"
#include "ottreesummary.h"
#include "otnewtreedlg.h"

OTTreeView::OTTreeView(QWidget *parent)
    : OTListView(parent)
{
    m_NewButton->setText( tr( "Add a tree") );
}


OTTreeView::~OTTreeView()
{
}


QString OTTreeView::getSelectClause() {
    return "SELECT ttd_trees.treeId";
}

QString OTTreeView::getFromClause() {
    QString result;
    result = "FROM ttd_trees";
    switch(m_NavWidget->getSortBox()->currentIndex()) {
    case kSortTreeByName:
    case kSortTreeByDate:
    default:
        break;
    case kSortTreeBySpeciesLName:
    case kSortTreeBySpeciesCName:
        result+= ",ttd_species";
        break;
    }
    return result;
}

QString OTTreeView::getWhereClause() {
    QString result;
    int i =m_NavWidget->getWhatBox()->currentIndex();
    if (i==0) {
        result="WHERE 1";
    } else {
        result.setNum(i+1);
        result="WHERE ttd_trees.status="+result;
    }
    switch( m_NavWidget->getSortBox()->currentIndex()) {
    case kSortTreeByName:
    default:
        break;
    case kSortTreeBySpeciesLName:
    case kSortTreeBySpeciesCName:
        result += " AND ttd_trees.species=ttd_species.speciesId";
        break;
    case kSortTreeByDate:
        break;
    }
    return result;
}

QString OTTreeView::getOrderClause() {
    QString result;
    switch(m_NavWidget->getSortBox()->currentIndex()) {
    case kSortTreeByName:
    default:
        result = "ORDER BY ttd_trees.name";
        break;
    case kSortTreeBySpeciesLName:
        result = "ORDER BY ttd_species.genus,ttd_species.species,ttd_species.variety";
        break;
    case kSortTreeBySpeciesCName:
        result = "ORDER BY ttd_species."+OTUtils::lang;
        break;
    case kSortTreeByDate:
        result = "ORDER BY ttd_trees.origin_date";
        break;
    }
    return result;
}

void OTTreeView::initNavWidget()
{
    OTUtils::insertTreeType( m_NavWidget->getWhatBox() );
    m_NavWidget->getSortBox()->clear();
    m_NavWidget->getSortBox()->insertItem((int) kSortTreeByName, tr( "name" ) );
    m_NavWidget->getSortBox()->insertItem((int) kSortTreeBySpeciesLName, tr( "species (latin name)" ) );
    m_NavWidget->getSortBox()->insertItem((int) kSortTreeBySpeciesCName, tr( "species (common name)" ) );
    m_NavWidget->getSortBox()->insertItem((int) kSortTreeByDate, tr( "date" ) );
    m_NavWidget->fillValues( OTUtils::treeType, OTUtils::treeSort,
                             OTUtils::treeNum, OTUtils::treeStart,OTUtils::treeAsc );


}

QWidget * OTTreeView::buildRecordWidget(const QSqlQuery &q) {
    int id= q.value( 0 ).toInt();
    OTTreeSummary* summ= new OTTreeSummary(0, id,  kSortTreeByName );
    connect( summ,  SIGNAL( reload() ), this, SLOT( loadPage() ) );
    connect( summ,
             SIGNAL( historyNewTabSig(int ) ),
             parentWidget()->parentWidget()->parentWidget()->parentWidget() ,
             SLOT(treeHistoryNewTab( int )  ) );
    return summ;
}

void OTTreeView::newRecordSlot()
{
    OTNewTreeDlg  myDlg(  OTNewTreeDlg::NewTree , this );
    if ( myDlg.execAndProceed() ) {
      //loadPage();
    }
}

bool OTTreeView::canPrint()
{
    return true;
}

QString OTTreeView::loadForHtml(QString imDir, QPrinter* pr, int colNum )
{
    return OTListView::loadForHtml( imDir, pr, 4 );
}

QString OTTreeView::getImDir()
{
    return OTUtils::thumbDir;
}
