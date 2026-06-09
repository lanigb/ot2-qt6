/***************************************************************************
 *   Copyright (C) 2008 by A.Bertrand                                      *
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
#include "otutils.h"
#include "oteventnavwidget.h"

OTEventNavWidget::OTEventNavWidget(QWidget *parent)
  : OTAbstractNavWidget(parent)
{ 
  setupUi(this);
  setEnabledBack( false );
  m_SortOrder=true;
  changeOrderPix();
  connect( startButton, SIGNAL( clicked() ), this, SLOT( goStartSlot() ) );
  connect( nextButton, SIGNAL( clicked() ), this, SLOT( goNextSlot() ) );
  connect( backButton, SIGNAL( clicked() ), this, SLOT( goBackSlot() ) );
  connect( endButton, SIGNAL( clicked() ), this, SLOT( goEndSlot() ) );
  connect( whatBox, SIGNAL( activated( int ) ),  this, SLOT(whatBoxChangedSlot() ) );
  connect( sortBox, SIGNAL( activated( int ) ),  this, SLOT( mustEmitSlot() ) );
  connect( kindBox, SIGNAL( activated( int ) ),  this, SLOT( kindBoxChangedSlot() ) );
  connect( startBox, SIGNAL( valueChanged( int ) ),  this, SLOT( startBoxChangedSlot() ) );
  connect( rangeBox, SIGNAL( valueChanged( int ) ),  this, SLOT( mustEmitSlot() ) );
  connect( orderButton, SIGNAL( clicked() ), this, SLOT( changeOrderSlot() ) );
}


OTEventNavWidget::~OTEventNavWidget()
{
}



void OTEventNavWidget::resizeEvent( QResizeEvent * event )
{
    //widget->setGeometry( 0, 0, width(), height() );
    QWidget::resizeEvent( event );
}
void OTEventNavWidget::setMaxValue(int value)
{
    m_MaxValue=value;
    if ( startBox->value()+rangeBox->value()>m_MaxValue ) {
        int newStart=m_MaxValue-rangeBox->value();
        if ( newStart<0 ) {
            startBox->setValue( 0 );
            rangeBox->setValue( m_MaxValue );
        }
    }
    startBox->setMaximum( m_MaxValue-rangeBox->value() );
    if ( startBox->value()==0 ) {
        setEnabledBack( false );
    } else {
        setEnabledBack( true );
    }
    if ( startBox->value()+rangeBox->value()==m_MaxValue ) {
        setEnabledForward( false );
            } else {
        setEnabledForward( true );
    }
}
int OTEventNavWidget::value()
{
    return startBox->value();
}
int OTEventNavWidget::range()
{
    return rangeBox->value();
}
void OTEventNavWidget::goStartSlot()
{
    startBox->setValue(0);
    emit modified() ;
}
void OTEventNavWidget::goNextSlot()
{
    int newStart=startBox->value()+rangeBox->value();
    if ( newStart+rangeBox->value()>m_MaxValue ) {
        newStart=m_MaxValue-rangeBox->value();
    }
    startBox->setValue(newStart);
    emit modified() ;
}
void OTEventNavWidget::goBackSlot()
{
    int newStart=startBox->value()-rangeBox->value();
    if ( newStart-rangeBox->value()<0 ) {
        newStart=0;
    }
    startBox->setValue(newStart);
    emit modified() ;
}
void OTEventNavWidget::goEndSlot()
{
    int newStart=m_MaxValue-rangeBox->value();
    if ( newStart<0 ) {
        newStart=0;
    }
    startBox->setValue( newStart );
    emit modified() ;
}
void OTEventNavWidget::setEnabledForward( bool enabled )
{
    endButton->setEnabled( enabled );
    nextButton->setEnabled( enabled );
}
void OTEventNavWidget::setEnabledBack( bool enabled )
{
    startButton->setEnabled( enabled );
    backButton->setEnabled( enabled );
}
void OTEventNavWidget::mustEmitSlot()
{
    emit modified();
}
void OTEventNavWidget::changeOrderSlot()
{
    m_SortOrder=!m_SortOrder;
    changeOrderPix();
    emit modified();

}
void OTEventNavWidget::changeOrderPix()
{
    QString pixPath;
    if ( m_SortOrder ) {
        pixPath=":/sort_asc.png";
    } else {
        pixPath=":/sort_desc.png";
    }
    QIcon pix(pixPath );
    orderButton->setIcon(pix );
}
bool OTEventNavWidget::orderAsc()
{
    return m_SortOrder;
}
void OTEventNavWidget::rangeBoxChangedSlot()
{
    int newEnd=startBox->value() + rangeBox->value();
    if ( newEnd+startBox->value()> m_MaxValue ) {
        rangeBox->setValue( m_MaxValue-startBox->value() );
    }
    emit modified();
}
void OTEventNavWidget::startBoxChangedSlot()
{
    int newStart=startBox->value();
    if ( newStart+rangeBox->value() > m_MaxValue ) {
        newStart=m_MaxValue-rangeBox->value();
    }
    emit modified();
}
void OTEventNavWidget::incRange(int steps)
{
    rangeBox->setValue( rangeBox->value()+steps );
}
int OTEventNavWidget::whatBoxIndex()
{
    return whatBox->currentIndex();
}
QComboBox* OTEventNavWidget::getWhatBox()
{
    return whatBox;
}
QComboBox* OTEventNavWidget::getSortBox()
{
    return sortBox;
}

QComboBox* OTEventNavWidget::getKindBox(){
  return kindBox;
}

int OTEventNavWidget::startBoxValue()
{
    return startBox->value();
}
QSpinBox* OTEventNavWidget::getStartBox()
{
    return startBox;
}
void OTEventNavWidget::whatBoxChangedSlot()
{
    rangeBox->setValue( 10 );
    emit modified();
}
void OTEventNavWidget::kindBoxChangedSlot()
{
    rangeBox->setValue( 10 );
    QString msg;
    msg.setNum(eventKind());
    qWarning() << "EVent kind value " + msg;
    emit modified();
}
void OTEventNavWidget::fillValues(int type, int sort,
                             int range,int start,
                             bool asc)
{
    if ( type <0 ) {
        type=0;
    }
    if ( sort <0 ) {
        sort=0;
    }
    if ( range <=0 ) {
        range=1;
    }
//     if (OTUtils::eventKind <0) {
//       OTUtils::eventKind=0;
//     }
    OTUtils::insertEventTypeChoice(kindBox,true);
    QString msg;
    msg.setNum(OTUtils::eventKind);
    qWarning() << "OTUtils::eventKind :"+msg;
    whatBox->setCurrentIndex( type );
    sortBox->setCurrentIndex( sort );
    rangeBox->setValue( range );
    startBox->setValue( start );
    kindBox->setCurrentIndex(kindBox->findData(OTUtils::eventKind));
    m_SortOrder=asc;
    changeOrderPix();
}

int  OTEventNavWidget::eventKind(){
  return kindBox->itemData(kindBox->currentIndex() ).toInt();
}
