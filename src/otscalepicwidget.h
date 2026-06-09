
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
#ifndef OTSCALEPICWIDGET_H
#define OTSCALEPICWIDGET_H


#include <QScrollArea>
#include <QImage>
#include <QAction>

class QLabel;
/**
   A class to display at different scale a pic

   @author A.Bertrand <alainbe@free.fr>
*/
class OTScalePicWidget : public QWidget {
  Q_OBJECT
  public:
  OTScalePicWidget(int recordId, QWidget* parent=0);

  ~OTScalePicWidget();
protected slots:
  void contextMenuEvent ( QContextMenuEvent * e );
  void fitToWindowSlot();
  void fullSizeSlot();
  void zoomInSlot();
  void zoomOutSlot();
  void saveAsSlot();
  void openInEditorSlot();
  void saveOriginalAsSlot();
  void openOriginalInEditorSlot();
  void editPicSlot();
  void deletePicSlot();
  void loadImage();
  void actualizePixmap();
  void resizePicSlot();
  void resizeReducedPicSlot();
signals:
  void requestPicEdit();
  void requestPicDel();
protected:
  virtual void resizeEvent( QResizeEvent * event );
  QString imageFile();
  void saveImage( QImage& img );
  int m_RecordId;
  QLabel* m_PixLabel;
  QScrollArea* m_Scroll;
  QImage m_Image;
  double m_Scale;
  bool m_DoScale;
  QAction* fitToWindow;
  QAction* fullSize;
  QAction* zoomIn;
  QAction* zoomOut;
  QAction* saveAs;
  QAction* openInEditor;
  QAction* saveOriginalAs;
  QAction* openOriginalInEditor;
  QAction* editPic;
  QAction* deletePic;
  QAction* resizePic;
  QAction* resizeReducedPic;

};

#endif
