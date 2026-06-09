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


#include <QStackedWidget>
#include <QSpacerItem>
#include <QString>
#include <QFile>
#include <QMessageBox>
#include <QTextStream>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QLabel>
#include <QIcon>
#include <QFileInfo>
#include <QFileDialog>
#include <QToolButton>
#include "otprefwizard.h"
#include "otutils.h"
#include "otapplication.h"
#include "otsetupwidget.h"


OTSetupWidget::OTSetupWidget( QWidget* parent ):QWidget( parent )
{
    QVBoxLayout* mainLayout= new QVBoxLayout;
    QHBoxLayout* nameLayout =new QHBoxLayout;
    QLabel* label = new QLabel( tr( "Name of database : " ) );
    nameLayout->addWidget( label );
    dirName= new QLineEdit;
    connect( dirName,  SIGNAL( textEdited(const QString& ) ), this, SLOT( dirNameChanged(const QString&) ) );
    nameLayout->addWidget( dirName );
    mainLayout->addLayout( nameLayout );

    QHBoxLayout* dirPathLayout = new QHBoxLayout;
    label= new QLabel( tr( "Directory Location : " ) );
    dirPathLayout->addWidget( label );
    dirPath= new QLineEdit;
    dirPathLayout->addWidget( dirPath );
    dirPath->setReadOnly( true );
    chooseDirPath = new QPushButton( tr( "Choose" ) );
    connect( chooseDirPath, SIGNAL( clicked() ), this, SLOT( dirPathChanged() ) );
    dirPathLayout->addWidget( chooseDirPath );
    mainLayout->addLayout( dirPathLayout );


    useGraph= new QGroupBox( tr( "Use graphic editor" ) );
    useGraph->setCheckable( true );
    useGraph->setChecked( false );
    useGraph->setMaximumHeight( 70 );
    connect( useGraph, SIGNAL( toggled( bool ) ), this, SLOT( useGraphToggled( bool ) ) );
    QHBoxLayout* graphLayout= new QHBoxLayout;
    label= new QLabel( tr( "Graphic editor : " ) );
    graphLayout->addWidget( label );
    graphPath=new QLineEdit;
    graphPath->setReadOnly( true );
    graphLayout->addWidget( graphPath );
    chooseGraphPath= new QPushButton( tr( "Choose" ) );
    connect( chooseGraphPath, SIGNAL( clicked() ), this, SLOT( graphEditorChanged() ) );
    graphLayout->addWidget( chooseGraphPath );
    QToolButton* question = new QToolButton;
    question->setIcon( QIcon( ":/question_24.png" ) );
    graphLayout->addWidget( question );
    connect( question, SIGNAL( clicked() ), this, SLOT(graphHelp( ) ) );
    useGraph->setLayout( graphLayout );
    mainLayout->addWidget( useGraph );
    setLayout( mainLayout );
    dirNameOk=false;
    dirPathOk=false;
    graphEditorOk=false;

}

OTSetupWidget::~OTSetupWidget()
{

}

void OTSetupWidget::dirNameChanged(const QString& )
{
 if ( !dirName->text().isEmpty() ) {
     dirNameOk=true;
 }else {
     dirNameOk=false;
 }
 checkData();
}

void OTSetupWidget::dirPathChanged()
{
  QString fileName =QFileDialog::getExistingDirectory(this, tr("Choose Image Directory"),
						      QDir::homePath(),
						      QFileDialog::ShowDirsOnly);
  if ( !fileName.isNull()) {
    QFileInfo info( fileName );
    if (info.exists()&& info.isWritable ()){
      dirPath->setText(fileName);
      dirPathOk=true;
    } else {
      dirPathOk=false;
    }
  }
  checkData();
}

void OTSetupWidget::graphEditorChanged()
{ 
  QString filter;
  filter =tr("Executable files");
#if defined (Q_OS_WIN32 )
  filter+=" (*.exe) ";
#endif

#if defined ( Q_OS_MACX )
  //filter=tr("Bundles (*.app"));
  filter="";
#endif
    
    QString fileName= QFileDialog::getOpenFileName(this, tr("Open Graph Editor"),
						   QDir::rootPath(),
						   filter);
  if (!fileName.isNull()){
    QFileInfo info( fileName );
    if (info.exists()&& info.isExecutable ()){
      graphPath->setText(fileName);
      graphEditorOk=true;
    } else {
      graphEditorOk=false;
    }
  }
  checkData();
}

bool OTSetupWidget::checkData()
{
    bool gOk=( useGraph->isChecked()&& graphEditorOk )|| !useGraph->isChecked();
    bool result=gOk && dirNameOk && dirPathOk;
    emit enableFinish( result );
    return result;
}

void OTSetupWidget::useGraphToggled( bool )
{
    checkData();
}

void OTSetupWidget::graphHelp()
{
    QString msg=tr( "A graphic editor is the software used to modify pictures. \n" );
    msg+=tr( "If you choose one, you will be able to launch picture modification from inside OT2. \n" );
    msg+=tr( "If you don't want to choose it now, just uncheck this box. \n" );
    msg+=tr( "If you change your mind, you can set it again in the preference dialog." );

    (void) QMessageBox::information(this, tr("Graphic editor"),msg,
                                             QMessageBox::Ok);

}
