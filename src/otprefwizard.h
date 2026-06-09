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
#ifndef OTPREFWIZARD_H
#define OTPREFWIZARD_H

#include <QDialog>
#include <QVBoxLayout>
#include "otutils.h"





/**
   A class to support the different pane used for the prefs presented in a sequential manner

   @author A.Bertrand

*/
class QStackedWidget;
class OTSetupWidget;

class OTPrefWizard : public QDialog
{
    Q_OBJECT
public:
    OTPrefWizard(QWidget *parent = nullptr);

    ~OTPrefWizard();

    // dialog variable to store the answers
    TDbType dbType;
    QString dbPath;
    QString dbName;
    QString userName;
    QString hostName;
    QString password;


    QString imDir;
    QString thumbDir;
    QString picIncDir;
    QString picOutDir;
    bool usePicIncDir;
    bool usePicOutDir;

    QPushButton* cancelButton;
    QPushButton* nextButton;
    QPushButton* finishButton;
    QPushButton* previousButton;
public slots:
    void doNextSlot();
    void doPreviousSlot();
    virtual void accept();
protected:

    /** init the db structure and its content*/
    void checkAndInitDbStructure(QSqlDatabase &db);
    void doInit();
    void createDirs();
    void initDb();
    void setPrefsVariables();
    QStackedWidget* m_Stack;
    QWidget* home;
    OTSetupWidget* setUp;




};

#endif
