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

#include <QCheckBox>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QPixmap>
#include <QAction>
#include <QFileSystemWatcher>
#include <QProcess>
#include <QAction>
#include <QContextMenuEvent>
#include <QMessageBox>
#include <QTextEdit>

#include "otutils.h"
#include "otnewpicbox.h"
#include "otpixlabelnodistort.h"
#include "otpicturelistwidget.h"

OTNewPicBox::OTNewPicBox(QString path,TPicType type, QWidget * parent ):
    QFrame( parent)
{
    QGridLayout* mainL = new QGridLayout;
    //QHBoxLayout* mainL=new QHBoxLayout;
    //QVBoxLayout* left =new QVBoxLayout;
    m_PixLabel=new OTPixLabelNoDistort;
    m_Timer=new QTimer( this );
    m_FileSize=0;

    //m_PixLabel->show();
    m_PixPath=path;
    //m_PixLabel->setMinimumSize( 290, 199 );
    //m_PixLabel->setGeometry( 0, 0, 290, 199 );
    //setMaximumWidth( 290);
    //setMaximumHeight( 199 );
    m_PixLabel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored );
    mainL->addWidget( m_PixLabel, 0, 0, 7, 7);
    QFileSystemWatcher* watch= new QFileSystemWatcher(this );
    watch->addPath(path );
    connect( watch, SIGNAL( fileChanged( QString ) ),
           this, SLOT( slotFileChanged(QString ) ) );

    QLabel* lab1= new QLabel( tr( "Title" ) );
    mainL->addWidget( lab1,7, 0, 1, 1 );
    m_Title=new QLineEdit;
    mainL->addWidget( m_Title,7, 1,1, 6 );
    QLabel* lab2=new QLabel( tr( "Notes" ) );
    mainL->addWidget( lab2, 8, 0,4, 1);
    m_Notes=new QTextEdit;
    m_Notes->setSizePolicy( QSizePolicy::Ignored,QSizePolicy::Ignored );
    mainL->addWidget( m_Notes,8, 1, 4, 6 );
    //QVBoxLayout* right =new  QVBoxLayout;
    QFileInfo info( m_PixPath );
    QLabel* file= new QLabel( info.fileName() );
    mainL->addWidget( file, 12,0, 1, 3 );
    m_Box = new QCheckBox;
    mainL->addWidget( m_Box,  12,6, 1, 1 );
    m_SetDefault = new QLabel( tr( "Use as default" ) );
    mainL->addWidget( m_SetDefault, 12,3 ,1,3 );
    // if ( type==kTreePicType ) {
//         m_Box->hide();
//         m_SetDefault->hide();
//     }
    //mainL->addLayout( left);
    //mainL->addLayout( right,1 );
    setLayout( mainL );
    setFrameStyle( QFrame::Box );
    connect( m_Title, SIGNAL( textChanged(const QString &) ), this, SLOT( slotTitleChanged( ) ) );
    m_EditPic= new QAction( tr( "Edit picture" ), this );
    connect( m_EditPic,  SIGNAL( triggered() ), this, SLOT(slotEditPic(  ) ) );
    m_RemovePic= new QAction( tr( "Remove this picture" ), this );
    connect( m_RemovePic,  SIGNAL( triggered() ), this, SLOT(slotRemovePic(  ) ) );
    connect( m_Box, SIGNAL(  clicked() ), this, SLOT(slotCheckBoxClicked() ) );


}


OTNewPicBox::~OTNewPicBox()
{
}


void OTNewPicBox::slotSetDefault()
{

}

void OTNewPicBox::setPixmap(QImage img)
{
    m_PixLabel->setPixmap(QPixmap::fromImage( img) );
}

void OTNewPicBox::slotFileChanged(QString s)
{
    QFileInfo fInfo( m_PixPath );
    if ( ! fInfo.exists() ) {
        //pix can't be found or read
        slotRemovePic();
    } else {
        connect( m_Timer, SIGNAL(timeout()), this, SLOT(timerSlot()));
        m_Timer->start( 500 );
        m_FileSize=fInfo.size();

    }
}

void OTNewPicBox::timerSlot()
{
    qWarning( "checking size" );
    QFileInfo fInfo( m_PixPath );
    qint64 newSize=fInfo.size();
    if ( newSize==m_FileSize ) {
        qWarning( "writing finished" );
        // the file is finished writing
        QImage pix;
        if ( !pix.load( m_PixPath ) ) {
            qWarning( "pix dont load" );
        }

        sImInfo info;
        info.m_Path=m_PixPath;
        info.m_Orig=pix;
        info.m_Resized=pix.scaled( 282, 193,Qt::KeepAspectRatio);
        emit picFileChanged( info ) ;
        m_PixLabel->setPixmap(QPixmap::fromImage(pix ));
        m_Timer->stop();
        disconnect( m_Timer, SIGNAL(timeout()), this, SLOT(timerSlot()));
    } else {
        //goes on waiting
        m_FileSize=newSize;
    }
}


bool OTNewPicBox::titleSet()
{
    return ( !m_Title->text().isEmpty() );
}

void OTNewPicBox::showDefault(bool state)
{
    m_Box->setEnabled( state );
    m_SetDefault->setEnabled( state );
}

void OTNewPicBox::contextMenuEvent( QContextMenuEvent * e )
{
    QMenu menu( this );
    menu.addAction( m_EditPic );
    menu.addAction( m_RemovePic );
    menu.exec(e->globalPos () );
}

void OTNewPicBox::slotEditPic()
{
    if (! OTUtils::graphicEditor.isEmpty() ) {
#if defined ( Q_OS_MACX )
		QProcess::startDetached("open",QStringList() << "-a" << OTUtils::graphicEditor << QStringList(m_PixPath ));
#endif
#if !defined ( Q_OS_MACX )
        QProcess::startDetached(OTUtils::graphicEditor,
                                QStringList(m_PixPath ) );
#endif
    } else {
        QString s= tr( "The graphic editor is not defined." )+"\n";
        s+=tr( "Please choose an application in the preference menu" );
        QMessageBox::warning( this, tr( "Graphic editor not defined" ),s );
    }

}

void OTNewPicBox::slotRemovePic()
{
    emit deleteMe( this );
    hide();
    //deleteLater();
}

void OTNewPicBox::slotTitleChanged()
{
    emit titleChanged();
}

QString OTNewPicBox::pixPath()
{
    return m_PixPath;
}


QString OTNewPicBox::title()
{
    return m_Title->text();
}

QString OTNewPicBox::notes()
{
    return m_Notes->toPlainText();
}

bool OTNewPicBox::isDefault()
{
    return m_Box->isChecked();
}

void OTNewPicBox::slotCheckBoxClicked()
{
    emit boxClicked( this );
}

void OTNewPicBox::updateCheckbox(OTNewPicBox* box)
{
    if ( box!=this ) {
        m_Box->setChecked( false );
    }
}

