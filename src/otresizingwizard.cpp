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

#include <QPixmap>
#include <QFile>
#include <QVariant>
#include <QDir>
#include <QFileDialog>
#include <QMessageBox>
#include <QProgressBar>
#include <QCoreApplication>
#include <QGridLayout>


#include <math.h>
#include "otutils.h"
#include "otpixlabelnodistort.h"
#include "otresizingwizard.h"
#include "otresizingthread.h"
#include "otexceptions.h"

OTResizingWizard::OTResizingWizard(int picId,bool useOriginal,QWidget *parent)
 : QDialog(parent)
{
  m_PicId=picId;
  m_UseOriginal=useOriginal;
  m_Thread=0;
  setupUi();
}


OTResizingWizard::~OTResizingWizard()
{
}

void OTResizingWizard::setupUi()
{
  QSqlQuery q;
  QString s;
  s.setNum(m_PicId);
  s="SELECT title,file_name FROM ttd_photos WHERE photoId="+s;
  if (!q.exec(s)){
    qWarning(" query in OTResizingWizard::setupUi() failed");
  }
  q.next();
  QString title= q.value(0).toString();
  QString fileName= q.value(1).toString();
  QVBoxLayout* vb= new QVBoxLayout;
  OTPixLabelNoDistort* pxLab= new OTPixLabelNoDistort(0);
  m_OriginalPath  = OTUtils::picOutDir+"/"+fileName;
  if (!QFile::exists(m_OriginalPath) || ! m_UseOriginal){
    m_OriginalPath=OTUtils::imDir+"/"+fileName;
  }
  m_Orig= QImage(m_OriginalPath);
  if (m_Orig.isNull()){
    qWarning(" null pix map in OTResizingWizard::setupUi()");
  } else {
    pxLab->setPixmap(QPixmap::fromImage(m_Orig));
  }
  pxLab->setMinimumSize(QSize(450,450));
  vb->addWidget(pxLab);
  QGridLayout* gLayout =new QGridLayout;
  
  QLabel* lab= new QLabel(tr("Current size (Kb) : "));
  gLayout->addWidget(lab,0,0);
  QString si;
  QFileInfo info(m_OriginalPath);
  //QT Fix me
  int size =(double)info.size()/(double)1024;
  si.setNum(size);
  m_CurrentSizeL= new QLabel(si);
  gLayout->addWidget(m_CurrentSizeL,0,1);
  lab= new QLabel(tr("Current difference (%) : "));
  gLayout->addWidget(lab,0,2);
  m_CurrentErrorL =new  QLabel(tr("undefined"));
  gLayout->addWidget(m_CurrentErrorL,0,3);
  lab= new QLabel(tr("Target size (Kb) : "));
  gLayout->addWidget(lab,1,0);
  m_TargetSize= new QSpinBox;
  int startVal=OTUtils::rwSize;
  if (size < startVal){
    startVal=size;
    QString s=tr("The actual size of this picture is already smaller than the target size.");
  (void)QMessageBox::information(this,"" ,s);
  }
  m_TargetSize->setMaximum(size);
  m_TargetSize->setValue(startVal);
  m_TargetSize->setMinimum(0);
  gLayout->addWidget(m_TargetSize,1,1);
  lab= new QLabel(tr("Tolerance (%) : "));
  gLayout->addWidget(lab,1,2);
  m_Tolerance= new QSpinBox;
  m_Tolerance->setValue(OTUtils::rwTolerance);
  m_Tolerance->setMaximum(50);
  m_Tolerance->setMinimum(3);
  gLayout->addWidget(m_Tolerance,1,3);

  vb->addLayout(gLayout);

   QHBoxLayout* hLayout= new QHBoxLayout;
  lab= new QLabel(tr("Save to : "));
  hLayout->addWidget(lab);
  m_NewPathEdit= new QLineEdit;
  hLayout->addWidget(m_NewPathEdit);
  m_NewPathEdit->setReadOnly(true);
  m_Choose =new QPushButton(tr("Choose..."));
  connect(m_Choose,SIGNAL(pressed()),this,SLOT(choosePath()));
  hLayout->addWidget(m_Choose);

  vb->addLayout(hLayout);

  hLayout= new QHBoxLayout;
  m_Run= new QPushButton(tr("Resize and export"));
  m_Run->setEnabled(false);
  hLayout->addWidget(m_Run);
  connect(m_Run,SIGNAL(pressed()), this, SLOT(startRun()));
  m_Cancel = new QPushButton(tr("Cancel"));
  connect(m_Cancel,SIGNAL(pressed()),this,SLOT(reject()));
  hLayout->addWidget(m_Cancel);
  vb->addLayout(hLayout);
  
  

  setLayout(vb);
  
  
}
void OTResizingWizard::startRun(){
  m_StartWidth=m_Orig.width();
  m_StartHeight=m_Orig.height();
  try{
  computeRatios();
  m_Sup=1;
  m_Inf=0;
  m_Current =1/sqrt(fabs(m_CurrentError));
  QProgressBar* bar;
  bar= new  QProgressBar( 0 );
  bar->setMaximum(0 );
  bar->setMinimum( 0 );
  bar->setWindowModality(Qt::WindowModal);
  bar->show();
  m_GoOn=true;
  sImInfo of;
  of.m_Orig=m_Orig;
  m_Thread= new OTResizingThread(this);
  m_Thread->init(of, m_StartWidth*m_Current,m_StartHeight*m_Current,false,false);
  connect(m_Thread,SIGNAL(finished()),this,SLOT(threadDone()));
  m_Thread->start();
  while (m_GoOn) {
    qApp->processEvents();
    //qWarning( "waiting" );
  }
  bar->hide();
  bar->deleteLater();
  m_Cancel->setText(tr("Finish"));
  QString s=tr("Resizing is done. Click on the Finish button.");
  (void)QMessageBox::information(this, tr("Resizing ended"),s);
  }
  catch(fileException){
    QString erS=tr("Could'not write the image file. Try to choose another location.");
    (void)QMessageBox::warning(this,tr("File Error"),erS);
  }

}
void OTResizingWizard::threadDone(){
  try{
    qWarning("thread done called");
    QImage resized=m_Thread->m_Info.m_Resized;
    if (!resized.save(m_NewPathEdit->text())){
      throw fileException();
    }
    computeRatios();
    if (m_CurrentError>1.0 ){// resized picture bigger than target
      m_Sup=m_Current;
      m_Current=(m_Sup + m_Inf)/2.0;
    } else {
      // resized picture smaller than target
      double test =1.0-m_CurrentError;
      double test2 =(double)(m_Tolerance->value())/100;
      if ((1.0-m_CurrentError)<(double)(m_Tolerance->value())/100){
	//difference inferior to tolerance
	m_GoOn=false;
	delete m_Thread;
	m_Thread=0;
      } else {
	///difference bigger than tolerance
	m_Inf= m_Current;
	m_Current=(m_Sup + m_Inf)/2.0;
      }
    }
    if (m_GoOn){
      m_Thread->init(m_Thread->m_Info, m_StartWidth*m_Current,m_StartHeight*m_Current,false,false);
      m_Thread->start();
    }
  }
  catch(fileException){
    QString erS=tr("Could'not write the image file. Try to choose another location.");
    (void)QMessageBox::warning(this,tr("File Error"),erS);
  }
}

void  OTResizingWizard::choosePath(){

  QString pName =QDir::homePath()+"/"+OTUtils::getPicName(m_PicId);
  QString s= QFileDialog::getSaveFileName(this, tr("Save File"), pName, tr("Images (*.png *.xpm *.jpg)"));
   bool r=m_Orig.save(s);
  QFileInfo info(s);
  if (info.isWritable()&& r){
    m_NewPathEdit->setText(s);
    m_Run->setEnabled(true);
  } else {
    m_Run->setEnabled(false);
    s=tr("You can't write a file there.");
    (void) QMessageBox::warning(this,tr("No write access"),s);
  }
    
}


void OTResizingWizard::computeRatios(){
  QFileInfo info(m_NewPathEdit->text());
  m_CurrentSize=(double)info.size()/(double)1024;
  QString s;
  s.setNum(m_CurrentSize);
  m_CurrentSizeL->setText(s);
  m_CurrentError = (double)(m_CurrentSize)/(double)m_TargetSize->value();
  s.setNum((int)(100 -m_CurrentError*100));
  m_CurrentErrorL->setText(s);
}

