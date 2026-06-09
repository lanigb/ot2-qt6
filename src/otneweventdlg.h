/***************************************************************************
                          otneweventdlg.h  -  description
                             -------------------
    begin                : mar jui 22 2003
    copyright            : (C) 2003 by Alain Bertrand
    email                : alainbe@free.fr
***************************************************************************/

/***************************************************************************
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/

#ifndef OTNEWEVENTDLG_H
#define OTNEWEVENTDLG_H

#include <QDialog>
#include "ui_neweventdlg.h"

/**A dialog to create a new event or edit an event not closed
 *@author Alain Bertrand
 */

class OTNewEventDlg : public QDialog,  public Ui::newEventDlg  {
    Q_OBJECT
public:
    /** eventId=0 for new event else edit event */
    /** eventId=0 && forTreeId!=0 for new event on specific tree */
    OTNewEventDlg(int eventId=0, int forTreeId=0,  QWidget* parent=0);
    ~OTNewEventDlg();
    /** count the number of tree selected for the event */
    int selectedTreeNum();
    /** execAndProceed calls exec() and proceed with the sql request */
    int execAndProceed();

public slots:
  void testReact();
    virtual void updateGuiItemSlot();
    /** update the OK button*/
    virtual void canAccept();

protected:
    /** populate the list list box with the name and index of the trees*/
    void initListBox();
    /** sets the correct values to the different gui items*/
    void setGuiValues();
    void selectTree(int treeId);
    int m_EventId;
    int m_treeId;
};

#endif
