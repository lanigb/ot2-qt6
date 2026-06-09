/***************************************************************************
                          otpicsummary.h  -  description
                             -------------------
    begin                : september 10 2005
    copyright            : (C) 2005 by Alain Bertrand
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

#ifndef OTPICSUMMARY_H
#define OTPICSUMMARY_H

#include <QWidget>
#include <QString>
#include <QGridLayout>
#include <QLabel>

#include "otutils.h"
#include "otlistviewitem.h"
#include "otpixlabelnodistort.h"

/**A widget to display a pic, its title and its comment in the history view of a tree
 *@author Alain Bertrand
 */


class OTPicSummary : public OTListViewItem {
  Q_OBJECT
  public:
  OTPicSummary(QWidget* parent, int recordId , TSortPic sort);
  ~OTPicSummary();

public slots:
  /** edit the picture data*/
  void editPicSlot();
  /** delete the picture */
  void deletePicSlot();
  /** emit the signal to open a tab with the full size pic*/
  void picFullSizeSlot();
  void resizePicSlot();
signals:
  void picFullSizeSig(int value );
protected slots:
  void contextMenuEvent ( QContextMenuEvent * e );
  void mouseDoubleClickEvent ( QMouseEvent * event );

protected:
  /** set values to the different field of the display*/
  void fillValues();
  QLabel* m_Title;
  QLabel* m_Date;
  OTPixLabelNoDistort* m_PicLabel ;
  //QLabel* m_PicLabel;
  QGridLayout* m_Layout;
  QAction* editPic;
  QAction* deletePic;
  QAction* picFullSize;
  QAction* resizePic;
};

#endif
