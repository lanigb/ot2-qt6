/***************************************************************************
                          oteditpicdlg.h  -  description
                             -------------------
    begin                : mar sep 9 2003
    copyright            : (C) 2003 by Alain Bertrand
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

#ifndef OTEDITPICDLG_H
#define OTEDITPICDLG_H

#include <QStringList>
#include <QDialog>
#include "ui_editpicdlgtemp.h"
#include "otutils.h"
#include "otpicturelistwidget.h"



/**A class to edit a pic
 *@author Alain Bertrand
 */

class OTEditPicDlg : public QDialog, public Ui::editPicDlgTemp  {
    Q_OBJECT
	public:
    /** constructor for editing a pic*/
    OTEditPicDlg(int picId, QWidget *parent=0);
    ~OTEditPicDlg();

    /** execAndProceed calls exec() and proceed with the sql request */
    int execAndProceed();
    public slots:
    /** modified version of QDialog::accept() : ckeck date values and call  QDialog::accept or return*/
    void accept();

    /** update the reference combo box according to the picType box*/
    void checkTypeSlot();
    /** check whether to activate the accept menu*/
    void canAcceptSlot();

 protected:

    bool m_FileOk;
    /**when editing one pic*/
    int m_PicId;
    int m_CheckedButton;	// of resize group
    /** used to ckeck whether the RefItem has changed during the
        edit. In this case one must check that the picture was not
        the default pic of the RefItem and if it was, set its default
        pic to NULL*/
    int m_RefItem;
    int m_PicType;
    bool m_WasDefault;
};

#endif
