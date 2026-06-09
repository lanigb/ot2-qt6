/***************************************************************************
                          otnewpicdlg.h  -  description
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

#ifndef OTNEWPICDLG_H
#define OTNEWPICDLG_H

#include <QStringList>
#include <QDialog>
#include "ui_newpicdlgtemp.h"
#include "otutils.h"
#include "otpicturelistwidget.h"



/**A class to add one or more new pics
 *@author Alain Bertrand
 */

class OTNewPicDlg : public QDialog, public Ui::newPicDlgTemp  {
    Q_OBJECT
	public:
    /** constructor for adding a new pic*/
    OTNewPicDlg(TPicType picType=kUnknownPicType, int refId=0, QWidget *parent=0);

    ~OTNewPicDlg();

    /** execAndProceed calls exec() and proceed with the sql request */
    int execAndProceed();
public slots:
    /** modified version of QDialog::accept() : ckeck date values and call  QDialog::accept or return*/
    void accept();
    /** launch a file dialog with preview */
    void chooseFileSlot();
    /** update the reference combo box according to the picType box*/
    void checkTypeSlot();
    /** check whether to activate the accept menu*/
    void canAcceptSlot();
    /** get the id of the checked radio button*/
    virtual void resizeCheckSlot(int buttonId);
    /** return the id of the button choosen in resize group*/
    int resizeButton();
    /** remove the string from the ToCommit list and add it to the Committed List*/
    void committedFile( QString fileName );
protected:
    /** check whether some of the new file names already exists */

    QStringList m_ToCommitFiles;
    QStringList m_CommittedFiles;
    QStringList m_FileNames;
    QStringList m_Titles;
    QStringList m_Notes;
    //OTPictureListWidget* m_PictureList;
    bool m_FileOk;
    int m_CheckedButton;	// of resize group
    /** used to ckeck whether the RefItem has changed during the
        edit. In this case one must check that the picture was not
        the default pic of the RefItem and if it was, set its default
        pic to NULL*/
    int m_RefItem;
    int m_PicType;
};

#endif
