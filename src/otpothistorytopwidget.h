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
#ifndef OTPOTHISTORYTOPWIDGET_H
#define OTPOTHISTORYTOPWIDGET_H

#include <QString>
#include <QVariant>
#include <QWidget>
#include "otlistviewitem.h"
#include "otpixlabelnodistort.h"

/**
   Display basic data of a pot and its last picture.

   @author A.Bertrand <alainbe@free.fr>*/

class OTPotHistoryTopWidget : public  OTListViewItem {
  Q_OBJECT
  public:
  OTPotHistoryTopWidget(QWidget* parent, int recordId);

  ~OTPotHistoryTopWidget();
  QString exportToHtml( QString imDir, QPrinter* pr=0);
public slots:
  void potEditSlot();
  void deletePotSlot();
  void newPictureSlot();
protected:
  QSize computeSizeForPrinting(QPrinter* pr);
  OTPixLabelNoDistort* m_PixLabel;
  void checkRowCol( int& i, int& j );
  QAction* potEdit;
  QAction* deletePot;
  QAction* newPicture;
protected slots:
  void contextMenuEvent ( QContextMenuEvent * e );

};

#endif
