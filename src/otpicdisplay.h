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
#ifndef OTPICDISPLAY_H
#define OTPICDISPLAY_H

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QList>
#include <QSize>

#include "otlistviewitem.h"

class OTPixLabelNoDistort;
class QFrame;
//class OTScalePicWidget;

/**
   A list view item to display all the information about a pic and the pic itself

   @author A.Bertrand <alainbe@free.fr>
*/
class OTPicDisplay : public  OTListViewItem
{
  Q_OBJECT
  public:
  OTPicDisplay( QWidget* parent, int recordId);
  ~OTPicDisplay();
  QString exportToHtml( QString imDir,QPrinter* pr =0 );
public slots:
  /** emit the signal to open a tab with the full size pic*/
  void picFullSizeSlot();
  void picEditSlot();
  void picDelSlot();
  void resizePicSlot();
signals:
  void picFullSizeSig(int value );
protected:
  void fillValues();
  QSize computeSizeForPrinting(QPrinter* pr);
  QHBoxLayout* HLayout;
  QVBoxLayout* VLayout;
  QVBoxLayout* mainLayout;
  QFrame* m_Frame;
  OTPixLabelNoDistort* m_PixLabel;
  QAction* picFullSize;
  QAction* editPic;
  QAction* delPic;
  QAction* resizePic;
protected slots:
  void contextMenuEvent ( QContextMenuEvent * e );



};

#endif
