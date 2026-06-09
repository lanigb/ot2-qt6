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

#ifndef OTNEWSPECIESDLG_H

#define OTNEWSPECIESDLG_H

#include <QDialog>
#include <QPushButton>

enum TEditType {
    kEditSpecies=1,
    kEditEvents,
    kEditTrees,
    kEditPictures,
    kEditPotShapes,
    kEditTreeStyles
};


class OTAbstractTableView;

class OTNewSpeciesDlg : public QDialog {
    Q_OBJECT
public:
    OTNewSpeciesDlg( QWidget* parent=0,  TEditType type=kEditSpecies);
    ~OTNewSpeciesDlg();

public slots:
    virtual void accept();
    void addSpeciesSlot();
protected:
    OTAbstractTableView* m_View;
    QPushButton* okButton;
    QPushButton* cancelButton;
    QPushButton* addButton;
    int m_SpeciesIndex;
};



#endif
