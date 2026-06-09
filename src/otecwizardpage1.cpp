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
#include <QMessageBox>
#include <QVariant>
#include <QFile>

#include "otecwizardpage1.h"

OTECWizardPage1::OTECWizardPage1(QWidget *parent)
  : QWizardPage(parent)
{
  setTitle(tr("Exporting the collection to removable media"));
  setMaximumWidth(600);
  QString s=tr("This assistant will help you to export your collection to a removable media or any folder on your computer. Use  the import assistant to take back new data of the removable media to the main repository but be careful not to make any modification to the main repository in between : they will be all lost.");
  QLabel* label=new QLabel(s);
  label->setWordWrap(true);
  QVBoxLayout* vbl =new QVBoxLayout;
  vbl->addWidget(label);
  QHBoxLayout* hbl= new QHBoxLayout;
  label = new QLabel(tr("Name of the collection folder"));
  hbl->addWidget(label);
  nameEdit= new QLineEdit;
  hbl->addWidget(nameEdit);
  hbl->addSpacing(50);
  vbl->addLayout(hbl);
  hbl = new QHBoxLayout;
  label = new QLabel(tr("location : "));
  hbl->addWidget(label);
  pathEdit = new QLineEdit;
  pathEdit->setReadOnly(true);
  hbl->addWidget(pathEdit);
  QPushButton* p= new QPushButton(tr("Choose"));
  connect(p,SIGNAL(clicked()),this,SLOT(chooseLocationSlot()));
  hbl->addWidget(p);
  vbl->addLayout(hbl);
  setLayout(vbl);

  registerField("name*", nameEdit);
  registerField("path*", pathEdit);
}


OTECWizardPage1::~OTECWizardPage1()
{
}


void OTECWizardPage1::chooseLocationSlot()
{
  QString s=QFileDialog::getExistingDirectory(this, tr("Choose Directory"),
					      "",
					      QFileDialog::ShowDirsOnly);
  pathEdit->setText(s);
}


bool OTECWizardPage1::validatePage()
{ 
  QString msg;
  QFileInfo fi(field("path").toString()+field("name").toString());
  if (fi.exists())
    {
      msg=tr("A folder with this name already exists at this location. Please choose another name or location.");
      (void)QMessageBox::warning (this,tr("Folder already exists"), msg);
      return false;
    }
  QFile f(field("path").toString());
  fi.setFile(f);
   if (!fi.isWritable())
    {
      msg=tr("This program has not write access to this location. Please choose another location.");
      (void)QMessageBox::warning (this,tr("No write access"), msg);
      return false;
      
    }
  return true;
  
}
