/***************************************************************************
                          otnewpotdlg.h  -  description
                             -------------------
    begin                : dim 9 10  2005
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

#ifndef OTNEWPOTDLG_H
#define OTNEWPOTDLG_H

#include <QGridLayout>
#include "ui_newpotdlg.h"
#include "otpixlabelnodistort.h"

/**Class to enter a new pot or to edit a pot already entered
 *@author Alain Bertrand
 */

class OTNewPotDlg : public QDialog, Ui::NewPotDlg {
  Q_OBJECT
  public:
  /** constructor for adding a new pot*/
  OTNewPotDlg(QWidget *parent=0);
  /** constructor for editing a pot*/
  OTNewPotDlg(int potId, QWidget *parent=0);
  ~OTNewPotDlg();

  /** execAndProceed calls exec() and proceed with the sql request */
  int execAndProceed();

public slots:
  /** check whether to activate the accept menu*/
  void canAcceptSlot();
protected:
  void initCompleters();
  void setupPicLabel();
  OTPixLabelNoDistort* m_PicLabel;
  QGridLayout m_Grid;
  int m_PotId;
};

#endif
