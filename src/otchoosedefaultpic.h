/***************************************************************************
 *   Copyright (C) 2006 by A.Bertrand                                      *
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
#ifndef OTCHOOSEDEFAULTPIC_H
#define OTCHOOSEDEFAULTPIC_H

#include <QDialog>
#include <QList>

/**
	@author A.Bertrand <alainbe@free.fr>

*/

class QListWidget;
class OTPixLabelNoDistort;
class QRadioButton;
class QListWidgetItem;
struct picData {
    int picId;
    QString fileName;
    QListWidgetItem* item;
};

class OTChooseDefaultPic : public QDialog
{
    Q_OBJECT
public:
    OTChooseDefaultPic(int treeId, QWidget* parent);

    ~OTChooseDefaultPic();
    int execAndProceed();
    int m_RefPic;
    int m_ShowPic;
public slots:
    /**enable or disable the listwidget*/
    void radioButtonSlot();
    /** display the selected picture in the pixlabel*/
    void listWidgetSlot(int row);
protected:
    QListWidget* m_ListWidget;
    OTPixLabelNoDistort* m_PixLabel;
    QList<picData> m_PicList;
    QRadioButton* m_ListBut;
    int m_TreeId;


};

#endif
