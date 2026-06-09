/***************************************************************************
 *   Copyright (C) 2007 by A.Bertrand                                      *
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
#ifndef OTSHEETWIDGET_H
#define OTSHEETWIDGET_H

#include <QLineEdit>
#include <QSpinBox>
#include <QTextEdit>
#include <QLabel>
#include <QScrollArea>
#include <QPushButton>
#include <QMenu>
#include <QDateEdit>
#include <QFile>


/**
   @author A.Bertrand <alainbe@free.fr>
*/
class OTSheetWidget : public QScrollArea
{
  Q_OBJECT
  public:
  /** default constructor for new sheet*/
  OTSheetWidget(QWidget* parent=0);
  /** constructor for existing sheets*/
  OTSheetWidget( int id, QWidget* parent=0 );

  ~OTSheetWidget();
  virtual bool canPrint();
  void doPrint();
  void init();
  int getSheetId();
  int getSpeciesId();
  int getOldSpeciesId();
signals:
  void setSheetMap( int sheetId,  OTSheetWidget* w );
  void updateSheetMap( int sheetId,OTSheetWidget* w );
public slots:
  void setDirtySlot();
  void setSpeciesSlot(int id);
  void validSlot();
  void deleteSlot();
  void revertSlot();
  void exportSlot();
  void htmlExportSlot();
  void importSlot();
protected:
  void initMenuActions();
  QString exportToHtml(int width =800);
  void initSpeciesActions(QMenu* menu,QString genus);
  void initVarietyActions( QMenu* menu,QString genus, QString species);
  void resizeEvent( QResizeEvent * event );
  void setupUi();
  void setValues();
  void updateButtons();
  void write( QFile* file );
  void read( QFile* file );
  void makeConnections();
  bool tryReadBudSheet( QString s );
  void manageSpecies( QString genus, QString species,
		      QString variety, QString common );
  QPushButton* m_ChooseSpecies;
  QLineEdit* m_Genus;
  QLineEdit* m_Species;
  QLineEdit* m_Variety;
  QLineEdit* m_CommonName;
  QDateEdit* m_CreationDate;
  QDateEdit* m_ModifDate;
  QFrame* m_Line;
  QSpinBox* m_USDA;
  QTextEdit* m_Generalities;
  QTextEdit* m_Propagation;
  QTextEdit* m_Care;
  QTextEdit* m_Esthetics;
  QTextEdit* m_Phyto;
  QTextEdit* m_Misc;
  QWidget* m_Bg;
  QMenu* m_Menu;

  QPushButton* m_Valid;
  QPushButton* m_Revert;
  QPushButton* m_Delete;
  QPushButton* m_Export;
  QPushButton* m_Import;


  int m_SpeciesId;
  int m_OldSpeciesId;
  int m_SheetId;
  bool m_New;
  bool m_Dirty;


};

#endif
