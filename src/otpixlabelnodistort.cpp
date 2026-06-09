/***************************************************************************
                          otpixlabelnodistort.cpp  -  description
                             -------------------
    begin                : september 5 2005
    copyright            : (C) 2005 by Alain Bertrand
    email                : alainbe@free.fr
 ***************************************************************************/

/***************************************************************************
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/

#include <QDebug>
#include "otpixlabelnodistort.h"

OTPixLabelNoDistort::OTPixLabelNoDistort(QWidget *parent ):QWidget( parent )
{
    m_PixWidth=0;
    m_PixHeight=0;
    m_Label=new QLabel( this );
    m_Label->setText( tr( "no picture" ) );
    m_Label->setScaledContents(true);
    m_Label->show();
}

OTPixLabelNoDistort::~OTPixLabelNoDistort()
{

}

void OTPixLabelNoDistort::setPixmap( const QPixmap &p )
{
    m_PixHeight=p.height();
    m_PixWidth=p.width();
    m_Label->setPixmap(p);
    //qWarning( "pix label no distort" );
    QString msg;

    resizeLabel();
    //  msg.setNum( width() );
//     qWarning() << "width "+ msg;
//     msg.setNum( m_Label->height() );
//     qWarning() << "height "+ msg;
}

void OTPixLabelNoDistort::setText( const QString& s )
{
    m_Label->setText(s);
}

void OTPixLabelNoDistort::resizeEvent( QResizeEvent * event )
{
    resizeLabel();
    QWidget::resizeEvent( event );

}

void OTPixLabelNoDistort::resizeLabel()
{
    int newHeight=height();
    int newWidth=width();
    if ( m_PixHeight!=0 ) {
        double ratio= ( double )m_PixWidth/( double )m_PixHeight;
        newWidth=ratio*height();
        if ( newWidth>width() ) {
            newWidth=width();
            newHeight=( double )newWidth/ratio;
        }
    }
    int left=( width()-newWidth )/2;
    int top=( height()-newHeight )/2;
    m_Label->setGeometry( left, top, newWidth, newHeight );
   //  QString msg;
//     msg.setNum( left );
//     //qWarning() << "left "+msg;
//     msg.setNum( top );
//     //qWarning() << "top "+msg;
//     msg.setNum( newWidth );
//     //qWarning() << "newWidth "+msg;
//     msg.setNum( newHeight );
//     //qWarning() << "newHeight"+msg;
}


QSize OTPixLabelNoDistort::getPicSize(){
  QSize result(m_PixWidth,m_PixHeight);
  return result;
}
