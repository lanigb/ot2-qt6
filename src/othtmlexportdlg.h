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
#ifndef OTHTMLEXPORTDLG_H
#define OTHTMLEXPORTDLG_H

#include <QDialog>
class QLineEdit;
class QGroupBox;
class QPushButton;
class QSpinBox;


/**
   @author A.Bertrand <alainbe@free.fr>
*/
class OTHtmlExportDlg : public QDialog
{
  Q_OBJECT
  public:
  OTHtmlExportDlg(QWidget* parent);

  ~OTHtmlExportDlg();
  QLineEdit* m_DirPath;
  QGroupBox* m_UseImg;
  QLineEdit* m_ImgPath;
  QGroupBox* m_UseStyleSheet;
  QLineEdit* m_StyleSheetPath;
  QPushButton* m_OkButton;
  QSpinBox* m_PicSize;
public slots:
  /** launch the file dlg to choose the dir where the
   * pages will be written*/
  void siteHomeSlot();
  /** launch the file dlg to choose the background img*/
  void backgroundImgSlot();
  /** launch the file dlg to choose the style sheet*/
  void styleSheetSlot();
  void updateOkButton();
protected:

};

#endif
