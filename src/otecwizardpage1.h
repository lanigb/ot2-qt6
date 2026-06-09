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
#ifndef OTECWIZARDPAGE1_H
#define OTECWIZARDPAGE1_H

#include <QWizardPage>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QString>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>

/**
   @author A.Bertrand <alainbe@free.fr>
*/
class OTECWizardPage1 : public QWizardPage
{
  Q_OBJECT
  public:
  OTECWizardPage1(QWidget *parent = nullptr);

  ~OTECWizardPage1();
  virtual bool validatePage();
public slots :
  void  chooseLocationSlot();
protected :
  QLineEdit* pathEdit;
  QLineEdit* nameEdit;

};

#endif
