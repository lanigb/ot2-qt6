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
#ifndef OTPOTHISTORYVIEW_H
#define OTPOTHISTORYVIEW_H

#include <otlistview.h>

/**
   Display the history of a pot.

   @author A.Bertrand <alainbe@free.fr>
*/

class OTPotHistoryView : public OTListView
{
    Q_OBJECT
public:
    OTPotHistoryView(int recordId, QWidget *parent = nullptr);

    ~OTPotHistoryView();
    virtual void buildNavWidget();
    virtual bool canPrint();
    /** im dir is the directory of images, how is an enum
     * to precise how to manage the build*/
    virtual QString loadForHtml(QString imDir, QPrinter* pr, int colNum=1 );
    int getRecordId();
protected:
    virtual void resizeEvent( QResizeEvent * event );
    virtual OTListViewItem* buildTopWidget();
    virtual QString getSelectClause();
    virtual QString getWhereClause();
    virtual QString getOrderClause();
    virtual QString getQuerySentence();

    virtual QString getSelectClause1();
    virtual QString getSelectClause2();
    virtual QString getWhereClause1();
    virtual QString getWhereClause2();
    /** init specifically the navWidget with the good values*/
    virtual void initNavWidget();
    /** returns the number of records of the count query s*/
    int countResults( QString s );
    /** countTotalRecords recomputes the total number of records
        retrieved with unlimited query */
    virtual int countTotalRecords();
    /** buildRecordWidget creates a widget for the current sql record */
    /* the widget should have background as its parent */
    /* this virtual must be implemented in the sub classes */
    virtual QWidget *buildRecordWidget(const QSqlQuery &q);
    int m_RecordId;
};

#endif
