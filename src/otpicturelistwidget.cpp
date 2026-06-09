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

#include <QDebug>
#include <QStringList>
#include <QMessageBox>
#include <QSqlQuery>
#include <QFileInfo>
#include <QDir>
#include <QProgressBar>
#include <QSemaphore>
#include <QPixmap>
#include <QElapsedTimer>


#include "otpicturelistwidget.h"
#include "otnewpicbox.h"
#include "otnewpicdlg.h"
#include "otexceptions.h"
#include "otapplication.h"
#include "otresizerobject.h"
#include "otpicupdateevent.h"
#include "otmainwindow.h"

OTPictureListWidget::OTPictureListWidget(QWidget* parent)
  : QScrollArea(parent)
{
  m_WidgetList.clear();


}


OTPictureListWidget::~OTPictureListWidget()
{
}

void OTPictureListWidget::addPictureList( QStringList& picList )
{
  m_InitialSize=m_WidgetList.size();
  // first check that all pic paths are new
  QStringList filtered;
  QStringList::const_iterator it;
  for (it = picList.constBegin(); it != picList.constEnd();it++) {
    bool append=true;
    for ( int i=0; i<m_PicInfo.size();i++ ) {
      if ( m_PicInfo[i].m_Path==( *it ) ) {
	append=false;
	break;// go to append stage
      }
    }
    if ( append ) {
      filtered.append( *it );
      //qWarning() << "appended"+ ( *it );
    }
  }
  // now check for valid pixmap and create the pix
  //box if the pixmap is valid
  OTResizerObject* resizer= new OTResizerObject( 282, 193,true,this );
  connect( resizer, SIGNAL( finished() ), this,SLOT( thumbResizingEnded() ) );
  OTNewPicBox* picBox;
  for (it = filtered.constBegin(); it != filtered.constEnd();it++) {
    resizer->addPath( *it );
    qWarning() << "added to resizer"+( *it );
  }
  QElapsedTimer t;
  t.start();
  m_Wait=true;
  QProgressBar* bar;
  bar= new  QProgressBar( 0 );
  bar->setMaximum(0 );
  bar->setMinimum( 0 );
  bar->setWindowModality(Qt::WindowModal);
  bar->show();
  resizer->startLoad();
  while ( m_Wait ) {
    qApp->processEvents();
    //qWarning( "waiting" );
  }
  QString msg;
  msg.setNum( t.elapsed() );
  qWarning() << "temps : "+msg;
  //Add the valid pic to the picinfo list
  QList<int> invalidIndexes;
  QImage orig,  resized;
  sImInfo info;
  for ( int i=0; i<filtered.size(); i++ ) {
    if ( ! resizer->m_IncomingPix[i].isNull() ) {
      info.m_Path=filtered[i];
      qWarning() << "info.mPath " +info.m_Path;
      info.m_Orig=resizer->m_IncomingPix[i];
      info.m_Resized=resizer->m_ResizedPix[i];
      picBox= new OTNewPicBox( info.m_Path);
      m_WidgetList.append( picBox );
      m_PicInfo.append( info );
      //picBox->setPixmap( info.m_Resized );
      //picBox->show();
      connect( picBox, SIGNAL( deleteMe( OTNewPicBox* ) ),
	       this, SLOT( removePicBox( OTNewPicBox* ) ));
      connect( picBox, SIGNAL( titleChanged() ),
	       this, SLOT( slotTitleChanged() ) );
      connect( picBox, SIGNAL( boxClicked( OTNewPicBox*) ),
	       this, SLOT( checkBoxClicked( OTNewPicBox* ) ) );
      connect(picBox,SIGNAL(picFileChanged(sImInfo)),
	      this,SLOT( slotUpdatePicInfo( sImInfo)));
    } else {
      // pic is null so keep trace of its index to remove the
      //struct afterward

      invalidIndexes.push_back( i );
      QString msg=tr( "The file at : " )+"\n";
      msg+=m_PicInfo[i].m_Path +"\n";
      msg+=tr( "is not a valide image file" );
      QMessageBox::warning( this,
			    tr( "Image file not valid" ),
			    msg );
    }
  }

  for ( int i=0;i <invalidIndexes.size();i++ ) {
    filtered.removeAt( invalidIndexes[i] );
  }

  qWarning( "came here" );

  int baseIndex=m_WidgetList.size()-filtered.size();
  int test =m_WidgetList.size();
  int test2=filtered.size();

  int newWidth=300*m_WidgetList.size();
  if ( newWidth<width() ) {
    newWidth=width();
  }
  m_Bg->setGeometry( 0,0, newWidth,height()-20 );
  m_Bg->hide();
  for ( int i=m_InitialSize;i<m_WidgetList.size();i++ ) {
    m_WidgetList[i]->setGeometry( 300*i, 0, 300, height()-20 );
    m_Layout->addWidget( m_WidgetList[i] );
    m_WidgetList[i]->show();
  }

  if ( m_WidgetList.size()==1 ) {
    m_WidgetList[0]->setFrameStyle( QFrame::NoFrame );
  } else {
    for ( int i=0; i<m_WidgetList.size();i++ ) {
      m_WidgetList[i]->setFrameStyle( QFrame::Box );
    }
  }

  for ( int i=0;i<filtered.size();i++ ) {
    //now set the pic box where needed
    m_WidgetList[baseIndex+i]->setPixmap(m_PicInfo[baseIndex+i].m_Resized );
    qWarning() << "setting pixmap picinfo  "+m_PicInfo[i].m_Path;
    //tring h=m_PicInfo[i].m_Path.insert( h.length()-10, "thu" );
    //PicInfo[i].m_Resized.save( h, "JPEG" );
    //qWarning() << "saving "+h;
  }
  msg.setNum( t.elapsed() );
  qWarning() << "temps : "+msg;
  m_Bg->show();
  bar->hide();
  bar->deleteLater();
  delete resizer;
  //     //launch the progress bar

  //     //launch the resizing
  //      for ( int i=0 ; i<100000;i++ ) {
  //          qWarning( "bar showed" );
  //      }
  //      //m_Resizer->start();

}

void OTPictureListWidget::init()
{
  m_Bg= new QWidget();
  //m_Bg->setGeometry( 0, 0, width(), height() );
  setWidget( m_Bg );
  QString wi,he;
  wi.setNum( m_Bg->width() );
  he.setNum( m_Bg->height() );
  qWarning() << " bg + width " << wi << " height " << he;
  m_Layout=new QHBoxLayout( m_Bg );
  m_Bg->show();
}

void OTPictureListWidget::removePicBox( OTNewPicBox* box )
{
  int index=0;
  QString test =box->pixPath();
  for ( int i=0;i<m_WidgetList.size();i++ ) {
    if ( m_WidgetList[i]==box ) {
      index=i;
      qWarning( "picBox found" );
    }
  }//
  m_WidgetList.removeAt( index );
  if ( m_WidgetList.size()==1 ) {
    m_WidgetList[0]->setFrameStyle( QFrame::NoFrame );
  }
  sImInfo info = m_PicInfo[index];
  if ( info.m_Path !=test ) {
    qWarning( "PicInfo and Widget list not sychronised !!!!!" );
  }
  m_PicInfo.removeAt( index );

  int newWidth=300* m_WidgetList.size();
  if ( newWidth<width() ) {
    newWidth=width();
  }
  m_Bg->setGeometry( 0,0, newWidth,height()-20 );
}

bool OTPictureListWidget::allTitleSet()
{
  bool result=true;
  for ( int i=0;i<m_WidgetList.size();i++ ) {
    result=result&& m_WidgetList[i]->titleSet();
  }
  return result;
}

void OTPictureListWidget::canSetDefault(bool state)
{
  for ( int i=0;i<m_WidgetList.size();i++ ) {
    m_WidgetList[i]->showDefault( state );
  }
}

bool OTPictureListWidget::hasPicture()
{
  return m_WidgetList.size();
}

void OTPictureListWidget::slotTitleChanged()
{
  emit oneTitleChanged();
}

int OTPictureListWidget::computeResize( int resize )
{

  int pixNum;
  if (resize>0) {
    switch(resize) {
    case 1:
    default:
      pixNum=OTUtils::rSize2;
      break;
    case 2:
      pixNum=OTUtils::rSize3;
      break;
    case 3:
      pixNum=OTUtils::rSize4;
      break;
    case 4:
      pixNum=OTUtils::rSize5;
      break;
    case 5:
      pixNum=OTUtils::rSize6;
      break;
    }
    return pixNum;
  } else {
    return 0;
  }
}

void OTPictureListWidget::commitPictures(QDate date,int type,int ref,int resize )
{
  //first resize the pic in a multihreaded way
  int newDim=computeResize( resize );
  OTResizerObject* resizer= new OTResizerObject( newDim, newDim, false, this );
  connect( resizer, SIGNAL( finished() ), this,SLOT( thumbResizingEnded() ) );
  resizer->addImages( &m_PicInfo );
  QProgressBar* bar;
  m_Wait=true;
  bar= new  QProgressBar( 0 );
  bar->setMaximum(0 );
  bar->setMinimum( 0 );
  bar->setWindowModality(Qt::WindowModal);
  bar->show();
  resizer->startResize();
  while ( m_Wait ) {
    qApp->processEvents();
    //qWarning( "waiting" );
  }
  QList<sImInfo>* info= resizer->getPicInfoList();
  for ( int i=0; i<m_PicInfo.size();i++ ) {
    m_PicInfo[i].m_Resized=info->value( i ).m_Resized;
    QString msg;
    m_PicInfo[i].m_Thumb=info->value( i ).m_Thumb;
  }
  bar->hide();
  bar->deleteLater();
  delete resizer;

  QString dateStr=date.toString(Qt::ISODate);
  for ( int i=0;i< m_WidgetList.size();i++ ) {
    commitOnePicture( i, dateStr, type, ref, resize );
  } 


}

void OTPictureListWidget::commitOnePicture(int picIndex, QString date,int type,int ref,int resize )
{
  QSqlQuery q;
  QString msg;
  QImage im;
  QString sql,str;
  OTNewPicBox* currentBox=m_WidgetList[picIndex];
  //the strings are not requested to make it work but make the code
  //easier to read
  QString oldFileName, fileName,cleanName, title, kind, reference, notes, picId;
  QString filePath=currentBox->pixPath();
  QFileInfo u(filePath);
  fileName=u.fileName();
  cleanName=fileName;
  OTUtils::cleanString( cleanName );
  title=currentBox->title();
  OTUtils::cleanString( title );
  notes=currentBox->notes();
  OTUtils::cleanString( notes );
  kind.setNum( type );
  reference.setNum( ref );
  OTUtils::cleanString(notes);
  qWarning() << "edit "+filePath;
  bool rename=false;
  qWarning() << "fileName "+fileName;

  // must check filename for uniqueness
  oldFileName=fileName;
  for(int i=1; !OTUtils::checkFreeFileName(fileName); i++) {
    rename=true;
    str.setNum(i);
    fileName="u"+str+oldFileName;
  }
  // this part of the program is where unexpected errors are most likely to
  // occure. They are treated with exceptions that maybe should be used to
  // treat any error that might happen in others part of the program
  try {
    if (rename){
      QString avt= tr("This file name is already in use. It will be renamed ") ;
      avt+=fileName+tr("\nProceed?");
      int answer= QMessageBox::question (this,tr("Note"),
					 avt, QMessageBox::Ok,
					 QMessageBox::Abort);
      if (answer==QMessageBox::Abort) {
	throw userCancel();
      }
    }
    sql="SELECT (MAX(photoId)+1) FROM ttd_photos";
    qWarning() << "insert request"+ sql;
    if ( q.exec( sql ) ) {
      q.next();
      int minId= q.value( 0 ).toInt();
      if ( minId<1 ) {
	minId=1;
      }
      QString picId;
      picId.setNum( minId );
      sql="INSERT INTO ttd_photos (photoId,kind,title,date,notes,file_name";
      if (type==kTreePicType || type==kPotPicType) {
	sql+=",refId";
      }
      sql+=") VALUES ("+picId+",'"+kind+"','"+title+"','"+date+"','"+notes+"','"+cleanName+"'";
      if (type==kTreePicType || type==kPotPicType) {
	sql+=",'"+reference+"'";
      }
      sql+=")";
      qWarning() << sql;

      //  QImage img, newImg,thu;
      //             if (!img.load(filePath)) {
      //                 qWarning("load file");
      //                 throw fileException();
      //             }


      // save the resized picture in the repository
      QString picPath=OTUtils::imDir+"/"+fileName;
      qWarning() << picPath;
      if (!m_PicInfo[picIndex].m_Resized.save(picPath,"JPEG")) {

	qWarning("save in rep");
	throw fileException();
      }
      //save a thumnail in the thumbnail dir
      QString thuPath=OTUtils::thumbDir+"/"+"thu_"+fileName;
      qWarning() << thuPath;
      if (!m_PicInfo[picIndex].m_Thumb.save(thuPath,"JPEG")){
	qWarning("save thu");
	throw fileException();
      }
      //if we use a directory to move the originals of the
      //pics added to the db
      if (OTUtils::usePicOutDir) {
	picPath=OTUtils::picOutDir+"/"+fileName;
	if (!m_PicInfo[picIndex].m_Orig.save(picPath,"JPEG")) {
	  qWarning("move orig");
	  throw fileException();
	}
      }
      QDir currentDir=QFileInfo( filePath ).dir();
      if ( OTUtils::usePicIncDir && currentDir==QDir( OTUtils::picIncDir ) ) {
	// one use picInDir and the current dir is picIndir,
	//so remove the file
	if (!QFile::remove(filePath)) {
	  qWarning("remove file");
	  throw fileException();
	}
      }



      if (q.exec(sql)) {
	//save the picId for ulterieur use
	//m_PicId=minId;

	OTUtils::setLastCommit();

	//now update ttd_trees
	//if the picture should be the default of a tree
	if (type==kTreePicType  &&currentBox->isDefault() ) {
	  //first get the id of the new pic
	  // should use mysql_insert_id() from <mysql.h> !
	  sql="SELECT photoId FROM ttd_photos ORDER BY photoId DESC LIMIT 0,1";
	  q.exec(sql);
	  q.next();
	  picId=q.value(0).toString();
	  //update the tree data : use this pic as default pic
	  sql="UPDATE ttd_trees SET refpic='"+picId+"' WHERE treeId='"+reference+"'";
	  q.exec(sql);
	  OTUtils::setLastCommit();
	}
	emit( fileCommitted( fileName ) );
      } else {
	qWarning() << sql;
	throw  OTDbFailedQueryErr();
      }
    }
  }

  catch (fileException) {
    str=tr( "a file read/write error has occurred.\n" );
    str+=tr( " Check that you have permission to read and write the file you have " );
    str+= tr( "choosen and that the folders you have specified do exist." );
    str+=tr( " The picture has not been added to the database." );
    QMessageBox::warning(this, OTNewPicDlg::tr( "Warning" ), str ,
			 QMessageBox::Ok);
    throw std::exception();
  }
  catch (userCancel) {
    //nothing wrong
    qWarning("userCancel caught");
    throw std::exception();
  }
  catch ( OTDbFailedQueryErr) {
    str=tr( "A sql query failed- Look at program output to know what went wrong." );
    QMessageBox::warning(this, OTNewPicDlg::tr( "Warning" ), str ,
			 QMessageBox::Ok);
    throw std::exception();

  }


}

void OTPictureListWidget::checkBoxClicked(OTNewPicBox* sender )
{
  for ( int i=0;i< m_WidgetList.size();i++ ) {
    OTNewPicBox* box=m_WidgetList[i];
    box->updateCheckbox( sender );
  }
}

void OTPictureListWidget::thumbResizingEnded()
{
  m_Wait=false;


}

void OTPictureListWidget::slotUpdatePicInfo( sImInfo info )
{
  for ( int i=0; i<m_PicInfo.size() ;i++ ) {
    if ( m_PicInfo[i].m_Path==info.m_Path ) {
      m_PicInfo[i].m_Resized=info.m_Resized;
      m_PicInfo[i].m_Orig=info.m_Orig;
      break;
    }
  }
}

QStringList OTPictureListWidget::fileNameList()
{
  QString path;
  QStringList result;
  for ( int i=0; i<m_PicInfo.size() ;i++ ) {
    path= m_PicInfo[i].m_Path;
    QFileInfo u(path);
    result.append( u.fileName() );
  }
  return result;
}



