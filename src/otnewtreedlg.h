/***************************************************************************
                          otnewtreedlg.h  -  description
                             -------------------
    begin                : jeu avr 24 2003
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

#ifndef OTNEWTREEDLG_H
#define OTNEWTREEDLG_H

#include <QDialog>
#include <ui_newtreedlg.h>

/**A dialog to edit the basic information of an established tree or a new tree.
 *@author Alain Bertrand
 */

class OTNewTreeDlg : public QDialog, public Ui::newTreeDlg  {
  Q_OBJECT
  public:
  enum OperMode { NewTree, EditTree, DeleteTree, SearchTree };
  /** the constructor for a new tree dlg*/
  OTNewTreeDlg(OperMode mode=NewTree, QWidget *parent=0);
  /** the constructor to edit a tree*/
  OTNewTreeDlg( int treeId, OperMode mode=EditTree, QWidget *parent=0);
  ~OTNewTreeDlg();

  /* execAndProceed calls exec() and proceed with the sql request */
  int execAndProceed();

  /** Id of the default new pic*/
  int m_DefaultPic;
  /** id of the pic to be displayed*/
  int m_ShowPic;
public slots:
  /** checks whether the name of the tree is not already choosen*/
  virtual void checkNameSlot();
  /** enables the originTreeBox if the type of origin is derivation ot
      cuttings*/
  virtual void reactToOriginSlot();
  /** checks whether the date is valid or not*/
  virtual void checkDateSlot();
  /** checks whether the origin tree and the tree are from the same species*/
  virtual void checkOriginTreeSlot();
  /** checks whether a valid species has been choosen*/
  virtual void checkSpeciesSlot();
  /** checks whether a valid style has been choosen*/
  virtual void checkStyleSlot();
  /** checks whether a valid origin has been choosen*/
  virtual void checkOriginSlot();
  /** launch a dlg box to enter default pic of the tree*/
  virtual void choosePicSlot();
  void picContextMenuSlot( const QPoint &globalPos );
  void checkTypeSlot();


  void revealPicInFinderSlot();
  void openPicWithFinderSlot();


protected:
  /** checks whether the ok button should be enabled*/
  void checkAcceptButton();
  /** sets the choices in all the combox box of the dlg*/
  void setUpComboBoxes();
  /** sets Current items to the comboboxes and edit fields*/
  void setEditValues();
  /** disable all editing fields Used for deleting a tree*/
  void disableEditing();
  /** id when the dlg is used for editing of the tree*/
  int m_TreeId;
  /** is name of tree OK?*/
  bool m_NameOk;
  /** should origin tree choosen ?*/
  bool m_CanHaveOriginTree;
  /** origin tree has an acceptable value?*/
  bool m_OriginTreeOk;
  /** date has an acceptable value?*/
  //bool m_DateOk;
  /** a species has been choosen ? */
  bool m_SpeciesOk;
  /** a style has been choosen?*/
  //bool m_StyleOk;
  /** a origin has been choosen?*/
  //bool m_OriginOk;
  OperMode m_Mode;	// needed for Accept activation
  // defaut picture modified ?
  bool m_PicModified;
  // the background of  nameEdit is set to red
  bool m_BgRed;
private:
  void init();
  void setShowPic(int photoId);
};

#endif
