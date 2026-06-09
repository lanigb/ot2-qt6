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
#ifndef OTABSTRACTNAVWIDGET_H
#define OTABSTRACTNAVWIDGET_H
#include <QWidget>
#include <QComboBox>
#include <QSpinBox>

/**
   An abstract class to make a common ancestor to the "in one line" navwidget and the "grid" navwidget

   @author A.Bertrand <alainbe@free.fr>
*/
class OTAbstractNavWidget : public QWidget{
  Q_OBJECT
  public:
  OTAbstractNavWidget(QWidget *parent =0 );

  ~OTAbstractNavWidget();
  virtual void setMaxValue(int value )=0;
  /** return the number of item to show*/
  virtual int range()=0;
  /** return the sort order */
  virtual bool orderAsc()=0;
  virtual QComboBox* getWhatBox()=0;
  virtual QComboBox* getSortBox()=0;
  virtual QSpinBox* getStartBox()=0;
  virtual void incRange(int steps =1 )=0;
  virtual int startBoxValue()=0;
  virtual int eventKind();
  /** sets the correct values to GUI elements*/
  virtual void fillValues(int type, int sort,
			  int range,int start,
			  bool asc)=0;

};

#endif
