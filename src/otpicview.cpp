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
#include "otpicview.h"
#include "otutils.h"
#include "otnavwidget.h"
#include "otpicsummary.h"
#include "otnewpicdlg.h"
#include "otapplication.h"

OTPicView::OTPicView(QWidget *parent)
    : OTListView(parent)
{
    m_NewButton->setText( tr( "Add a picture") );
}


OTPicView::~OTPicView()
{
}


QString OTPicView::getSelectClause() {
    QString result;
    result = "SELECT ttd_photos.photoId";
    switch(m_NavWidget-> getSortBox()->currentIndex()) {
    case kSortPicByTitle:
    case kSortPicByFileName:
    case kSortPicByDate:
    default:
        break;
    case kSortPicByRefName:
        int type=m_NavWidget-> getWhatBox()->currentIndex();
        result+= ", CASE ttd_photos.kind ";
        if(type==kAllPics || type==kTreePics)
            result+= "WHEN 1 THEN ttd_trees.name ";
        if(type==kAllPics || type==kPotPics)
            result+= "WHEN 2 THEN ttd_pots.name ";
        result+= "ELSE ttd_photos.title END AS thename";
        break;
    }
    return result;
}

QString OTPicView::getFromClause() {
     QString result;
     result = "FROM ttd_photos";
     switch(m_NavWidget->getSortBox()->currentIndex() ) {
     case kSortPicByTitle:
     case kSortPicByFileName:
     case kSortPicByDate:
     default:
         break;
     case kSortPicByRefName:
         int type=m_NavWidget->getWhatBox()->currentIndex();
         if(type==kAllPics || type==kTreePics)
             result+= " LEFT JOIN ttd_trees ON ttd_photos.kind=1 AND ttd_photos.refId=ttd_trees.treeId";
         if(type==kAllPics || type==kPotPics)
             result+= " LEFT JOIN ttd_pots ON ttd_photos.kind=2 AND ttd_photos.refId=ttd_pots.potId";
         break;
     }
     return result;
}

QString OTPicView::getWhereClause() {
    QString result, num;
    int picType=m_NavWidget->getWhatBox()->currentIndex();
        if(picType==kAllPics) {
            result= "WHERE 1";
	} else {
            num.setNum(picType);
            result= "WHERE ttd_photos.kind="+num;

	}
        return result;
}

QString OTPicView::getOrderClause() {
    QString result;
    switch(m_NavWidget->getSortBox()->currentIndex()) {
     case kSortPicByTitle:
        result = "ORDER BY ttd_photos.title";
        break;
    case kSortPicByFileName:
        result = "ORDER BY ttd_photos.file_name";
        break;
    case kSortPicByRefName:
        result = "ORDER BY thename";
        break;
    case kSortPicByDate:
        result = "ORDER BY ttd_photos.date";
        break;
    default:
        result = "ORDER BY ttd_photos.title";
    }
    return result;
}

void OTPicView::initNavWidget()
{
    QComboBox* box= m_NavWidget->getWhatBox();
    box->clear();
//     m_NavWidget->getWhatBox()->clear();
//     //
//     m_NavWidget->getWhatBox()->insertItem((int) kAllPics, tr( "all pictures" ) );
//     m_NavWidget->getWhatBox()->insertItem((int)kTreePics,tr( "tree pictures" ) );
//     m_NavWidget->getWhatBox()->insertItem((int)kPotPics, tr( "pot pictures" ) );
//     m_NavWidget->getWhatBox()->insertItem((int)kKokufuPicType, tr( "Kokufu" ) );
    OTUtils::insertPhotoTypeChoice( box );

    m_NavWidget->getSortBox()->clear();
    m_NavWidget->getSortBox()->insertItem((int) kSortPicByTitle, tr( "title" ) );
    m_NavWidget->getSortBox()->insertItem((int) kSortPicByFileName, tr( "file name" ) );
    m_NavWidget->getSortBox()->insertItem((int) kSortPicByRefName, tr( "reference name" ) );
    m_NavWidget->getSortBox()->insertItem((int) kSortPicByDate, tr( "date" ) );
    m_NavWidget->fillValues( OTUtils::picType, OTUtils::picSort,
                             OTUtils::picNum, OTUtils::picStart,
                             OTUtils::picAsc);
}

QWidget * OTPicView::buildRecordWidget(const QSqlQuery &q) {
    int id= q.value( 0 ).toInt();
    OTPicSummary* summ= new OTPicSummary(0, id,( TSortPic ) m_NavWidget->getSortBox()->currentIndex());
    connect( summ,  SIGNAL( reload() ), this, SLOT( loadPage() ) );
    connect( summ,
             SIGNAL( picFullSizeSig(int ) ),
             parentWidget()->parentWidget()->parentWidget()->parentWidget() ,
              SLOT(picFullSizeNewTab( int )  ) );
    return summ;
}

void OTPicView::newRecordSlot()
{
     OTNewPicDlg  myDlg(kUnknownPicType, 0,0 );
     (void)myDlg.execAndProceed();
}

bool OTPicView::canPrint()
{
    //qWarning( "pic view" );
    return false;
}

