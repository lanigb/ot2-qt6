/***************************************************************************
 *   Copyright (C) 2008 by A.Bertrand                                      *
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
#ifndef OTEVENTNAVWIDGET_H
#define OTEVENTNAVWIDGET_H

#include "otabstractnavwidget.h"
#include "ui_eventnavwidget.h"

/**
   A class to manage navigation in the event view


   @author A.Bertrand <alainbe@free.fr>
*/
class OTEventNavWidget : public OTAbstractNavWidget, public Ui::EventNavWidget
{
  Q_OBJECT
  public:
  OTEventNavWidget(QWidget *parent = nullptr);

  ~OTEventNavWidget();void setMaxValue(int value );
  /** return the starting value of the widget*/
  int value();
  /** return the number of item to show*/
  int range();
  /** return the sort order */
  bool orderAsc();
  void setEnabledForward( bool enabled );
  void setEnabledBack( bool enabled );
  virtual void incRange(int steps =1);
  virtual int whatBoxIndex();
  /** delete the main grid layout and sets all the widgets in one line*/
  //void alignWidgets();
  virtual QComboBox* getWhatBox();
  virtual QComboBox* getSortBox();
  QComboBox* getKindBox();
  virtual int startBoxValue();
  virtual QSpinBox* getStartBox();
  /** sets the correct values to GUI elements*/
  virtual void fillValues(int type, int sort,
			  int range,int start,
			  bool asc);
  virtual int eventKind();
public slots:
  /** startButton pressed*/
  void goStartSlot();
  /** nextButton pressed*/
  void goNextSlot();
  /** backButton pressed*/
  void goBackSlot();
  /** enbButton pressed*/
  void goEndSlot();
  /** used as a relay to emit modified*/
  void mustEmitSlot();
  void changeOrderSlot();
  /**startBox value changed*/
  void startBoxChangedSlot();
  /**rangeBox value changed*/
  void rangeBoxChangedSlot();
  /** vhat box changed :set show to 10 and emit modified*/
  void whatBoxChangedSlot();
  /** vhat type box  changed :set show to 10 and emit modified*/
  void kindBoxChangedSlot();

signals:
  void  modified();
protected:
  virtual void resizeEvent( QResizeEvent * event );
  void changeOrderPix();
  /** the number of record in the page*/
  int m_MaxValue;
  // true : ASC, false DESC
  bool m_SortOrder;

};

#endif
