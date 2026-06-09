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
#ifndef OTTABLEVIEW_H
#define OTTABLEVIEW_H


class OTSpeciesRow;
class QScrollArea;
class OTTableView;
class QLabel;
#include "otabstracttableview.h"

/**
A class with headers and a scroll area, to display
species data. should be called in OTSpeciesTableView

	@author A.Bertrand <alainbe@free.fr>
*/
class OTTableView : public OTAbstractTableView{

    Q_OBJECT

public:
    OTTableView(QWidget* parent);

    ~OTTableView();
public slots:
    void dispatchEventSlot(int, int);
protected:
    virtual QString countString();
    virtual QString selectRowString();
    virtual QString deleteSentence( int row );
    virtual QString updateSentence( int row );
    virtual QString insertSentence( int row );
    virtual QString canDeleteSentence( int id );
    virtual void prepareCommit();
    virtual QString toolTipStr();
    virtual QString emptyFirstCellString();
    virtual void setHeaders();
    void genusChanged(int row);
    void speciesChanged( int row );
  bool m_Initialized;
};

#endif
