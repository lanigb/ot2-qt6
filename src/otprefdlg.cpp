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
#include <QTabWidget>
#include <QButtonGroup>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QSpacerItem>
#include <QList>
#include <QSpinBox>

#include <algorithm>

#include "otdbprefpane.h"
#include "otpathprefpane.h"
#include "otmiscprefpane.h"
#include "otprefdlg.h"
#include "otapplication.h"
#include "otresizingpref.h"


OTPrefDlg::OTPrefDlg(QWidget *parent)
 : QDialog(parent)
{
    //setupUi( this );
    QVBoxLayout* mainLayout=new QVBoxLayout;
    QHBoxLayout* butLayout = new  QHBoxLayout;

    okButton = new QPushButton( tr( "OK" ) );
    okButton->setMinimumSize(QSize(50, 0));
    butLayout->addWidget( okButton );
    cancelButton = new QPushButton( tr( "Cancel" ) );
    cancelButton->setMinimumSize(QSize(80, 0));
    butLayout->addWidget( cancelButton );
    QSpacerItem* HSpace =new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);
    butLayout->addItem( HSpace );
    //resize( QSize(516, 348).expandedTo(minimumSizeHint()) );
    //clearWState( WState_Polished );
    tabWidget= new QTabWidget;
    tabWidget->setSizePolicy( QSizePolicy::Expanding, QSizePolicy::Expanding);
    mainLayout->addWidget( tabWidget );
    //tabWidget->setGeometry(0, 25, width(), height() -80 );
    dbPrefPane = new OTDbPrefPane(0 );
    dbPrefPane->setObjectName(QString::fromUtf8("dbPrefPane"));
    dbPrefPane->adjustSize();
    dbPrefPane->setMinimumSize( dbPrefPane->size() );
    //dbPrefPane->show();
    //dbPrefPane->setGeometry(QRect(1, 1, 601, 320));
    //dbPrefPane->setMinimumSize(QSize(601, 320));
    fillDbValues();
    pathPrefPane= new OTPathPrefPane(0);
    pathPrefPane->setObjectName(QString::fromUtf8("pathPrefPane"));
    pathPrefPane->adjustSize();
    pathPrefPane->setMinimumSize(pathPrefPane->size() );
    int minHeight=std::max( pathPrefPane->size().height(), dbPrefPane->size().height() );
    int minWidth=std::max( pathPrefPane->size().width(), dbPrefPane->size().width() );
    resizingPane = new OTResizingPref;
    resizingPane->adjustSize();
    resizingPane->setMinimumSize(resizingPane->size());
    connect(tabWidget, SIGNAL(currentChanged(int)),resizingPane,SLOT(sort()));
    miscPrefPane=new OTMiscPrefPane( 0 );


    //pathPrefPane->show();
    //pathPrefPane->setGeometry(QRect(1, 1, 601, 320));
    //pathPrefPane->setMinimumSize(QSize(601, 320));
    mainLayout->addLayout( butLayout);
    setLayout( mainLayout );
    fillPathValues();
    tabWidget->addTab( dbPrefPane, tr( "Database" ));
    tabWidget->addTab( pathPrefPane, tr( "Paths" ) );
    tabWidget->addTab(resizingPane,tr("Resizing pictures"));
    tabWidget->addTab( miscPrefPane, tr( "Miscellaneous" ) );
    tabWidget->setMinimumSize( QSize(  minWidth, minHeight ) );
    //tabWidget->setMinimumSize(tabWidget->maximumSizeHint() );
    connect( cancelButton, SIGNAL( clicked() ), this, SLOT( reject() ) );
    connect( okButton, SIGNAL( clicked() ), this, SLOT( accept() ) );

}

OTPrefDlg::~OTPrefDlg()
{
}

void OTPrefDlg::fillDbValues()
{
    if (OTUtils::dbType!=kMySql){
        dbPrefPane->sqliteGroupBox->setChecked(true);
        dbPrefPane->filePath->setText(OTUtils::dbPath);
    } else {
        dbPrefPane->sqliteGroupBox->setChecked(false);
        dbPrefPane->dbEdit->setText(OTUtils::dbName);
        dbPrefPane->userEdit->setText(OTUtils::userName);
        dbPrefPane->hostEdit->setText(OTUtils::hostName);
        dbPrefPane->passEdit->setText(OTUtils::password);
    }
}

void OTPrefDlg::setupDbPane()
{

}

void OTPrefDlg::setupPathPane()
{

}

void OTPrefDlg::fillPathValues()
{
    pathPrefPane->imDirEdit->setText(OTUtils::imDir);
    pathPrefPane->thumbDirEdit->setText(OTUtils::thumbDir);
    pathPrefPane->incDirEdit->setText(OTUtils::picIncDir);
    pathPrefPane->outDirEdit->setText(OTUtils::picOutDir);
    pathPrefPane->incDirBox->setChecked(OTUtils::usePicIncDir);
    pathPrefPane->outDirBox->setChecked(OTUtils::usePicOutDir);
    pathPrefPane->graphicEditorBox->setChecked(OTUtils::useGraphicEditor);
    pathPrefPane->graphEdit->setText(OTUtils::graphicEditor );

}

void OTPrefDlg::accept()
{
    bool ok=dbPrefPane->validateData()&& pathPrefPane->validateData();
    if ( ok ) {
        if (dbPrefPane->sqliteGroupBox->isChecked()) {
            OTUtils::dbType=kSqlite;
            OTUtils::dbPath=dbPrefPane->filePath->text();
            OTUtils::dbName="";
            OTUtils::userName="";
            OTUtils::hostName="";
            OTUtils::password="";
        } else {
            OTUtils::dbType=kMySql;
            OTUtils::dbPath="";
            OTUtils::dbName=dbPrefPane->dbEdit->text();
            OTUtils::userName=dbPrefPane->userEdit->text();
            OTUtils::hostName=dbPrefPane->hostEdit->text();
            OTUtils::password=dbPrefPane->passEdit->text();
        }
        OTUtils::imDir=pathPrefPane->imDirEdit->text();
        OTUtils::thumbDir=pathPrefPane->thumbDirEdit->text();
        OTUtils::picIncDir=pathPrefPane->incDirEdit->text();
        OTUtils::picOutDir=pathPrefPane->outDirEdit->text();
        OTUtils::graphicEditor=pathPrefPane->graphEdit->text();
        OTUtils::usePicIncDir=pathPrefPane->incDirBox->isChecked();
        OTUtils::usePicOutDir=pathPrefPane->outDirBox->isChecked();
        OTUtils::useGraphicEditor=pathPrefPane->graphicEditorBox->isChecked();
        OTApplication* ot=dynamic_cast<OTApplication*>( QApplication::instance() );
        ot->openDefaultDatabase();
        miscPrefPane->writePrefs();
	resizingPane->sort();
	OTUtils::rwSize=resizingPane->m_DefaultExport->value();
	OTUtils::rwTolerance=resizingPane->m_DefautTolerance->value();
	OTUtils::rSize2=resizingPane->m_SpinList[4]->value();
	OTUtils::rSize3=resizingPane->m_SpinList[3]->value();
	OTUtils::rSize4=resizingPane->m_SpinList[2]->value();
	OTUtils::rSize5=resizingPane->m_SpinList[1]->value();
	OTUtils::rSize6=resizingPane->m_SpinList[0]->value();
        QDialog::accept();
    }
}


