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
#ifndef OTDBPREFPANE_H
#define OTDBPREFPANE_H


#include <QWidget>
#include <QSqlDatabase>

/**
   A pane used to set db preferences in the config wizard and in the pref dialog

   @author A.Bertrand
*/


#include "ui_dbprefpane.h"

class OTDbPrefPane : public QWidget, public Ui::dbPrefPane
{
    Q_OBJECT
public:
    OTDbPrefPane(QWidget *parent = nullptr);

    ~OTDbPrefPane();
    /** init the db structure and its content*/
    void checkAndInitDbStructure(QSqlDatabase &db);
public slots:

/** simulate a QButtonGroup*/
    void slotSqliteChoosen();
/** simulate a QButtonGroup*/
    void slotMySqlChoosen();
/** launch file dialog */
    void slotChooseFile();
/** checks db connection and blocks the passage to the
    next pane if the db connection fails*/
    bool validateData();
signals:
void dbPrefStatus(bool status);
protected:
    /**check whether all the tables are presents. If at least one
     table is present, hasSome is set to true*/
     bool checkAllTables(QSqlDatabase &db, bool& hasSome);
    /** check whether one table is here*/
     bool checkTable(QSqlDatabase &db,QString name);




};

#endif

