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
#include <QStackedWidget>
#include <QSpacerItem>
#include <QString>
#include <QFile>
#include <QTextStream>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QTextEdit>
#include <QLabel>
#include <QDir>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QMessageBox>
#include <QProgressDialog>
#include <QSqlError>

#include "othomewidget.h"
#include "otprefwizard.h"
#include "otdbprefpane.h"
#include "otutils.h"
#include "otpathprefpane.h"
#include "otapplication.h"
#include "otsetupwidget.h"
#include "otexceptions.h"


OTPrefWizard::OTPrefWizard(QWidget *parent)
 : QDialog(parent)
{
   
    m_Stack= new QStackedWidget;
    QVBoxLayout* mainLayout=new QVBoxLayout;
    mainLayout->addWidget( m_Stack );
    QHBoxLayout* butLayout=new QHBoxLayout;
    previousButton= new QPushButton( tr( "Back" ) );
    previousButton->setEnabled( false );
    butLayout->addWidget(  previousButton );
    nextButton= new QPushButton( tr( "Next" ) );
    butLayout->addWidget( nextButton ) ;
    finishButton =new QPushButton( tr( "Finish" ) );
    butLayout->addWidget( finishButton ) ;
    finishButton->setEnabled( false );
    QSpacerItem* item= new QSpacerItem( 40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);;
    butLayout->addItem( item );

    cancelButton= new QPushButton( tr( "Cancel" ) );
    butLayout->addWidget( cancelButton );
    mainLayout->addLayout( butLayout );

    connect(cancelButton,SIGNAL(clicked()),this,SLOT(reject()));
    connect(finishButton,SIGNAL(clicked()),this,SLOT(accept()));
    connect(previousButton,SIGNAL(clicked()),this,SLOT(doPreviousSlot() ) );
    connect(nextButton,SIGNAL(clicked()),this,SLOT(doNextSlot() ) );


    home= new OTHomeWidget(0 );
    m_Stack->addWidget( home );
    setUp= new OTSetupWidget(0 );
    connect( setUp, SIGNAL( enableFinish( bool ) ), nextButton, SLOT(setEnabled( bool ) ) );
    m_Stack->addWidget( setUp );
    QWidget* end = new OTEndWidget( 0 );
    m_Stack->addWidget( end );
    setMinimumWidth( 600 );
    setMinimumHeight( 350 );
    setLayout( mainLayout );

}


OTPrefWizard::~OTPrefWizard()
{
}



void OTPrefWizard::accept()
{
    QDialog::accept();
}
void OTPrefWizard::doNextSlot()
{
    previousButton->setEnabled( true );
    if ( m_Stack->currentIndex()==0 ) {
        nextButton->setEnabled(setUp->checkData() );
    }
    if (  m_Stack->currentIndex()==1 ) {
        doInit();
        nextButton->setEnabled(false );
        finishButton->setEnabled(true );
    }
    m_Stack->setCurrentIndex( m_Stack->currentIndex()+1 );
    if (  m_Stack->currentIndex()==2 ) {
        previousButton->setEnabled( false );
    }
}
void OTPrefWizard::doPreviousSlot()
{
    if (m_Stack->currentIndex()==1 ) {
        nextButton->setEnabled( true );
    }
    m_Stack->setCurrentIndex(m_Stack->currentIndex()-1 );
    if ( m_Stack->currentIndex()==0 ||m_Stack->currentIndex()==2 ) {
        previousButton->setEnabled( false );
    }

}
void OTPrefWizard::createDirs()
{
    QDir dir( setUp->dirPath->text() );
    if (! dir.mkdir(tr( "./images" ) ) ) {
        throw fileException();
    }
    if (! dir.mkdir(tr( "./thumbnails" ) ) ) {
        throw fileException();
    }
    if (! dir.mkdir(tr( "./in" ) ) ) {
        throw fileException();
    }
    if (! dir.mkdir(tr( "./out" ) ) ) {
        throw fileException();
        }
}

void OTPrefWizard::initDb()
{
    QString dataFile=setUp->dirPath->text()+"/"+setUp->dirName->text()+".otq";
    QSqlDatabase db;
    db=QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(dataFile);
    if (db.open()){
        qWarning("connected");
        checkAndInitDbStructure(db);
        db.close();
        //result=true;
        OTUtils::dbConnected=true;
        qWarning() << db.driverName();
    } else {
        throw  OTDbCantOpenErr();
    }
}

void OTPrefWizard::setPrefsVariables()
{
    QString basePath= setUp->dirPath->text();
    OTUtils::imDir=basePath+tr( "/images");
    OTUtils::thumbDir=basePath+tr("/thumbnails");
    OTUtils::picIncDir=basePath+tr("/in");
    OTUtils::picOutDir=basePath+tr("/out") ;
    OTUtils::usePicIncDir=true;
    OTUtils::usePicOutDir=true;
    OTUtils::pathPrefs=true;

    OTUtils::dbType=kSqlite;
    OTUtils::dbPath=basePath+"/"+setUp->dirName->text()+".otq";
    OTUtils::dbConnected=true;

    if ( setUp->useGraph->isChecked() ) {
        OTUtils::useGraphicEditor=true;
        OTUtils::graphicEditor=setUp->graphPath->text();
    }else {
        OTUtils::useGraphicEditor=false;
        OTUtils::graphicEditor="";
    }

    OTApplication*  otApp=dynamic_cast<OTApplication*>(OTApplication::instance());
    otApp->writeSettings();
}

void OTPrefWizard::doInit()
{
    qWarning( "do init db" );
    try{
        createDirs();
        initDb();
        setPrefsVariables();
        cancelButton->setEnabled( false );
    }
    catch (fileException  ) {
        QString msg=tr("At least one directory could not be created");
        msg+=tr("Check that you have read and write  \n access to the directory");
        (void) QMessageBox::critical(this, tr("Can't create directory"),msg,
                                     QMessageBox::Ok);
    }
    catch (OTDbCantOpenErr){
        QString msg=tr("The connection to the database could not be established -");
        msg+=tr("Check that you have read and write  \n access to the file");
        msg+=tr(" or that the host, database, user, names and password are correct.");
        (void) QMessageBox::critical(this, tr("Can't connect to database"),msg,
                                     QMessageBox::Ok);
        OTUtils::dbConnected=false;
    }
    catch (OTDbCantInitErr){
        QString msg=tr("Though the connection to the database could be established, \n its ");
        msg+=tr("initialization failed. Please try to repeat this problem \n and contact ");
        msg+=tr("the author of this program");
        (void) QMessageBox::critical(this, tr("Can't initialize database"),msg,
                                     QMessageBox::Ok);
        OTUtils::dbConnected=false;
    }
    catch (userCancel ) {
        QString msg=tr("The user cancelled the process.");
        msg+=tr("The database wont be usable");
        (void) QMessageBox::critical(this, tr("User cancel"),msg,
                                     QMessageBox::Ok);
    }
}
void OTPrefWizard::checkAndInitDbStructure(QSqlDatabase &db){

    //init database structure
    QString rcFile;
    if (db.driverName()=="QSQLITE"){
        rcFile=":/base_sqlite.sql";
    } else {
        rcFile=":/base_mysql.sql";
    }
    QFile file(rcFile);
    file.open(QIODevice::ReadOnly | QIODevice::Text);
    QString s=QString::fromUtf8( file.readAll() );
    QSqlQuery q;
    QStringList queryList=s.split(";");
    //QString msg;
    //msg.setNum(  queryList.size() );
    //qWarning() << "size " + msg;
    for (int i =0; i <queryList.size();i++) {
        //qWarning() << "string "+queryList[i];
       //  if ( queryList[i].isEmpty() ) {
//             qWarning( "empty" );
//         }else {
//             qWarning( "not empty" );
//         }

        if (!q.exec(queryList[i] )){
            qWarning() << queryList[i];
            throw  OTDbCantInitErr();
        }
    }


//     OTApplication* ot=dynamic_cast<OTApplication*>( qApp );
//     if ( ot->addBSTable() ) {
//         s="UPDATE ttd_version SET minor='2' WHERE Id=1";
//         qWarning( "updating version" );
//          qWarning() << s;
//         if ( !q.exec( s ) ) {
//                  qWarning() << s;
//                  qWarning( "updating version failed" );
//              }
//     }

    rcFile=":/base_content.sql";
    file.setFileName(rcFile);
    file.open(QIODevice::ReadOnly | QIODevice::Text);
    s=QString::fromUtf8( file.readAll() );
    queryList=s.split(";");
    QProgressDialog progress(tr( "Initalizing database..." ),
                             tr( "Abort" ), 0,queryList.size(), this);
    for (int i=0; i<queryList.size(); i++) {
        progress.setValue(i);
        qApp->processEvents();
        if (!q.exec(queryList[i] ) ){
            qWarning() << "err str"+queryList[i];
            QString msg;
            throw  OTDbCantInitErr();
        }
        if (progress.wasCanceled()) {
            throw userCancel();
        }
    }
    OTApplication* app =dynamic_cast<OTApplication*>( QApplication::instance() );
    app-> checkDbVersion();

}
