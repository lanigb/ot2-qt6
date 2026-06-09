/***************************************************************************
                          otnewpicdlg.cpp  -  description
                             -------------------
    begin                : mar sep 9 2003
    copyright            : (C) 2003 by Alain Bertrand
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
#include <QLineEdit>
#include <QPixmap>
#include <QMessageBox>
#include <QImage>
#include <QFileInfo>
#include <QDateTimeEdit>
#include <QDateTime>
#include <QPushButton>
#include <QString>
#include <QSqlQuery>
#include <QTextEdit>
#include <QGroupBox>
#include <QFileDialog>
#include <QFile>
#include <QCheckBox>
#include <QButtonGroup>
#include <QCoreApplication>
#include <QEvent>


#include "otexceptions.h"
#include "otnewpicdlg.h"
#include "otutils.h"
#include "otapplication.h"
#include "otpicturelistwidget.h"
#include "otmainwindow.h"
#include "otpicupdateevent.h"


OTNewPicDlg::OTNewPicDlg(TPicType picType, int refId, QWidget *parent)
    : QDialog(parent) {
    setupUi( this );
    m_PictureList->init();
    m_PicType=picType;
    m_FileOk=false;
    m_CheckedButton=0;
    OTUtils::insertPhotoTypeChoice(typeBox, true);
    int index=typeBox->findData( picType );
    typeBox->setCurrentIndex( index );
    //typeBox->selectMappedItem(picType);
    checkTypeSlot();
    if (refId && (picType==kTreePicType || picType==kPotPicType)) {
        index=referenceBox->findData( refId );
        referenceBox->setCurrentIndex( index );
        //referenceBox->selectMappedItem(refId);
        referenceBox->setEnabled( false );
        typeBox->setEnabled( false );
    }
    if ( OTUtils::lang=="french" ) {
        dateEdit->setDisplayFormat("dd-MM-yyyy");
    }
    dateEdit->setDate( QDate::currentDate() );
//    dateEdit->setAutoAdvance( TRUE );
//    picLabel->setText(tr("No picture yet."));
    //m_PictureList=new OTPictureListWidget();
    //QVBoxLayout* lay= new QVBoxLayout;
    //lay->addWidget( m_PictureList );
    //picListWidget->setLayout( lay );
    //m_PictureList->show();
    // picLabel->setAlignment(Qt::AlignHCenter );
//     picLabel->setScaledContents(true);
    QString msg;
    QButtonGroup* bGroup= new QButtonGroup( this );
    bGroup->addButton(noResizeButton );
    bGroup->setId(noResizeButton, 0 );
    bGroup->addButton(resize3Button );
    bGroup->setId(resize3Button, 1 );
    msg.setNum(OTUtils::rSize2);
    resize3Button->setText( msg+ " * "+msg);
    bGroup->addButton(resize4Button );
    bGroup->setId(resize4Button, 2 );
    msg.setNum(OTUtils::rSize3);
    resize4Button->setText( msg+ " * "+msg);
    bGroup->addButton(resize5Button );
    bGroup->setId(resize5Button, 3 );
    msg.setNum(OTUtils::rSize4);
    resize5Button->setText( msg+ " * "+msg);
    bGroup->addButton(resize6Button );
    bGroup->setId(resize6Button, 4 );
    msg.setNum(OTUtils::rSize5);
    resize6Button->setText( msg+ " * "+msg);
    bGroup->addButton(resize8Button );
    bGroup->setId(resize8Button, 5 );
    msg.setNum(OTUtils::rSize6);
    resize8Button->setText( msg+ " * "+msg);

    //connections
    connect( m_PictureList, SIGNAL( fileCommitted( QString ) ), this, SLOT( committedFile( QString ) ) );
    connect( typeBox, SIGNAL( activated(int) ), this, SLOT(checkTypeSlot()));
    connect( referenceBox, SIGNAL( activated(int) ), this, SLOT(canAcceptSlot()));
    connect ( m_PictureList, SIGNAL( oneTitleChanged() ),
              this, SLOT( canAcceptSlot() ) );
    connect( cancelButton, SIGNAL( clicked() ), this, SLOT( reject() ) );
    connect( acceptButton, SIGNAL( clicked() ), this, SLOT( accept() ) );
    connect( chooseFileButton, SIGNAL( clicked() ), this, SLOT( chooseFileSlot() ) );
    connect( bGroup, SIGNAL( buttonClicked(int) ), this, SLOT( resizeCheckSlot(int) ) );
//     connect( titleEdit, SIGNAL( textChanged(const QString&) ), this, SLOT( canAcceptSlot() ) );
//     connect( dateEdit, SIGNAL( dateChanged(const QDate&) ), this, SLOT( canAcceptSlot() ) );
}

OTNewPicDlg::~OTNewPicDlg(){
}

void OTNewPicDlg::chooseFileSlot() {
    QString defaultFolder=QDir::homePath();
    if ( OTUtils::usePicIncDir ) {
        defaultFolder=OTUtils::picIncDir;
    }

    QStringList fileNames = QFileDialog::getOpenFileNames( this,tr( "Choose a image file to open" ),defaultFolder, tr( "Images (*.png *.xpm *.jpg)" ));

    //no more file preview in QT 4.0.x

    if (fileNames.size()>0 ) {
        //setUniqueFiles( fileNames );
        m_PictureList->addPictureList( fileNames );
        //  QFileInfo  u(fileName);
//         QPixmap thu(fileName);
//         if (thu.isNull()) {
//             QMessageBox::warning ( this, tr("Warning"),
//                                    tr("This is not a valid image file"),
//                                    QMessageBox::Ok);
//             m_FileOk=false;
//         } else if (!OTUtils::checkFreeFileName(u.fileName())) {
//             QMessageBox::warning ( this, tr("Warning"),
//                                    tr("This file name is already in use. Rename the file or choose a different file."),
//                                    QMessageBox::Ok);
//         } else {
//             filenameEdit->setText(fileName);
//             //picLabel->setPixmap(thu);
//             m_FileOk=true;
//         }
        canAcceptSlot();
    }

}



void OTNewPicDlg::checkTypeSlot() {

    int picType=typeBox->itemData( typeBox->currentIndex() ).toInt();
    if (picType==-1) {
        referenceBox->clear();
    } else {
        OTUtils::updatePhotoList(referenceBox ,picType);
    }
    if (picType==kTreePicType) {
        m_PictureList->canSetDefault( true );
    } else {
        m_PictureList->canSetDefault( false );
    }
    canAcceptSlot();
}

void OTNewPicDlg::canAcceptSlot() {
    bool canAccept=false;
    qWarning( "can accept called" );
    if(m_PictureList->hasPicture()&&
       m_PictureList->allTitleSet() &&
       typeBox->itemData( typeBox->currentIndex() )!=0 &&
       dateEdit->date().isValid()) {
        canAccept=true;
        if ((typeBox->itemData( typeBox->currentIndex() )==kTreePicType ||
             typeBox->itemData( typeBox->currentIndex() )==kPotPicType) &&
            referenceBox->itemData( referenceBox->currentIndex() )==-1) {
            canAccept=false;
        }
    }
    acceptButton->setEnabled(canAccept);
}

void OTNewPicDlg::resizeCheckSlot(int buttonId) {
    m_CheckedButton=buttonId;
}

int OTNewPicDlg::execAndProceed() {
    int result = exec();
    if(result == QDialog::Accepted) {
        m_ToCommitFiles=m_PictureList->fileNameList();
        try{
            m_PictureList->commitPictures( dateEdit->date(),
                                           typeBox->itemData( typeBox->currentIndex() ).toInt(),
                                           referenceBox->itemData( referenceBox->currentIndex() ).toInt(),
                                           m_CheckedButton );
	    OTPicAddEvent* e = new OTPicAddEvent(m_ToCommitFiles.size(),0,
						 referenceBox->itemData( referenceBox->currentIndex() ).toInt(),
						 (TPicType)typeBox->itemData( typeBox->currentIndex() ).toInt());
	    QCoreApplication::postEvent(OTUtils::getMainWindow(),e);
        }

        catch ( ... ) {
            QString msg;
            msg=tr( "Something unexpected happened." )+"\n";
            msg+=tr( "The following image files have been added to the database :" )+"\n";
            for ( int i=0; i<m_CommittedFiles.size();i++ ) {
                msg+=m_CommittedFiles[i]+" ";
            }
            msg+="\n"+tr( "the following image files have not been added to the database :" );
            for ( int i=0; i<m_ToCommitFiles.size();i++ ) {
                msg+=m_ToCommitFiles[i]+" ";
            }
            QMessageBox::warning(this, OTNewPicDlg::tr( "Warning" ), msg ,
                                 QMessageBox::Ok);
            result=QDialog::Rejected;
        }
    }
    return result;
}

void OTNewPicDlg::accept()
{
    qWarning( "accept" );
    if (  typeBox->itemData( typeBox->currentIndex() ).toInt()==kTreePicType ) {
        qWarning( "ktreepic ok" );
        //check whether pic date is after tree creation
        QString  reference, msg;
        reference.setNum(referenceBox->itemData( referenceBox->currentIndex() ).toInt() );
        QString s="SELECT origin_date FROM ttd_trees WHERE treeId='"+reference+"'";
        QSqlQuery q;
        if ( q.exec( s ) ) {
            q.next();
            QDate myDate=q.value( 0 ).toDate();
            //qWarning() << myDate.toString(Qt::ISODate);
            if ( dateEdit->date()< myDate ) {
                //qWarning() << dateEdit->date().toString(Qt::ISODate);
                //qWarning( "dat post date" );
                //pic date is before creation of tree
                msg=tr( "The date of this picture is anterior to the creation of the tree." );
                msg+="\n";
                msg+=tr( "Thus it won't show up correctly in the tree history." );
                msg+="\n";
                msg+=tr( "Is it really what you want ?" );
                int result= QMessageBox::warning ( this, OTNewPicDlg::tr( "Date is problematic" ) ,msg,
                                                   QMessageBox::Ok ,
                                                   QMessageBox::No );
                if ( result== QMessageBox::No ) {
                    return; //return to dialog;
                }
            }
        }

        //check whether date is prior to today
        if ( dateEdit->date()>QDate::currentDate () ) {
            //pic date is in the future, won't show until this date is reached
            msg=tr( "The date of this picture is in the future." );
            msg+="\n";
            msg+=tr( "Thus it won't show up correctly in the tree history until this date is reached." );
            msg+="\n";
            msg+=tr( "Is it really what you want ?" );
            int result= QMessageBox::warning ( this, OTNewPicDlg::tr( "Date is problematic" ) ,msg,
                                               QMessageBox::Ok ,
                                               QMessageBox::No );
            if ( result== QMessageBox::No ) {
                return; //return to dialog;
            }
        }
    }
    QDialog::accept();
}


int OTNewPicDlg::resizeButton()
{
    return m_CheckedButton;
}

void OTNewPicDlg::committedFile( QString fileName )
{
    m_CommittedFiles.append( fileName );
    qWarning( ":committedFile called" );
    qWarning() << fileName;
    QStringList::iterator it;
    for ( it=m_ToCommitFiles.begin();it!=m_ToCommitFiles.end();it++ ) {
        if ( *it==fileName ) {
            m_ToCommitFiles.erase( it );
        }
    }
//     qWarning( "committed files" );
//     for ( int i= 0; i<m_CommittedFiles.size();i++ ) {
//         qWarning() << m_CommittedFiles[i];
//     }
//     qWarning( "toCommit files" );
//     for ( int i= 0; i<m_ToCommitFiles.size();i++ ) {
//         qWarning() << m_ToCommitFiles[i];
//     }

}
