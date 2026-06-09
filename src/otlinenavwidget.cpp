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
#include "otlinenavwidget.h"

OTLineNavWidget::OTLineNavWidget(QWidget *parent)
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
    connect( whatBox, SIGNAL( activated( int ) ),  this, SLOT( whatBoxChangedSlot() ) );
    connect( sortBox, SIGNAL( activated( int ) ),  this, SLOT( mustEmitSlot() ) );
    connect( startBox, SIGNAL( valueChanged( int ) ),  this, SLOT( startBoxChangedSlot() ) );
    connect( rangeBox, SIGNAL( valueChanged( int ) ),  this, SLOT( mustEmitSlot() ) );
    connect( orderButton, SIGNAL( clicked() ), this, SLOT( changeOrderSlot() ) );
}


OTLineNavWidget::~OTLineNavWidget()
{
}


void OTLineNavWidget::resizeEvent( QResizeEvent * event )
{
    //widget->setGeometry( 0, 0, width(), height() );
    QWidget::resizeEvent( event );
}
void OTLineNavWidget::setMaxValue(int value)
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
int OTLineNavWidget::value()
{
    return startBox->value();
}
int OTLineNavWidget::range()
{
    return rangeBox->value();
}
void OTLineNavWidget::goStartSlot()
{
    startBox->setValue(0);
    emit modified() ;
}
void OTLineNavWidget::goNextSlot()
{
    int newStart=startBox->value()+rangeBox->value();
    if ( newStart+rangeBox->value()>m_MaxValue ) {
        newStart=m_MaxValue-rangeBox->value();
    }
    startBox->setValue(newStart);
    emit modified() ;
}
void OTLineNavWidget::goBackSlot()
{
    int newStart=startBox->value()-rangeBox->value();
    if ( newStart-rangeBox->value()<0 ) {
        newStart=0;
    }
    startBox->setValue(newStart);
    emit modified() ;
}
void OTLineNavWidget::goEndSlot()
{
    int newStart=m_MaxValue-rangeBox->value();
    if ( newStart<0 ) {
        newStart=0;
    }
    startBox->setValue( newStart );
    emit modified() ;
}
void OTLineNavWidget::setEnabledForward( bool enabled )
{
    endButton->setEnabled( enabled );
    nextButton->setEnabled( enabled );
}
void OTLineNavWidget::setEnabledBack( bool enabled )
{
    startButton->setEnabled( enabled );
    backButton->setEnabled( enabled );
}
void OTLineNavWidget::mustEmitSlot()
{
    emit modified();
}
void OTLineNavWidget::changeOrderSlot()
{
    m_SortOrder=!m_SortOrder;
    changeOrderPix();
    emit modified();

}
void OTLineNavWidget::changeOrderPix()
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
bool OTLineNavWidget::orderAsc()
{
    return m_SortOrder;
}
void OTLineNavWidget::rangeBoxChangedSlot()
{
    int newEnd=startBox->value() + rangeBox->value();
    if ( newEnd+startBox->value()> m_MaxValue ) {
        rangeBox->setValue( m_MaxValue-startBox->value() );
    }
    emit modified();
}
void OTLineNavWidget::startBoxChangedSlot()
{
    int newStart=startBox->value();
    if ( newStart+rangeBox->value() > m_MaxValue ) {
        newStart=m_MaxValue-rangeBox->value();
    }
    emit modified();
}
void OTLineNavWidget::incRange(int steps)
{
    rangeBox->setValue( rangeBox->value()+steps );
}
// void OTLineNavWidget::alignWidgets()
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
int OTLineNavWidget::whatBoxIndex()
{
    return whatBox->currentIndex();
}
QComboBox* OTLineNavWidget::getWhatBox()
{
    return whatBox;
}
QComboBox* OTLineNavWidget::getSortBox()
{
    return sortBox;
}
int OTLineNavWidget::startBoxValue()
{
    return startBox->value();
}
QSpinBox* OTLineNavWidget::getStartBox()
{
    return startBox;
}

void OTLineNavWidget::whatBoxChangedSlot()
{
    rangeBox->setValue( 10 );
    emit modified();
}

void OTLineNavWidget::fillValues(int type, int sort,
                                 int range,int start,
                                 bool asc)
{
    //do nothing
}
