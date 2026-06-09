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
#ifndef OTICWIZARDPAGE1_H
#define OTICWIZARDPAGE1_H

#include <QWizardPage>
#include <QWizardPage>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QString>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
/**
   First page of import collection wizard

   @author A.Bertrand <alainbe@free.fr>
*/
class OTICWizardPage1 : public QWizardPage
{
  Q_OBJECT
  public:
  OTICWizardPage1(QWidget *parent = nullptr);

  ~OTICWizardPage1();
  virtual bool validatePage();
public slots :
  void  chooseLocationSlot();

protected :
  QLineEdit* pathEdit;
};

#endif
