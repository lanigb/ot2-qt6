/***************************************************************************
                          otpotsummary.h  -  description
                             -------------------
    begin                : september 22 2005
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

#ifndef OTPOTDISPLAY_H
#define OTPOTDISPLAY_H

#include <QWidget>
#include <QString>
#include <QGridLayout>
#include <QLabel>

#include "otutils.h"
#include "otlistviewitem.h"
#include "otpixlabelnodistort.h"

/**A widget to display a pot, its title and its comment in the history view of a tree
 *@author Alain Bertrand
 */


class OTPotSummary : public OTListViewItem {
    Q_OBJECT
public:
    OTPotSummary(QWidget* parent, int recordId , TSortPot sort);
    ~OTPotSummary();

public slots:
    /** edit the picture data*/
    void editPotSlot();
    /** delete the picture */
    void deletePotSlot();
    /** add a picture to a pot*/
    void addPictureSlot();
    void historyNewTabSlot();
signals:
    /** launch the pot history in a new tab*/
    void historyNewTabSig(int value);

protected slots:
    void contextMenuEvent ( QContextMenuEvent * e );
    void mouseDoubleClickEvent ( QMouseEvent * event );
protected:
    /** set values to the different field of the display*/
    void fillValues();
    QLabel* m_Title;
    QLabel* m_Potter;
    QLabel* m_Date;
    OTPixLabelNoDistort* m_PicLabel ;
    //QLabel* m_PicLabel;
    QGridLayout* m_Layout;
    QAction* historyCurTab;
    QAction* historyNewTab;
    QAction* editPot;
    QAction* deletePot;
    QAction* addPicture;
};

#endif
