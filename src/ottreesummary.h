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
#ifndef OTTREESUMMARY_H
#define OTTREESUMMARY_H

#include <QAction>
#include "otlistviewitem.h"
#include "otutils.h"

class QGridLayout;
class QLabel;

/**
A class which display a summary of a tree's data

@author A.Bertrand
*/
class OTTreeSummary : public OTListViewItem
{
    Q_OBJECT
public:
    OTTreeSummary(QWidget *parent, int recordId, TSortTree sort);

    ~OTTreeSummary();
  QString exportToHtml( QString imDir ,QPrinter* pr=0);
public slots:
/** launch the new tree dlg in edit mode*/
    void editTreeSlot();
    void addPictureSlot();
    void addEventSlot();
    void deleteTreeSlot();
    void historyNewTabSlot();
signals:
    void historyNewTabSig(int value);
protected slots:
    void contextMenuEvent ( QContextMenuEvent * e );
    void mouseDoubleClickEvent ( QMouseEvent * event );
protected:
    void fillValues();
    QGridLayout* grid;
    QLabel* variantLabel;
    QLabel* picture;
    QLabel* treeName;
    TSortTree m_Sort;
    QAction* editTree;
    QAction* deleteTree;
    QAction* addPicture;
    QAction* addEvent;
    QAction* historyNewTab;

};

#endif
