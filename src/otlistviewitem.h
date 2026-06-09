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
#ifndef OTLISTVIEWITEM_H
#define OTLISTVIEWITEM_H

#include <QTextStream>
#include <QWidget>
#include <QList>
#include <QPrinter>

/**
A class which display data from a line in a database and which may export its contents as html information to a text stream.

@author A.Bertrand
*/
class OTListViewItem : public QWidget
{
Q_OBJECT
public:
    OTListViewItem(QWidget *parent, int recordId);

    virtual ~OTListViewItem();
  virtual QString exportToHtml(QString imDir, QPrinter* pr =0);
  int getRecordId();
  void update();
signals:
void    reload();
protected:
  virtual void fillValues();
    /** return "<tr>" or not depending of col */
    virtual QString checkBeginRow( int col );
    /** return </tr> or not depending of col, if needed
     * set col to 0 */
    virtual QString checkEndRow( int& col, int colNum );
    /** finishes the row of the print table*/
    virtual QString finishRow(  int col,  int colNum);
  virtual QString readText(QWidget* w);
    int m_RecordId;
    QList<QWidget*> m_LabelList;
};

#endif
