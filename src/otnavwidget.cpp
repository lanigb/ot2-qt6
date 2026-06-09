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
#include <QPushButton>
#include <QSizePolicy>
#include <QGridLayout>
#include <QIcon>
#include <QToolButton>

#include "otnavwidget.h"

OTNavWidget::OTNavWidget(QWidget *parent)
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
    connect( startBox, SIGNAL( valueChanged( int ) ),  this, SLOT( startBoxChangedSlot() ) );
    connect( rangeBox, SIGNAL( valueChanged( int ) ),  this, SLOT( mustEmitSlot() ) );
    connect( orderButton, SIGNAL( clicked() ), this, SLOT( changeOrderSlot() ) );


}


OTNavWidget::~OTNavWidget()
{
}

void OTNavWidget::resizeEvent( QResizeEvent * event )
{
    //widget->setGeometry( 0, 0, width(), height() );
    QWidget::resizeEvent( event );
}
void OTNavWidget::setMaxValue(int value)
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
int OTNavWidget::value()
{
    return startBox->value();
}
int OTNavWidget::range()
{
    return rangeBox->value();
}
void OTNavWidget::goStartSlot()
{
    startBox->setValue(0);
    emit modified() ;
}
void OTNavWidget::goNextSlot()
{
    int newStart=startBox->value()+rangeBox->value();
    if ( newStart+rangeBox->value()>m_MaxValue ) {
        newStart=m_MaxValue-rangeBox->value();
    }
    startBox->setValue(newStart);
    emit modified() ;
}
void OTNavWidget::goBackSlot()
{
    int newStart=startBox->value()-rangeBox->value();
    if ( newStart-rangeBox->value()<0 ) {
        newStart=0;
    }
    startBox->setValue(newStart);
    emit modified() ;
}
void OTNavWidget::goEndSlot()
{
    int newStart=m_MaxValue-rangeBox->value();
    if ( newStart<0 ) {
        newStart=0;
    }
    startBox->setValue( newStart );
    emit modified() ;
}
void OTNavWidget::setEnabledForward( bool enabled )
{
    endButton->setEnabled( enabled );
    nextButton->setEnabled( enabled );
}
void OTNavWidget::setEnabledBack( bool enabled )
{
    startButton->setEnabled( enabled );
    backButton->setEnabled( enabled );
}
void OTNavWidget::mustEmitSlot()
{
    emit modified();
}
void OTNavWidget::changeOrderSlot()
{
    m_SortOrder=!m_SortOrder;
    changeOrderPix();
    emit modified();

}
void OTNavWidget::changeOrderPix()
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
bool OTNavWidget::orderAsc()
{
    return m_SortOrder;
}
void OTNavWidget::rangeBoxChangedSlot()
{
    int newEnd=startBox->value() + rangeBox->value();
    if ( newEnd+startBox->value()> m_MaxValue ) {
        rangeBox->setValue( m_MaxValue-startBox->value() );
    }
    emit modified();
}
void OTNavWidget::startBoxChangedSlot()
{
    int newStart=startBox->value();
    if ( newStart+rangeBox->value() > m_MaxValue ) {
        newStart=m_MaxValue-rangeBox->value();
    }
    emit modified();
}
void OTNavWidget::incRange(int steps)
{
    rangeBox->setValue( rangeBox->value()+steps );
}
// void OTNavWidget::alignWidgets()
// {
//     hide();
//     delete hboxLayout;
//     delete gridLayout;
//     QHBoxLayout* newLayout= new  QHBoxLayout( layoutWidget );
//     newLayout->addWidget( label_5 );
//     newLayout->addWidget( whatBox );
//     newLayout->addWidget( label_2 );
//     newLayout->addWidget( sortBox );
//     newLayout->addWidget( label_2_2 );
//     newLayout->addWidget( rangeBox );
//     newLayout->addWidget( startBox );
//     hboxLayout=new QHBoxLayout();
//     hboxLayout->addWidget(startButton );
//     hboxLayout->addWidget(backButton );
//     hboxLayout->addWidget(nextButton );
//     hboxLayout->addWidget(endButton );
//     newLayout->addLayout( hboxLayout );
//     newLayout->addWidget( label_4 );
//     newLayout->addWidget( orderButton );
//     //setMaximumHeight( 60 );
//     // QSizePolicy sizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
// //     setSizePolicy(sizePolicy);
//     //setMinimumwidth->
//     show();
//
int OTNavWidget::whatBoxIndex()
{
    return whatBox->currentIndex();
}
QComboBox* OTNavWidget::getWhatBox()
{
    return whatBox;
}
QComboBox* OTNavWidget::getSortBox()
{
    return sortBox;
}
int OTNavWidget::startBoxValue()
{
    return startBox->value();
}
QSpinBox* OTNavWidget::getStartBox()
{
    return startBox;
}
void OTNavWidget::whatBoxChangedSlot()
{
    rangeBox->setValue( 10 );
    emit modified();
}
void OTNavWidget::fillValues(int type, int sort,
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

    whatBox->setCurrentIndex( type );
    sortBox->setCurrentIndex( sort );
    rangeBox->setValue( range );
    startBox->setValue( start );
    m_SortOrder=asc;
    changeOrderPix();
}
