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
#include <QComboBox>
#include <QPushButton>
#include "otpotview.h"
#include "otutils.h"
#include "otnavwidget.h"
#include "otpotsummary.h"
#include "otnewpotdlg.h"

OTPotView::OTPotView(QWidget *parent)
    : OTListView(parent)
{
    m_NewButton->setText( tr( "Add a pot") );
}


OTPotView::~OTPotView()
{
}


QString OTPotView::getSelectClause() {
    return "SELECT ttd_pots.potId";
}

QString OTPotView::getFromClause() {
    QString result;
    result="FROM ttd_pots";
    switch(m_NavWidget->getWhatBox()->currentIndex()) {
    case kAllPots:
    default:
        break;
    case kFreePots:
    case kInUsePots:
        result+=",ttd_potevents";
        break;
    }
    return result;
}

QString OTPotView::getWhereClause() {
    QString result;
    switch(m_NavWidget->getWhatBox()->currentIndex()) {
    case kAllPots:
    default:
        result="WHERE 1";
        break;
    case kFreePots:
        result="WHERE ttd_pots.potId=ttd_potevents.potId ";
        result+="AND ttd_potevents.end_date='0000-00-00' ";
        result+="AND ttd_potevents.treeId IS NULL";
        break;
    case kInUsePots:
        result="WHERE ttd_pots.potId=ttd_potevents.potId ";
        result+="AND ttd_potevents.end_date='0000-00-00' ";
        result+="AND ttd_potevents.treeId IS NOT NULL";
        break;
    }
    return result;
}

QString OTPotView::getOrderClause() {
    QString result;
    switch(m_NavWidget->getSortBox()->currentIndex()) {
    case kSortPotByName:
    default:
        result = "ORDER BY ttd_pots.name";
        break;
    case kSortPotByPotter:
        result = "ORDER BY ttd_pots.potter";
        break;
    case kSortPotByDate:
        result = "ORDER BY ttd_pots.date";
        break;
    }
    return result;
}

void OTPotView::initNavWidget()
{
    m_NavWidget->getWhatBox()->clear();
    m_NavWidget->getWhatBox()->insertItem( ( int )kAllPots, tr( "all pots" ) );
    m_NavWidget->getWhatBox()->insertItem(( int )kFreePots, tr( "free pots" ) );
    m_NavWidget->getWhatBox()->insertItem(( int )kInUsePots, tr( "in use pots" ) );
    m_NavWidget->getSortBox()->clear();
    m_NavWidget->getSortBox()->insertItem(( int )kSortPotByName, tr( "name" ) );
    m_NavWidget->getSortBox()->insertItem(( int )kSortPotByPotter, tr( "potter" ) );
    m_NavWidget->getSortBox()->insertItem(( int )kSortPotByDate, tr( "date" ) );
    m_NavWidget->fillValues( OTUtils::potType, OTUtils::potSort,
                             OTUtils::potNum, OTUtils::potStart,
                             OTUtils::potAsc);


}

QWidget * OTPotView::buildRecordWidget(const QSqlQuery &q) {
    int id= q.value( 0 ).toInt();
    OTPotSummary* summ= new OTPotSummary(0, id,( TSortPot ) m_NavWidget->getSortBox()->currentIndex());
    connect( summ,  SIGNAL( reload() ), this, SLOT( loadPage() ) );
    connect( summ,
             SIGNAL( historyNewTabSig(int ) ),
             parentWidget()->parentWidget()->parentWidget()->parentWidget() ,
             SLOT(potHistoryNewTab( int )  ) );
    return summ;
}

void OTPotView::newRecordSlot()
{
    OTNewPotDlg  myDlg;
    if ( myDlg.execAndProceed() ) {
      //loadPage();
    }
}

bool OTPotView::canPrint()
{
    //qWarning( "pot view " );
    return false;
}

