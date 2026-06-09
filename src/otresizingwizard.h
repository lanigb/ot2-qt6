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
#ifndef OTRESIZINGWIZARD_H
#define OTRESIZINGWIZARD_H

#include <QFileInfo>
#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QRadioButton>
#include <QSpinBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QString>
#include <QSqlQuery>
#include <QImage>

class OTResizingThread;
/**
A dialog to resize a pic and save it for (mostly) use in internet forums.

	@author A.Bertrand <alainbe@free.fr>
*/
class OTResizingWizard : public QDialog
{
Q_OBJECT
public:
  OTResizingWizard(int picId,bool useOriginal = true, QWidget *parent = nullptr);

    ~OTResizingWizard();
public slots :
  void startRun();
  void threadDone();
  void choosePath();

protected:
  void setupUi();
  void computeRatios();
  QString m_OriginalPath;
  bool m_UseOriginal;
  QImage m_Orig;
  double m_Sup;
  double m_Inf;  
  double m_Current;
  int m_StartWidth;
  int m_StartHeight;
  int m_CurrentSize;
  double m_CurrentError;
  int m_PicId;
  QSpinBox* m_TargetSize;
  QSpinBox* m_Tolerance;
  QLabel* m_CurrentSizeL;
  QLabel* m_CurrentErrorL;
  QLineEdit* m_NewPathEdit;
  QPushButton* m_Choose;
  QPushButton* m_Run;
  QPushButton* m_Cancel;
  bool m_GoOn;
  OTResizingThread* m_Thread;


};

#endif
