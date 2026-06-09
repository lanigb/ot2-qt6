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

#include "otapplication.h"
#include "otexceptions.h"
#include "otutils.h"
#include "otexportcollectionwizard.h"
#include "otecwizardpage1.h"
#include "otecwizardpage2.h"


OTExportCollectionWizard::OTExportCollectionWizard(QWidget *parent)
 : QWizard(parent)
{
  OTECWizardPage1* p1= new OTECWizardPage1(this);
  addPage(p1);
  m_Page2= new OTECWizardPage2(this);
  addPage(m_Page2);
//   OTECWizardPage3* p3= new OTECWizardPage3(this);
//   addPage(p3);
}


OTExportCollectionWizard::~OTExportCollectionWizard()
{
}

void OTExportCollectionWizard::reject()
{
  TWizPageState state= m_Page2->getState();
  if (state == kRunning){
    m_Page2->stop();
  } else {
    QWizard::reject();
  }
}
