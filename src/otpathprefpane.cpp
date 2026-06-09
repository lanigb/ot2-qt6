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

#include <QFileDialog>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTextEdit>
#include <QString>
#include <QFileInfo>
#include <QMessageBox>
#include <QLabel>

//#include
#include "otpathprefpane.h"

OTPathPrefPane::OTPathPrefPane(QWidget *parent)
 : QWidget(parent)
{
    //setupUi(this);
    QVBoxLayout* mainLayout=new QVBoxLayout;
    QHBoxLayout* imDirLayout =new QHBoxLayout;
    QLabel* label = new QLabel( tr( "Image directory : " ) );
    imDirLayout->addWidget( label );
    imDirEdit =new QLineEdit;
    imDirLayout->addWidget( imDirEdit );
    editImDirButton= new QPushButton( tr( "Choose" ) );
    imDirLayout->addWidget( editImDirButton );
    mainLayout->addLayout( imDirLayout );

    QHBoxLayout* thumbDirLayout= new QHBoxLayout;
    label=new QLabel( tr( "Thumbnail directory : " ) );
    thumbDirLayout->addWidget( label );
    thumbDirEdit=new QLineEdit;
    thumbDirLayout->addWidget( thumbDirEdit );
    editThumbDirButton=new QPushButton( tr( "Choose" ) );
    thumbDirLayout->addWidget( editThumbDirButton );
    mainLayout->addLayout( thumbDirLayout );

    incDirBox= new QGroupBox( tr( "Use a special directory for incoming pictures" ) );
    QHBoxLayout* incDirLayout = new QHBoxLayout;
    label=new QLabel( tr( "Directory : " ) );
    incDirLayout->addWidget( label ) ;
    incDirEdit= new QLineEdit;
    incDirLayout->addWidget( incDirEdit );
    incDirButton= new QPushButton( tr( "Choose" ) );
    incDirLayout->addWidget(incDirButton );
    incDirBox->setLayout( incDirLayout );
    incDirBox->setCheckable( true );
    mainLayout->addWidget(incDirBox );

    outDirBox= new QGroupBox( tr( "Make a backup copy of accepted pictures in a special directory" ) );
    QHBoxLayout* outDirLayout = new QHBoxLayout;
    label=new QLabel( tr( "Directory : " ) );
    outDirLayout->addWidget( label ) ;
    outDirEdit= new QLineEdit;
    outDirLayout->addWidget( outDirEdit );
    outDirButton= new QPushButton( tr( "Choose" ) );
    outDirLayout->addWidget(outDirButton );
    outDirBox->setCheckable( true );
    outDirBox->setLayout( outDirLayout );
    mainLayout->addWidget(outDirBox );


    graphicEditorBox= new QGroupBox( tr( "Use Graphic editor" ) );
    QHBoxLayout* graphLayout = new QHBoxLayout;
    label=new QLabel( tr( "Graphic editor : " ) );
    graphLayout->addWidget( label ) ;
    graphEdit= new QLineEdit;
    graphLayout->addWidget( graphEdit );
    graphEditButton= new QPushButton( tr( "Choose" ) );
    graphLayout->addWidget(graphEditButton );
    graphicEditorBox->setCheckable( true );
    graphicEditorBox->setLayout( graphLayout );
    mainLayout->addWidget(graphicEditorBox );

    setLayout( mainLayout );

    connect(editImDirButton,SIGNAL(clicked()),this,SLOT(imButtonClickedSlot()));
    connect(editThumbDirButton,SIGNAL(clicked()),this,SLOT(thumbButtonClickedSlot()));
    connect(outDirButton,SIGNAL(clicked()),this, SLOT(outButtonClickedSlot()));
    connect(incDirButton,SIGNAL(clicked()),this, SLOT(incButtonClickedSlot()));
    connect(graphEditButton,SIGNAL(clicked()),this, SLOT(graphEditButtonClickedSlot() ) );
}


OTPathPrefPane::~OTPathPrefPane()
{
}


void OTPathPrefPane::imButtonClickedSlot(){
  QString fileName=QFileDialog::getExistingDirectory(this, tr("Choose Image Directory"),
						     QDir::homePath(),
						     QFileDialog::ShowDirsOnly);
  if ( !fileName.isNull()) {
    if (checkCanWrite(fileName)){
      imDirEdit->setText(fileName);
    }
  }
  validateData();
}

void OTPathPrefPane::thumbButtonClickedSlot(){
    
  QString fileName=QFileDialog::getExistingDirectory(this, tr("Choose Thumbnail Directory"),
						      QDir::homePath(),
						      QFileDialog::ShowDirsOnly);
  if ( !fileName.isNull()) {
    if (checkCanWrite(fileName)){
      thumbDirEdit->setText(fileName);
    }
  }
  validateData();
}

void OTPathPrefPane::incButtonClickedSlot(){
    
  QString fileName=QFileDialog::getExistingDirectory(this, tr("Choose a Directory for incoming pictures"),
						    QDir::homePath(),
						    QFileDialog::ShowDirsOnly);
  if ( !fileName.isNull()) {
    if (checkCanWrite(fileName)){
      incDirEdit->setText(fileName);
    }
  }
  validateData();
}

void OTPathPrefPane::outButtonClickedSlot(){
  QString fileName = QFileDialog::getExistingDirectory(this, tr("Choose a Directory for saving original pictures"),
						       QDir::homePath(),
						       QFileDialog::ShowDirsOnly);
  if ( !fileName.isNull()) {
    if (checkCanWrite(fileName)){
      outDirEdit->setText(fileName);
    }
  }
  validateData();
}
bool OTPathPrefPane::checkCanWrite(QString path,  bool silent){
    bool result=true;
    QFileInfo info(path);
    if (!info.isWritable()&& !silent){
        QString msg=tr(" You don't have write access to this directory-");
        msg+=tr("Please choose another.");
        (void)QMessageBox::critical(this, tr("Directory is not writable"),msg,
                                    QMessageBox::Ok);
        result=false;
    }
    return result;
}
bool OTPathPrefPane::validateData(){
    bool ok=true;
    ok=ok && checkCanWrite( thumbDirEdit->text(), true );
    ok=ok && checkCanWrite( imDirEdit->text(),true );
    if (incDirBox->isChecked() ) {
        ok=ok && checkCanWrite( incDirEdit->text(),true );
    }
    if (outDirBox->isChecked() ) {
        ok=ok && checkCanWrite( outDirEdit->text(),true );
    }
    emit pathOk( ok );
    return ok;
}

void OTPathPrefPane::graphEditButtonClickedSlot()
{
  //  QFileDialog* fd = new QFileDialog( this);
  //     fd->setFileMode(QFileDialog::ExistingFile  );
  QString filter;
#if defined(Q_OS_LINUX)
  filter="";
#endif
 
#if defined (Q_OS_WIN32 )
 filter =tr("Executable files");
 filter+=" (*.exe) ";
#endif

#if defined ( Q_OS_MACX )
  //filter=tr("Bundles (*.app"));
  filter="";
#endif
  QString fileName= QFileDialog::getOpenFileName(this, tr("Open Graph Editor"),
						 QDir::rootPath(),
                                                 filter);
  //QString QFileDialog::getExistingDirectory (this, tr("Open Graph Editor" , QDir::rootPath());

  if (!fileName.isNull()){
    QFileInfo info( fileName );
    if (info.exists()&& info.isExecutable ()){
      graphEdit->setText(fileName);
    }
  }
}

