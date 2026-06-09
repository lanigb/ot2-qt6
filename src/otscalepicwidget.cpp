/***************************************************************************
 *   Copyright (C) 2006 by A.Bertrand                                      *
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

#include <QDebug>
#include <QString>
#include <QSqlQuery>
#include <QVariant>
#include <QLabel>
#include <QImage>
#include <QPixmap>
#include <QAction>
#include <QMenu>
#include <qevent.h>
#include <QVBoxLayout>
#include <QFileDialog>
#include <QDir>
#include <QFileInfo>
#include <QMessageBox>
#include <QProcess>




#include <algorithm>
#include "otmainwindow.h"
#include "otexceptions.h"
#include "otscalepicwidget.h"
#include "otutils.h"
OTScalePicWidget::OTScalePicWidget(int recordId, QWidget* parent):
    QWidget( parent )

{
    m_Scale=1;
    m_DoScale=true ;
    m_RecordId=recordId;
    loadImage();
    QVBoxLayout* mainLayout= new QVBoxLayout;
    m_Scroll =new QScrollArea;
    mainLayout->addWidget( m_Scroll );
    setLayout( mainLayout );
    m_PixLabel= new QLabel( this );
    m_PixLabel->setSizePolicy( QSizePolicy::Fixed,QSizePolicy::Fixed );
    m_PixLabel->setAlignment( Qt::AlignHCenter|Qt::AlignVCenter );
    //m_PixLabel->setScaledContents( true );
    //m_PixLabel->show();
    m_Scroll->setWidget( m_PixLabel );
    //
    //qWarning( "WidgetSet" );
    fitToWindow =new QAction( tr( "Fit to window" ),this );
    fullSize=new QAction( tr( "See full size" ),this );
    zoomIn=new QAction( tr( "Zoom in" ),this );
    zoomOut=new QAction( tr( "Zoom out" ),this );
    saveAs=new QAction( tr( "Save as" ),this );
    openInEditor=new QAction( tr( "Open in image editor" ),this );
    saveOriginalAs=new QAction( tr( "Save original as" ),this );
    openOriginalInEditor=new QAction( tr( "Open original in image editor" ),this );
    editPic=new QAction( tr( "Edit picture" ), this );
    deletePic=new QAction( tr("Delete picture" ), this );

  resizePic= new QAction(tr("Resize and export original picture"),this);
  connect(resizePic,SIGNAL(triggered()),this,SLOT(resizePicSlot()));
  resizeReducedPic= new QAction(tr("Resize and export  picture"),this);
  connect(resizeReducedPic,SIGNAL(triggered()),this,SLOT(resizeReducedPicSlot()));

    connect(fullSize,SIGNAL(triggered()),this,SLOT(fullSizeSlot( )));
    connect(zoomIn,SIGNAL(triggered()),this,SLOT(zoomInSlot( )));
    connect(zoomOut,SIGNAL(triggered()),this,SLOT(zoomOutSlot( )));
    connect(fitToWindow,SIGNAL(triggered()),this,SLOT(fitToWindowSlot( )));
    connect(saveAs,SIGNAL(triggered()),this,SLOT(saveAsSlot( )));
    connect(openInEditor,SIGNAL(triggered()),this,SLOT(openInEditorSlot( )));
    connect(saveOriginalAs,SIGNAL(triggered()),this,SLOT(saveOriginalAsSlot( )));
    connect(openOriginalInEditor,SIGNAL(triggered()),this,SLOT(openOriginalInEditorSlot( )));
    connect(editPic,SIGNAL(triggered()),this,SLOT(editPicSlot( )));
    connect(deletePic,SIGNAL(triggered()),this,SLOT(deletePicSlot( )));
    //qWarning( "actions created" );

}


OTScalePicWidget::~OTScalePicWidget()
{
}

void OTScalePicWidget::resizeEvent( QResizeEvent * event )
{
    QWidget::resizeEvent( event );
    actualizePixmap();
}

void OTScalePicWidget::actualizePixmap()
{
    int pWidth=( double )m_Scroll->width()* ( double )m_Scale-15;
    int pHeight=( double )m_Scroll->height()*( double )m_Scale-15;

    //qWarning( "not yet 1" );

    QImage temp=m_Image.scaled(pWidth,pHeight,Qt::KeepAspectRatio )  ;
    if ( m_Scale<=1.0 ) {
        pWidth=m_Scroll->width()-20;
        pHeight=m_Scroll->height()-20;
        m_Scroll->setFrameStyle( QFrame::NoFrame );
    } else {
        m_Scroll->setFrameStyle( 54 );//default style for QScrollArea
    }
    //qWarning( "not yet 2" );
    m_PixLabel->setGeometry( 0, 0, pWidth, pHeight );
    if (m_DoScale ) {
        m_PixLabel->setPixmap(QPixmap::fromImage(temp ) ) ;
    } else {
        pWidth=std::max( m_Image.width(), m_Scroll->width()-15 );
        pHeight=std::max( m_Image.height(), m_Scroll->height()-15 );
        m_PixLabel->setGeometry( 0, 0, pWidth,pHeight );
        m_PixLabel->setPixmap(QPixmap::fromImage( m_Image ) );
        m_Scroll->setFrameStyle(54 );//default style for QScrollArea
    }
    //qWarning( "actualize end" );
}

void OTScalePicWidget::contextMenuEvent( QContextMenuEvent * e )
{
    QMenu menu( this );
    QMenu zoomMenu( tr( "Zoom" ), this );
    zoomMenu.addAction( fitToWindow );
    zoomMenu.addAction( fullSize );
    zoomMenu.addAction( zoomIn );
    zoomMenu.addAction( zoomOut);
    ( void* )menu.addMenu( &zoomMenu );
    QMenu fileMenu( tr( "File" ), this );
    fileMenu.addAction( saveAs );
    fileMenu.addAction( openInEditor );
    fileMenu.addAction(resizeReducedPic);
    fileMenu.addAction( saveOriginalAs );
    fileMenu.addAction( openOriginalInEditor );
    fileMenu.addAction(resizePic);
    ( void* )menu.addMenu( &fileMenu );
    QMenu dataMenu(tr( "Data" ),  this );
    dataMenu.addAction( editPic );
    dataMenu.addAction( deletePic );
     ( void* )menu.addMenu( &dataMenu );
    menu.exec(e->globalPos () );
}

void OTScalePicWidget::fitToWindowSlot()
{
    m_DoScale=true;
    m_Scale=1;
    actualizePixmap();
}

void OTScalePicWidget::fullSizeSlot()
{
    m_DoScale=false;
    //m_Scale=std::min (( double )width()/( double )m_Image.width(),
    //                 ( double )height()/( double )m_Image.height() );
    actualizePixmap();
}

void OTScalePicWidget::zoomInSlot()
{
    m_DoScale=true;
    m_Scale= ( double )m_Scale *( double) 1.25 ;
    QString msg;
    msg.setNum( m_Scale );
    //qWarning() << "scale "+msg;
    actualizePixmap();
}

void OTScalePicWidget::zoomOutSlot()
{
    m_DoScale=true;
    m_Scale= ( double )m_Scale/( double )1.25;
   QString msg;
    msg.setNum( m_Scale );
    //qWarning() << "scale "+msg;
    actualizePixmap();
}

void OTScalePicWidget::saveAsSlot()
{
    saveImage( m_Image );

}

void OTScalePicWidget::openInEditorSlot()
{
  //QProcess gimp;
  if (! OTUtils::graphicEditor.isEmpty() ) {
#if defined ( Q_OS_MACX )
    QString filePath=OTUtils::imDir+"/"+imageFile();
    QProcess::startDetached("open",QStringList() << "-a" << OTUtils::graphicEditor << filePath );
#endif
#if !defined ( Q_OS_MACX )
    QProcess::startDetached(OTUtils::graphicEditor,
			    QStringList(OTUtils::imDir+"/"+imageFile() ) );
#endif
  } else {
    QString s= tr( "The graphic editor is not defined." )+"\n";
    s+=tr( "Please choose an application in the preference menu" );
    QMessageBox::warning( this, tr( "Graphic editor not defined" ),s );
  };
}

void OTScalePicWidget::saveOriginalAsSlot()
{
    QString s, path;
    QSqlQuery q;
    QImage img;
    s.setNum( m_RecordId );
    s="SELECT * FROM ttd_photos WHERE photoId='"+s+"'";
    //qWarning() << s;
    if ( q.exec( s ) ) {
        q.next();
        path=OTUtils::picOutDir+"/"+ q.value(6 ).toString();
        QFileInfo info( path );
        if ( info.exists() &&
             info.isReadable() &&
             info.size()>0 &&
            img.load( path )) {
            saveImage( img );
            return;
        }
    }
   QString str;
        str="The image could not be found.\n";
        str+=" Check that you have permission to read the file ";
        str+= "and that it is present in the directory for original pictures.";
        QMessageBox::warning(this, "warning", str ,
                             QMessageBox::Ok);
}

void OTScalePicWidget::openOriginalInEditorSlot()
{
  if (! OTUtils::graphicEditor.isEmpty() ) {
#if defined ( Q_OS_MACX )
    QString filePath=OTUtils::picOutDir+"/"+imageFile();
    QProcess::startDetached("open",QStringList() << "-a" << OTUtils::graphicEditor << filePath );
#endif
#if !defined ( Q_OS_MACX )
    QProcess::startDetached(OTUtils::graphicEditor,
			    QStringList(OTUtils::picOutDir+"/"+imageFile() ) );
#endif
  } else {
    QString s= tr( "The graphic editor is not defined." )+"\n";
    s+=tr( "Please choose an application in the preference menu" );
    QMessageBox::warning( this, tr( "Graphic editor not defined" ),s );
  }; 
  //QProcess::startDetached(OTUtils::graphicEditor,
  //           QStringList( OTUtils::picOutDir+"/"+imageFile() ) );

}

void OTScalePicWidget::editPicSlot()
{
    emit requestPicEdit();
}

void OTScalePicWidget::deletePicSlot()
{
    emit requestPicDel();
}

void OTScalePicWidget::saveImage( QImage& img )
{
    QString s = QFileDialog::getSaveFileName(
        this,
        tr( "Choose a filename to save under" ),
        QDir::homePath(),
        tr( "Images" )+" (*.png *.xpm *.jpg)");
    QFileInfo info( s );
    if ( info.suffix()!="jpg" ) {
        s=( info.dir() ).path();
        s+="/"+info.baseName()+".jpg";
    }
    try{
        if ( ! img.save(s, "JPEG" ) ) {
            throw fileException();
        }
    }
    catch (fileException) {
        QString str;
        str="a file read/write error has occurred.\n";
        str+=" Check that you have permission to read and write the file you have ";
        str+= "choosen and that the directories you have specified do exist.";
        QMessageBox::warning(this, "warning", str ,
                             QMessageBox::Ok);
    }
}

void OTScalePicWidget::loadImage()
{
    m_Image=QImage(OTUtils::imDir+"/"+ imageFile() );
}

QString OTScalePicWidget::imageFile()
{
    QString s, result;
    result="";
    QSqlQuery q;
    s.setNum( m_RecordId );
    s="SELECT * FROM ttd_photos WHERE photoId='"+s+"'";
    //qWarning() << s;
    if ( q.exec( s ) ) {
        q.next();
        result=q.value(6 ).toString();
    }
    return result;
}


void OTScalePicWidget::resizePicSlot(){
  OTUtils::getMainWindow()->resizeAndExportPicture(m_RecordId);
}

void OTScalePicWidget::resizeReducedPicSlot(){
  OTUtils::getMainWindow()->resizeAndExportPicture(m_RecordId,false);
}
