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
#include <QGridLayout>
#include <QSpinBox>
#include <QLabel>
#include "otutils.h"
#include "otresizingpref.h"

OTResizingPref::OTResizingPref(QWidget *parent)
 : QWidget(parent)
{
  QGridLayout* l =new QGridLayout;
  QLabel* lab = new QLabel(tr("Default file size for  \n exporting pictures (Kb)"));
  lab->setWordWrap(true);
  l->addWidget(lab,0,0);
  m_DefaultExport = new QSpinBox;
  m_DefaultExport->setValue(OTUtils::rwSize);
  m_DefaultExport->setMaximum(10000);
  m_DefaultExport->setMinimum(1);
  l->addWidget(m_DefaultExport,0,1);
  lab= new QLabel(tr("Default tolerance (%)"));
  lab->setWordWrap(true);
  l->addWidget(lab,0,2);
  m_DefautTolerance = new QSpinBox;
  m_DefautTolerance->setMaximum(50);
  m_DefautTolerance->setMinimum(1);
  m_DefautTolerance->setValue(OTUtils::rwTolerance);
  l->addWidget(m_DefautTolerance,0,3);
  QList<QSpinBox*> aux;
  lab = new QLabel(tr("No resize"));
  lab->setWordWrap(true);
  l->addWidget(lab,1,0,1,2);
  lab = new QLabel(tr("First size"));
  lab->setWordWrap(true);
  l->addWidget(lab,1,2);
  QSpinBox* spin = new QSpinBox;
  spin->setMaximum(10000);
  spin->setMinimum(1);
  spin->setValue(OTUtils::rSize2);
  l->addWidget(spin,1,3);
  aux.append(spin);
  lab = new QLabel(tr("Second size"));
  lab->setWordWrap(true);
  l->addWidget(lab,2,0);
  spin = new QSpinBox;
  spin->setMaximum(10000);
  spin->setMinimum(1);
  spin->setValue(OTUtils::rSize3);
  l->addWidget(spin,2,1);
  aux.append(spin);
  lab = new QLabel(tr("Third size"));
  lab->setWordWrap(true);
  l->addWidget(lab,2,2);
  spin = new QSpinBox;
  spin->setMaximum(10000);
  spin->setMinimum(1);
  spin->setValue(OTUtils::rSize4);
  l->addWidget(spin,2,3);
  aux.append(spin);
  lab = new QLabel(tr("Fourth size"));
  lab->setWordWrap(true);
  l->addWidget(lab,3,0);
  spin = new QSpinBox;
  spin->setMaximum(10000);
  spin->setMinimum(1);
  spin->setValue(OTUtils::rSize5);
  l->addWidget(spin,3,1);
  aux.append(spin);
  lab = new QLabel(tr("Fifth size"));
  lab->setWordWrap(true);
  l->addWidget(lab,3,2);
  spin = new QSpinBox;
  spin->setMaximum(10000);
  spin->setMinimum(1);
  spin->setValue(OTUtils::rSize6);
  l->addWidget(spin,3,3);
  aux.append(spin);
  setLayout(l);
  for (int i=0; i<aux.size(); i++){
    m_SpinList.append(aux[aux.size() -i-1]);
  }
  
}


OTResizingPref::~OTResizingPref()
{
}



void OTResizingPref::sort(){
 
  for(int x=0; x<m_SpinList.size(); x++)
    {
      int index_of_min = x;
      for(int y=x; y<m_SpinList.size(); y++)
	{
	  if(m_SpinList[index_of_min]->value()<m_SpinList[y]->value())
	    {
	      index_of_min = y;
	    }
	}
      int temp = m_SpinList[x]->value();
      m_SpinList[x]->setValue( m_SpinList[index_of_min]->value());
      m_SpinList[index_of_min]->setValue( temp);
    }
}
