/***************************************************************************
 *   Copyright (C) 2007 by alain   *
 *   alainbe@free.fr   *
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
#include <QThread>
#include "otresizerobject.h"
#include "otloadimagethread.h"
#include "otutils.h"
#include "otresizingthread.h"


OTResizerObject::OTResizerObject ( int newW, int newH, bool fast, QObject * parent ) : QObject ( parent )
{
    m_NewW= newW;
    m_NewH= newH;
    m_Fast=fast;
    m_ThreadNum= QThread::idealThreadCount ();
    if (  m_ThreadNum <=2 ) {
     m_ThreadNum  =2;
    }
}


OTResizerObject::~OTResizerObject()
{
}

void OTResizerObject::startResize()
{
    	m_NextTIndex=0;
	m_RunningTNum=0;
	m_FinishedTNum=0;
	OTResizingThread* myT;
	for ( int i=0; i<m_PicInfoList.size() ;i++ )
	{
		myT=new OTResizingThread ( m_PicInfoList.value( i ), m_NewW, m_NewH, false,this );
		//qWarning() << m_PathList[i];
		m_ThreadList.push_back ( myT );
		int num =  m_ThreadList.size();
		connect ( myT,SIGNAL ( finished () ),this,SLOT ( oneResizingThreadEnded() ) );
	}
	// let the required number of threads run
	int picNum= m_PicInfoList.size();
        int lim=m_ThreadNum;
        if ( picNum< lim ) {
            lim=picNum;
        }

	m_Mut.lock();
	for ( int i=0; i<lim;i++ )
	{
		m_ThreadList[i]->start();
		m_RunningTNum++;
		m_NextTIndex++;
	}
	m_Mut.unlock();
}

void OTResizerObject::startLoad()
{
	m_NextTIndex=0;
	m_RunningTNum=0;
	m_FinishedTNum=0;
	OTLoadImageThread* myT;
	for ( int i=0; i<m_PathList.size() ;i++ )
	{
		myT=new OTLoadImageThread ( m_PathList[i], m_NewW, m_NewH,true,this );
		qWarning() << "creating thread "+ m_PathList[i];
		m_ThreadList.push_back ( myT );
		int num =  m_ThreadList.size();
		connect ( myT,SIGNAL ( finished () ),this,SLOT ( oneLoadingThreadEnded() ) );
	}
	// let the required number of threads run
	int picNum=m_PathList.size();
        int lim=m_ThreadNum;
        if ( picNum< lim ) {
            lim=picNum;
        }

	m_Mut.lock();
	for ( int i=0; i<lim;i++ )
	{
		m_ThreadList[i]->start();
		m_RunningTNum++;
		m_NextTIndex++;
	}
	m_Mut.unlock();
}

void OTResizerObject::addPath ( QString newPath )
{
	m_PathList.append ( newPath );
}

void OTResizerObject::oneLoadingThreadEnded()
{
    m_Mut.lock();
    m_FinishedTNum++;
    m_RunningTNum--;
    //emit newProgressValue( m_FinishedTNum );
    //check whether there are waiting threads
    //if so, start one
    if ( m_NextTIndex <m_ThreadList.size() )
    {

        m_ThreadList[m_NextTIndex]->start();
        m_NextTIndex++;
    }
    int listsize=m_ThreadList.size();

    if ( m_FinishedTNum==m_ThreadList.size() )
    {

        //if everything finished get the pix
        for ( int i=0;i<m_ThreadList.size();i++ )
        {
            OTLoadImageThread* t= dynamic_cast< OTLoadImageThread*>(  m_ThreadList[i] );
            m_ResizedPix.push_back (t->m_Resized );
            m_IncomingPix.push_back(t->m_Image );
        }
        qWarning ( "resizing ended" );
        emit finished();
        for ( int i=0;i<m_ThreadList.size();i++ ) {
            // delete  m_ThreadList[i];
        }

        m_PathList.clear();
        m_ThreadList.clear();
    }
    m_Mut.unlock();
}


void OTResizerObject::oneResizingThreadEnded()
{  m_Mut.lock();
    m_FinishedTNum++;
    m_RunningTNum--;
    //emit newProgressValue( m_FinishedTNum );
    //check whether there are waiting threads
    //if so, start one
    if ( m_NextTIndex <m_ThreadList.size() )
    {

        m_ThreadList[m_NextTIndex]->start();
        m_NextTIndex++;
    }

    int listsize=m_ThreadList.size();

    if ( m_FinishedTNum==m_ThreadList.size() )
    {

        //if everything finished get the pix
        for ( int i=0;i<m_ThreadList.size();i++ )
        {
            OTResizingThread* t= dynamic_cast< OTResizingThread*>(  m_ThreadList[i] );
            m_PicInfoList[i].m_Resized=t->m_Info.m_Resized;
            m_PicInfoList[i].m_Thumb=t->m_Info.m_Thumb;

        }
        qWarning ( "resizing ended" );
        emit finished();
        for ( int i=0;i<m_ThreadList.size();i++ ) {
            delete  m_ThreadList[i];
        }

        m_ThreadList.clear();
    }
    m_Mut.unlock();
}



void OTResizerObject::addImages( QList<sImInfo>* list )
{
    sImInfo info;
    for ( int i=0; i< list->size();i++ ) {
        info.m_Orig= list->value( i ).m_Orig;
        m_PicInfoList.push_back(info );
    }
}

QList<sImInfo>* OTResizerObject::getPicInfoList()
{
    return &m_PicInfoList;
}


