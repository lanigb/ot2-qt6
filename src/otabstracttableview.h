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
#ifndef OTABSTRACTTABLEVIEW_H
#define OTABSTRACTTABLEVIEW_H

#include <QWidget>
#include <QList>
#include <QLabel>
#include <QString>
#include <QStringList>
#include <QScrollArea>
#include <QTableWidget>
#include <QTableWidgetItem>


/**
A class  to display and edit  data

	@author A.Bertrand <alainbe@free.fr>
*/
class OTAbstractTableView : public QFrame
{
    Q_OBJECT
public:
    OTAbstractTableView(int fieldNum, QWidget* parent );

    virtual ~OTAbstractTableView();
    void init();
    bool commitChanges();
    bool noEmptyFirstCell();
    int countTotalResults();
public slots:
    virtual void addRow();
    void dispatchEventSlot(int, int);
protected:
    void setupUi();
    virtual void prepareCommit();
    virtual void fillContent();
    virtual void updateOldRow(int row);
    virtual void insertNewRow( int row );
    virtual QString canDeleteSentence( int id );
    virtual QString deleteSentence( int row );
    virtual QString updateSentence( int row );
    virtual QString insertSentence(int row);
    virtual QString toolTipStr();
    virtual int minId();
    virtual QString countString();
    virtual QString selectRowString();
    virtual QString emptyFirstCellString();
    virtual void setHeaders();
    virtual void updateGUI();

    int m_OldRowNum;
    int m_NewRowNum;
    QList<QStringList>  m_InitialContent;
    int m_FieldNum;
    QTableWidget* m_Bg;
    //QScrollArea* m_Sa;
};

#endif
