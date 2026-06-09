/***************************************************************************
                          otpixlabelnodistort.h  -  description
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

#ifndef OTPIXLABELNODISTORT_H
#define OTPIXLABELNODISTORT_H

#include <QWidget>
#include <QLabel>
#include <QImage>
#include <QPixmap>
#include <QSize>

/**A derived class of QWidget which wrapps a QLabel to avoid distorting pixmap
 *@author Alain Bertrand
 */

class OTPixLabelNoDistort : public QWidget {
  Q_OBJECT


  public:
  OTPixLabelNoDistort(QWidget *parent=0);
  virtual ~OTPixLabelNoDistort();
  QSize getPicSize();
	  



public slots:
  virtual void setPixmap( const QPixmap & );
  virtual void setText( const QString& );


protected:
  virtual void resizeEvent( QResizeEvent * event );
  void resizeLabel();
  int m_PixWidth;
  int m_PixHeight;
  QLabel* m_Label;
};

#endif
