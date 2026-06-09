/***************************************************************************
 *   Copyright (C) 2004 by Jean-Christophe Godart jc@freesoft.be           *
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
#ifndef OTNAVWIDGET_H
#define OTNAVWIDGET_H

#include "otabstractnavwidget.h"
#include "ui_navwidget.h"

/**
   A small widget which controls the range of queries of the otlistview

   @author A.Bertrand
*/
class OTNavWidget : public OTAbstractNavWidget , public Ui::NavWidget
{
    Q_OBJECT
public:
    OTNavWidget(QWidget *parent = nullptr);
    virtual ~OTNavWidget();
    void setMaxValue(int value );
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
    virtual int startBoxValue();
    virtual QSpinBox* getStartBox();
    /** sets the correct values to GUI elements*/
    virtual void fillValues(int type, int sort,
                            int range,int start,
                            bool asc);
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
