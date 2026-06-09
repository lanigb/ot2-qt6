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
#ifndef OTAPPLICATION_H
#define OTAPPLICATION_H


#include <QApplication>
#include <QSqlDatabase>

#include "otutils.h"

/**
   @author A.Bertrand
*/
class OTMainWindow;
class QTranslator;

class OTApplication : public QApplication
{
  Q_OBJECT
  public:
  /** constructor */
  OTApplication(int argc, char *argv[]);
  /** destructor */
  ~OTApplication();
  /** load the settings*/
  void readSettings();
  /** write the settings*/
  void writeSettings();
  /** find the good qm file and load the translator*/
  void loadTranslator();
  QSqlDatabase getDefaultDbConnexion();
  void setDefaultDbConnexion(QSqlDatabase db);
  void checkDbVersion();

  void showHelp(const QString &helpPage, const QString &anchor=QString());
  /** close the db and open the Db defined in the prefs*/
  void openDefaultDatabase();
  bool addBSTable();
  bool addDutch(); 
  bool addSpanish();

OTMainWindow  *otetsudaiqt;
  QTranslator *tor;
#if !defined(Q_OS_MACX)
  //QAssistantClient *assistant;
#endif
signals :
  /** when emitted, the views using this connection should react to the new situation*/
  void connectionChanged( bool );
protected:
  /**check whether all the tables are presents. If at least one
     table is present, hasSome is set to true*/
  bool checkAllTables(QSqlDatabase &db, bool& hasSome);
  /** check whether one table is here*/
  bool checkTable(QSqlDatabase &db,QString name);
  void addDutchStructure();
  void addDutchContent();
  void addSpanishStructure();
  void addSpanishContent();
  //default connection to db
  QSqlDatabase defaultDb;
  int failedNumber;

};

#endif
