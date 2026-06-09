
/***************************************************************************
                          ottreehistorytopwidget.h -  description
                             -------------------
    begin                : ven sept 10  2004
    copyright            : (C) 2004 by Alain Bertrand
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

/**A widget which displays the basic data of a tree
 *@author Alain Bertrand
 */
#ifndef OTTREEHISTORYTOPWIDGET_H
#define OTTREEHISTORYTOPWIDGET_H

#include <QString>
#include <QVariant>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFrame>
#include <QContextMenuEvent>
#include <QAction>

#include "otlistviewitem.h"
#include "otpixlabelnodistort.h"



class OTTreeHistoryTopWidget : public  OTListViewItem // {
{

  Q_OBJECT
  public:
  OTTreeHistoryTopWidget(QWidget* parent, int recordId);
  ~OTTreeHistoryTopWidget();
  virtual QString exportToHtml(QString imDir,QPrinter* pr=0);
  void fillValues();

public slots:
  void treeEditSlot();
  void newEventSlot();
  void newPictureSlot();

protected:
  QString buildAncestorString();
  QSize computeSizeForPrinting(QPrinter* pr);
  OTPixLabelNoDistort* m_PixLabel;
  QFrame* m_Frame;
  QHBoxLayout* HLayout;
  QVBoxLayout* VLayout;
  QVBoxLayout* mainLayout;
  QAction* treeEdit;
  QAction* newEvent;
  QAction* newPicture;
protected slots:
  void contextMenuEvent ( QContextMenuEvent * e );

};



#endif //OTTREEHISTORYTOPWIDGET_H
