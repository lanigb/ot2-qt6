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
#ifndef OTEVENTSUMMARY_H
#define OTEVENTSUMMARY_H

#include <QAction>
#include "otlistviewitem.h"
#include "otutils.h"

class QGridLayout;
class QLabel;
class QTextEdit;

/**
   A class which display a summary of a event's data in a event view
   widget (that is the one displayed in the left tab of OT2)

   @author A.Bertrand
*/
class OTEventSummary : public OTListViewItem
{
  Q_OBJECT
  public:
  OTEventSummary(QWidget *parent, int recordId);

  ~OTEventSummary();
  QString exportToHtml( QString imDir,QPrinter* pr=0 );

public slots:
  /** launch the new event dlg in edit mode*/
  void editEventSlot();
  /** launch the delete event message box*/
  void deleteEventSlot();
  /**launch the close event message box*/
  void closeEventSlot();
  /** launch the history view of the tree to which the events
      belongs to*/
  void openTreeHistorySlot();

signals:
  void eventNewTabSig(int value);
  void   reload();
protected slots:
  void contextMenuEvent ( QContextMenuEvent * e );
  void mouseDoubleClickEvent ( QMouseEvent * event );
protected:
  void fillValues();
  QGridLayout* grid;
  QLabel* treeName;
  QLabel* eventKind;
  QLabel* startDate;
  QLabel* endDate;
  QLabel* notes;

  QAction* editEvent;
  QAction* deleteEvent;
  QAction* closeEvent;
  QAction* openTreeHistory;

};

#endif
