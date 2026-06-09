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
#include <QRadioButton>
#include <QGroupBox>
#include <QFileDialog>
#include <QDir>
#include <QTextStream>
#include <QString>
#include <QFile>
#include <QStringList>
#include <QSqlQuery>
#include <QMessageBox>


#include "otdbprefpane.h"
#include "otutils.h"
#include "otexceptions.h"
#include "otutils.h"
#include "otapplication.h"
OTDbPrefPane::OTDbPrefPane(QWidget *parent)
 : QWidget(parent)
{
     setupUi(this);
     connect(sqliteGroupBox,SIGNAL(toggled(bool)),this,SLOT(slotSqliteChoosen()));
     connect(mySqlGroupBox,SIGNAL(toggled(bool)),this,SLOT(slotMySqlChoosen()));
     connect(fileButton,SIGNAL(clicked()),this,SLOT(slotChooseFile()));
}


OTDbPrefPane::~OTDbPrefPane()
{
}


void OTDbPrefPane::slotSqliteChoosen(){
    //qWarning("here");
    if (sqliteGroupBox->isChecked()){
         mySqlGroupBox->setChecked(false);
    }
    else {
        mySqlGroupBox->setChecked(true);
    }

}
void OTDbPrefPane::slotMySqlChoosen(){
    //qWarning("here");
    if (mySqlGroupBox->isChecked()){
         sqliteGroupBox->setChecked(false);
    }
    else {
        sqliteGroupBox->setChecked(true);
    }

}
void OTDbPrefPane::slotChooseFile(){
    QFileDialog dlg(this);
    dlg.setFileMode(QFileDialog::AnyFile);
    dlg.setNameFilter( "OT2 files (*.otq)" );
    if (dlg.exec()){
        QString dbPath=(dlg.selectedFiles())[0];
        //qWarning() << "dbPath brut "+dbPath;
        //check and fix file name
        QFileInfo info(dbPath);
        if (info.completeSuffix()!="otq") {
            dbPath=info.filePath()+".otq";
        //qWarning() << "dbPath corrected "+dbPath;

        }
        filePath->setText(dbPath);
    }

}
bool  OTDbPrefPane::validateData(){
    bool result=false;
    try {
    //qWarning("validating db data");
        QString dataFile, host, dbName, user, pass;
        QSqlDatabase db;
        if (sqliteGroupBox->isChecked()){
            db=QSqlDatabase::addDatabase("QSQLITE");

            db.setDatabaseName(filePath->text());
        } else {
            db=QSqlDatabase::addDatabase("QMYSQL");
            db.setHostName(hostEdit->text());
            db.setDatabaseName(dbEdit->text());
            db.setUserName(userEdit->text());
            db.setPassword(passEdit->text());
        }
        if (db.open()){
            //qWarning("connected");
            checkAndInitDbStructure(db);
            db.close();
            result=true;
            OTUtils::dbConnected=true;
            //qWarning() << db.driverName();
        } else {
            throw  OTDbCantOpenErr();
        }
    }
    catch (OTDbCorruptedErr){
        QString msg=tr("The structure of this database is corrupted - Please choose another.");
        (void)QMessageBox::critical(this, tr("Database is corrupted"),msg,
                                    QMessageBox::Ok);
        OTUtils::dbConnected=false;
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
    return result;


}
void OTDbPrefPane::checkAndInitDbStructure(QSqlDatabase &db){
    bool hasSomeTables=false;
    bool hasAllTables=checkAllTables(db, hasSomeTables);
    if (hasAllTables){
        // database seems correct TODO : check integrity of every table?
        emit(dbPrefStatus(true));
    } else if (hasSomeTables){
        // database is corrupted
        throw OTDbCorruptedErr();
    }
    else {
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
        QStringList::const_iterator i;
        for (i =queryList.constBegin(); i != queryList.constEnd(); ++i) {
            if (!q.exec(*i)){
                throw  OTDbCantInitErr();
            }
            //qWarning() << (*i);
        }
        rcFile=":/base_content.sql";
        file.setFileName(rcFile);
        file.open(QIODevice::ReadOnly | QIODevice::Text);
        s=QString::fromUtf8( file.readAll() );
        queryList=s.split(";");
        for (i =queryList.constBegin(); i != queryList.constEnd(); ++i) {
            if (!q.exec(*i)){
                throw  OTDbCantInitErr();
            }
            //qWarning() << (*i);
        }
	// now update db to most recent version
	OTApplication* app =dynamic_cast<OTApplication*>( QApplication::instance() );
	app->checkDbVersion();
        emit(dbPrefStatus(true));
    }

}

/**check whether all the tables are present*/
bool OTDbPrefPane::checkAllTables(QSqlDatabase &db, bool& hasSome){
    QStringList tableNames;
    tableNames.append("ttd_events");
    tableNames.append("ttd_eventtypes");
    tableNames.append("ttd_languages");
    tableNames.append("ttd_origins");
    tableNames.append("ttd_photos");
    tableNames.append("ttd_phototypes");
    tableNames.append("ttd_potevents");
    tableNames.append("ttd_pots");
    tableNames.append("ttd_potshapes");
    tableNames.append("ttd_species");
    tableNames.append("ttd_styles");
    tableNames.append("ttd_trees");
    tableNames.append("ttd_treetypes");
    //tableNames.append("ttd_version");
    //.append("ttd_autoinc");
    bool hasTable;
    bool result=true;
    hasSome=false;
    QStringList::const_iterator i;
    for(i=tableNames.constBegin();i!=tableNames.constEnd();++i){
        hasTable=checkTable(db,(*i));
        result=result &&  hasTable;
        hasSome=hasSome ||hasTable;
    }
    return result;
}
    /** check whether one table is here*/
bool OTDbPrefPane::checkTable(QSqlDatabase &db,QString name){
    bool result=false;
    QStringList stList=db.tables ( QSql::Tables );
    QStringList::const_iterator i;
    for (i =stList.constBegin(); i != stList.constEnd(); ++i) {
        if ((*i)==name){
            result=true;
        }
    }
    return result;
}
