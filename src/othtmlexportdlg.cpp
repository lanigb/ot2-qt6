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
#include<QVBoxLayout>
#include<QHBoxLayout>
#include<QPushButton>
#include <QCoreApplication>
#include<QLabel>
#include<QLineEdit>
#include<QGroupBox>
#include <QMessageBox>
#include <QFileDialog>
#include <QDir>
#include <QVariant>
#include <QSpinBox>
#include "othtmlexportdlg.h"

OTHtmlExportDlg::OTHtmlExportDlg(QWidget* parent):QDialog( parent )
{
  setMinimumWidth( 500 );
  QVBoxLayout* mainL =new QVBoxLayout;
  QHBoxLayout* hl =new QHBoxLayout;
  mainL->addLayout( hl );
  QLabel* lab =new QLabel( tr( "Directory to export to : " ),this );
  hl->addWidget( lab );
  m_DirPath= new QLineEdit(this);
  m_DirPath->setReadOnly( true );
  hl->addWidget( m_DirPath );
  QPushButton* pathButton = new QPushButton( tr( "Choose..." ), this );
  hl->addWidget( pathButton );
  connect( pathButton, SIGNAL( clicked() ), this, SLOT( siteHomeSlot() ) );

  mainL->addLayout( hl );
  m_UseImg = new  QGroupBox( tr( "Use a background  picture" ), this );
  m_UseImg->setCheckable( true );
  m_UseImg->setChecked( false );
  connect( m_UseImg, SIGNAL( toggled( bool ) ), this, SLOT( updateOkButton() ) );
  hl = new QHBoxLayout;
  m_UseImg->setLayout( hl );
  mainL->addWidget( m_UseImg );
  QLabel* l=new QLabel( tr( "Picture file : " ),m_UseImg );
  hl->addWidget( l );
  m_ImgPath=new QLineEdit(m_UseImg);
  m_ImgPath->setReadOnly( true );
  hl->addWidget( m_ImgPath );
  setLayout( mainL );
  pathButton = new QPushButton( tr( "Choose..." ),m_UseImg );
  hl->addWidget( pathButton );
  connect( pathButton, SIGNAL( clicked() ), this, SLOT( backgroundImgSlot() ) );

  m_UseStyleSheet = new QGroupBox( tr( "Use a style sheet" ), this );
  m_UseStyleSheet->setCheckable( true );
  m_UseStyleSheet->setChecked( false );
  connect( m_UseStyleSheet , SIGNAL( toggled( bool ) ), this, SLOT( updateOkButton() ) );
  mainL->addWidget( m_UseStyleSheet );
  hl=new QHBoxLayout;
  m_UseStyleSheet->setLayout( hl );
  l= new QLabel( tr( "Style sheet file : " ) );
  hl->addWidget( l );
  m_StyleSheetPath= new QLineEdit( m_UseStyleSheet );
  hl->addWidget( m_StyleSheetPath );
  pathButton=new QPushButton( tr( "Choose..." ),m_UseStyleSheet );
  hl->addWidget( pathButton );
  connect( pathButton, SIGNAL( clicked() ), this, SLOT( styleSheetSlot() ) );

  hl =new QHBoxLayout;
  l= new QLabel(tr("Size of pictures "));
  hl->addWidget(l);
  m_PicSize = new QSpinBox;
  m_PicSize->setValue(600);
  m_PicSize->setMaximum(2000);
  m_PicSize->setMinimum(200);
  hl->addWidget(m_PicSize);
  
  mainL->addLayout(hl);

  hl= new QHBoxLayout;
  hl->addSpacing( 300 );
  QPushButton* cancel = new QPushButton(tr( "Cancel" ) );
  connect( cancel, SIGNAL( clicked() ), this, SLOT( reject() ) );
  hl->addWidget( cancel );
  hl->addSpacing( 20 );
  m_OkButton= new QPushButton( tr( "Export" ) );
  m_OkButton->setEnabled( false );
  m_OkButton->setDefault( true );
  hl->addWidget( m_OkButton );
  connect( m_OkButton, SIGNAL( clicked() ), this, SLOT( accept() ) );
  mainL->addLayout( hl );
  updateOkButton();



}


OTHtmlExportDlg::~OTHtmlExportDlg()
{
}

void OTHtmlExportDlg::siteHomeSlot()
{
  QString fileName = QFileDialog::getExistingDirectory(
						       this,
						       tr( "Choose a directory" ),
						       QDir::homePath(),
						       QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);

  QString msg;
  if ( !fileName.isEmpty() ) {
    QFileInfo info( fileName );
    if (info.exists()&& info.isWritable ()){
      m_DirPath->setText( fileName );
    } else {
      msg=tr( "You didn't choose a directory or you dont have write access to it. \n" );
      msg+=tr( "Please, choose another one." );
      (void) QMessageBox::warning(this, tr("Bad directory"),msg,
				  QMessageBox::Ok);

    }
  }
  updateOkButton();
}

void OTHtmlExportDlg::backgroundImgSlot()
{
  QString fileName = QFileDialog::getOpenFileName(
						  this,
						  tr( "Choose a picture" ),
						  QDir::homePath(),
						  tr( "Images")+"(*.png *.xpm *.jpg *.gif)");
  QString msg;
  if ( !fileName.isEmpty() ) {
    QFileInfo info( fileName );
    if (info.exists()&& info.isReadable ()){
      m_ImgPath->setText( fileName );
    } else {
      msg=tr( "You didn't choose a valid image file. \n" );
      msg+=tr( "Please, choose another one." );
      (void) QMessageBox::warning(this, tr("Bad image file"),msg,
				  QMessageBox::Ok);

    }
  }
  updateOkButton();
}

void OTHtmlExportDlg::styleSheetSlot()
{
  QString dir;
#if defined(Q_OS_WIN32 )
  dir=QCoreApplication::applicationDirPath ();
#else
  dir=QDir::homePath();
#endif


  QString fileName = QFileDialog::getOpenFileName(
						  this,
						  tr( "Choose a style sheet" ),
						  dir,
						  tr( "Style sheet ")+"(*.css)");
  QString msg;
  if ( !fileName.isEmpty() ) {
    QFileInfo info( fileName );
    if (info.exists()&& info.isReadable ()){
      m_StyleSheetPath->setText( fileName );
    } else {
      msg=tr( "You didn't choose a valid file. \n" );
      msg+=tr( "Please, choose another one." );
      (void) QMessageBox::warning(this, tr("Bad file"),msg,
				  QMessageBox::Ok);

    }
  }
  updateOkButton();
}

void OTHtmlExportDlg::updateOkButton()
{
  bool enable= (  !m_DirPath->text().isEmpty() );



  bool  bool2=     ( m_UseImg->isChecked() && ( !m_ImgPath->text().isEmpty() )
		     || ( !m_UseImg->isChecked() ) );


  // &&
  bool  bool3=     ( m_UseStyleSheet->isChecked() && ( !m_StyleSheetPath->text().isEmpty() )
		     || ( !m_UseStyleSheet->isChecked() ) );

  m_OkButton->setEnabled( enable && bool2 && bool3 );

}


