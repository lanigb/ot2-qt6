/***************************************************************************
                          oteditpicdlg.cpp  -  description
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


#include "otexceptions.h"
#include "otmainwindow.h"
#include "oteditpicdlg.h"
#include "otutils.h"
#include "otapplication.h"
#include "otpicturelistwidget.h"
#include "otpicupdateevent.h"


OTEditPicDlg::OTEditPicDlg(int picId, QWidget *parent)
    : QDialog(parent){
    setupUi( this );
    m_WasDefault=false;
    m_PicId=picId;
    m_FileOk=false;
    //when editing a pic already in the db, there is no need to resize it
    m_CheckedButton=-1;
    if ( OTUtils::lang=="french" ) {
        dateEdit->setDisplayFormat("dd-MM-yyyy");
    }
//    dateEdit->setAutoAdvance( FASLE );
    //picLabel->setText(tr("No picture yet."));
    // picLabel->setAlignment(Qt::AlignHCenter  );
//     picLabel->setScaledContents(true);

    buttonGroup->hide();
    QString str;
    QSqlQuery q, q1;

    str.setNum(picId);
    //str="SELECT ttd_photos.*, IF(ttd_trees.refpic=ttd_photos.photoId,'true','false') AS isRef FROM ttd_photos LEFT JOIN ttd_trees ON (ttd_photos.kind=1 AND ttd_photos.refId=ttd_trees.treeId) WHERE photoId='"+str+"'";
    str="SELECT * from ttd_photos WHERE photoId=\'"+str+"'";
    qWarning() << str;
    if (q.exec(str)) {
        q.next();
        OTUtils::insertPhotoTypeChoice(typeBox);
        int picType=q.value(1).toInt();
        m_PicType=picType;
        // remember initial refItem
        m_RefItem=q.value(2).toInt();
        int index=typeBox->findData( picType );
        typeBox->setCurrentIndex( index );
        //typeBox->selectMappedItem(picType);
        OTUtils::updatePhotoList(referenceBox, picType);
        if (picType==kTreePicType ||picType==kPotPicType) {
            index=referenceBox->findData( q.value(2) );
            referenceBox->setCurrentIndex( index );
            //referenceBox->selectMappedItem(q.value(2).toInt());
        }
        if (picType==kTreePicType) {
            checkBox->setEnabled(true);
            str.setNum( m_PicId );
            str="SELECT treeId FROM ttd_trees WHERE refpic='"+str+"'";
            qWarning() << str;
            if ( q1.exec( str ) && q1.next() ) {
                checkBox->setChecked(true);// isRef
                m_WasDefault=true;
                qWarning( "box_checked" );
            }
        }
        QString msg;
        msg=OTUtils::imDir+"/"+q.value(6).toString();

        QPixmap thu(msg);
        // scale the picture and sets it to the label
        if(!thu.isNull()) {
            m_FileOk=true;
            picLabel->setPixmap(thu);
            filenameEdit->setText(q.value(6).toString());
            filenameEdit->setReadOnly(true);
            chooseFileButton->hide();
        } else {
            picLabel->setText(tr("Invalid or missing picture file"));
        }
        QDate dat = q.value(4).toDate();
        if(dat.isValid())
            dateEdit->setDate(dat);
        titleEdit->setText(q.value(3).toString());
        noteEdit->setPlainText(q.value(5).toString());
        //connections
        //connect( typeBox, SIGNAL( activated(int) ), this, SLOT(checkTypeSlot()));
        //connect( referenceBox, SIGNAL( activated(int) ), this, SLOT(canAcceptSlot()));
    } else {
        qWarning("can't get pic data");
    } //connections
    connect( typeBox, SIGNAL( activated(int) ), this, SLOT(checkTypeSlot()));
    connect( referenceBox, SIGNAL( activated(int) ), this, SLOT(canAcceptSlot()));

    connect( cancelButton, SIGNAL( clicked() ), this, SLOT( reject() ) );
    connect( acceptButton, SIGNAL( clicked() ), this, SLOT( accept() ) );
    ///connect( buttonGroup, SIGNAL( clicked(int) ), this, SLOT( resizeCheckSlot(int) ) );
        connect( titleEdit, SIGNAL( textChanged(const QString&) ), this, SLOT( canAcceptSlot() ) );
        connect( dateEdit, SIGNAL( dateChanged(const QDate&) ), this, SLOT( canAcceptSlot() ) );
        canAcceptSlot();
}

OTEditPicDlg::~OTEditPicDlg(){
}


void OTEditPicDlg::checkTypeSlot() {

    //int picType=typeBox->currentMappedItem();
    int picType=typeBox->itemData( typeBox->currentIndex() ).toInt();
    if (picType==-1) {
        referenceBox->clear();
    } else {
        OTUtils::updatePhotoList(referenceBox ,picType);
    }
    if (picType==kTreePicType) {
        checkBox->setEnabled(true);
    } else {
        checkBox->setEnabled(false);
    }
    canAcceptSlot();
}

void OTEditPicDlg::canAcceptSlot() {
    bool canAccept=false;
    if(m_FileOk && !titleEdit->text().isEmpty() && typeBox->itemData( typeBox->currentIndex() )!=0 && dateEdit->date().isValid()) {
        canAccept=true;
        if ((typeBox->itemData( typeBox->currentIndex() )==kTreePicType ||
             typeBox->itemData( typeBox->currentIndex() )==kPotPicType) &&
            referenceBox->itemData( referenceBox->currentIndex() )==-1) {
            canAccept=false;
        }
    }
    acceptButton->setEnabled(canAccept);
}

int OTEditPicDlg::execAndProceed() {
    int result = exec();
    if(result == QDialog::Accepted) {
        QSqlQuery q;
        QString sql,str;
        // the strings are not requested to make it work but make the code
        //easier to read
        QString oldFileName, fileName, title, kind, reference, date, notes, picId;
        QString filePath = filenameEdit->text();
        QFileInfo u(filePath);
        fileName=u.fileName();
        title=titleEdit->text();
        OTUtils::cleanString(title);
        kind.setNum(typeBox->itemData( typeBox->currentIndex() ).toInt() );
        reference.setNum(referenceBox->itemData( referenceBox->currentIndex() ).toInt() );
        date=dateEdit->date().toString(Qt::ISODate);
        notes=noteEdit->toPlainText();
        OTUtils::cleanString(notes);

        if(m_PicId) {
            // update pic
            picId.setNum(m_PicId);
            sql="UPDATE ttd_photos SET kind='"+kind+"',title='"+title+"',";
            sql+="date='"+date+"',notes='"+notes+"',file_name='"+fileName+"'";
            if (typeBox->itemData( typeBox->currentIndex() )==kTreePicType ||
                typeBox->itemData( typeBox->currentIndex() )==kPotPicType) {
                sql+=",refId='"+reference+"'";
                // now check whether ref or pic type has changed and react accordingly
                if (typeBox->itemData( typeBox->currentIndex() )!=m_PicType || referenceBox->itemData( referenceBox->currentIndex() ) !=m_RefItem) {
                    // something has changed
                    switch (m_PicType) {
                    case kTreePicType:
                        if (OTUtils::getLastTreePicId(m_RefItem)==m_PicId) {
                            // this pic is the default pic of the tree
                            QString uStr;
                            uStr.setNum(m_RefItem);
                            uStr="UPDATE ttd_trees SET refpic='NULL' WHERE treeId='"+uStr+"'";
                            qWarning() << uStr;
                            QSqlQuery uQuery;
                            uQuery.exec(uStr);
			    OTUtils::setLastCommit();
                        }
                        break;
                    default:
//                         //other stuff not implemented
                        break;
                    }
		    // now  tell the reference id that something has changed
		    // if m_PicType has changed, the refid is always something
		    // else. The owner should be informed with the old pictype
		    OTPicUpdateEvent* oldEvent = new OTPicUpdateEvent(m_PicId,m_RefItem,(TPicType)m_PicType); // 1 is tree
		    QCoreApplication::postEvent( OTUtils::getMainWindow(), oldEvent );
		    
                }
            }
            sql+=" WHERE photoId='"+picId+"'";
            qWarning() << "update pic data "+sql;
            if (q.exec(sql)) {
                qWarning( "update pic ok" );
		OTUtils::setLastCommit();
            } else {
                result = QDialog::Rejected;
                qWarning(" query failed!");
                qWarning() << sql;
            }

            //something common to both editpic or updatepic cases
            reference.setNum( referenceBox->itemData( referenceBox->currentIndex() ).toInt() );
            if ( checkBox->isChecked() &&
                 typeBox->itemData( typeBox->currentIndex() )==kTreePicType ) {
                //pic is default pic
                sql.setNum( m_PicId );
                sql="UPDATE ttd_trees SET refpic='"+sql+"' WHERE treeId='"+reference+"'";
                qWarning() << sql;
                if ( ! q.exec( sql ) ) {
                    qWarning( "update ttd_trees failed" );
                } else {
		  OTUtils::setLastCommit();
		}
            }
            if (! checkBox->isChecked() &&
                typeBox->itemData( typeBox->currentIndex() )==kTreePicType&&
                m_WasDefault) {
                sql="UPDATE ttd_trees SET refpic='NULL' WHERE treeId='"+reference+"'";
                qWarning() << sql;
                if ( ! q.exec( sql ) ) {
                    qWarning( "update ttd_trees failed" );
                }else {
		  OTUtils::setLastCommit();
		}
            }
            bool isTree=true;
            int  picType=typeBox->itemData( typeBox->currentIndex() ).toInt();
            if (!picType==kTreePicType) {
                isTree=false;
            }
	 

            OTPicUpdateEvent* event= new OTPicUpdateEvent( m_PicId, reference.toInt(), (TPicType)picType );
            QCoreApplication::postEvent( OTUtils::getMainWindow(), event );
            qWarning( "event post" );
        }

    }
    return result;
}

void OTEditPicDlg::accept()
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
                int result= QMessageBox::warning ( this, OTEditPicDlg::tr( "Date is problematic" ) ,msg,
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
            int result= QMessageBox::warning ( this, OTEditPicDlg::tr( "Date is problematic" ) ,msg,
                                               QMessageBox::Ok ,
                                               QMessageBox::No );
            if ( result== QMessageBox::No ) {
                return; //return to dialog;
            }
        }
    }
    QDialog::accept();
}
