/********************************************************************************
** Form generated from reading UI file 'newtreedlg.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_NEWTREEDLG_H
#define UI_NEWTREEDLG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "otpixlabelnodistort.h"

QT_BEGIN_NAMESPACE

class Ui_newTreeDlg
{
public:
    QWidget *widget;
    QWidget *widget_2;
    QWidget *widget_3;
    QWidget *widget_4;
    QWidget *widget_5;
    QGroupBox *groupBox1;
    QWidget *widget_6;
    QWidget *widget_7;
    QWidget *widget_8;
    QWidget *layoutWidget_2;
    QGridLayout *gridLayout;
    QSpacerItem *spacerItem;
    QLabel *textLabel22;
    QLabel *Type;
    QLabel *textLabel24;
    QSpacerItem *spacerItem1;
    QLabel *textLabel21;
    QLineEdit *saleEdit;
    QComboBox *originBox;
    QComboBox *originTreeBox;
    QSpacerItem *spacerItem2;
    QSpinBox *priceSpin;
    QLabel *textLabel23;
    QLabel *originTreeLabel;
    QSpinBox *ageSpin;
    QLineEdit *placeEdit;
    QLabel *textLabel25;
    QDateEdit *dateEdit;
    QWidget *layoutWidget_3;
    QVBoxLayout *vboxLayout;
    QLabel *textLabel27;
    QTextEdit *noteEdit;
    QWidget *layoutWidget_4;
    QHBoxLayout *hboxLayout;
    QPushButton *acceptButton;
    QPushButton *cancelButton;
    QSpacerItem *spacerItem3;
    QWidget *layoutWidget_5;
    QGridLayout *gridLayout1;
    QSpacerItem *spacerItem4;
    QLabel *textLabel17_2;
    QLabel *textLabel16;
    QComboBox *styleBox;
    QLineEdit *nameEdit;
    QSpinBox *numberSpin;
    QComboBox *treeType;
    QLabel *textLabel17;
    QLabel *textLabel18;
    QComboBox *speciesBox;
    QLabel *textLabel19;
    QWidget *layoutWidget;
    QGridLayout *gridLayout2;
    QPushButton *choosePicture;
    QSpacerItem *spacerItem5;
    QSpacerItem *spacerItem6;
    OTPixLabelNoDistort *treePic;

    void setupUi(QDialog *newTreeDlg)
    {
        if (newTreeDlg->objectName().isEmpty())
            newTreeDlg->setObjectName("newTreeDlg");
        newTreeDlg->resize(1005, 733);
        newTreeDlg->setMinimumSize(QSize(16, 16));
        widget = new QWidget(newTreeDlg);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(11, 11, 480, 680));
        widget_2 = new QWidget(newTreeDlg);
        widget_2->setObjectName("widget_2");
        widget_2->setGeometry(QRect(23, 23, 456, 185));
        widget_3 = new QWidget(newTreeDlg);
        widget_3->setObjectName("widget_3");
        widget_3->setGeometry(QRect(35, 35, 441, 177));
        widget_4 = new QWidget(newTreeDlg);
        widget_4->setObjectName("widget_4");
        widget_4->setGeometry(QRect(140, 130, 335, 50));
        widget_5 = new QWidget(newTreeDlg);
        widget_5->setObjectName("widget_5");
        widget_5->setGeometry(QRect(23, 36, 451, 225));
        groupBox1 = new QGroupBox(newTreeDlg);
        groupBox1->setObjectName("groupBox1");
        groupBox1->setGeometry(QRect(24, 194, 449, 311));
        QSizePolicy sizePolicy(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(groupBox1->sizePolicy().hasHeightForWidth());
        groupBox1->setSizePolicy(sizePolicy);
        widget_6 = new QWidget(groupBox1);
        widget_6->setObjectName("widget_6");
        widget_6->setGeometry(QRect(166, 217, 268, 40));
        widget_7 = new QWidget(groupBox1);
        widget_7->setObjectName("widget_7");
        widget_7->setGeometry(QRect(166, 141, 268, 40));
        widget_8 = new QWidget(groupBox1);
        widget_8->setObjectName("widget_8");
        widget_8->setGeometry(QRect(166, 96, 268, 40));
        layoutWidget_2 = new QWidget(groupBox1);
        layoutWidget_2->setObjectName("layoutWidget_2");
        layoutWidget_2->setGeometry(QRect(20, 40, 411, 261));
        gridLayout = new QGridLayout(layoutWidget_2);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(0, 0, 0, 0);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setContentsMargins(0, 0, 0, 0);
        spacerItem = new QSpacerItem(180, 38, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout->addItem(spacerItem, 5, 2, 1, 2);

        textLabel22 = new QLabel(layoutWidget_2);
        textLabel22->setObjectName("textLabel22");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(textLabel22->sizePolicy().hasHeightForWidth());
        textLabel22->setSizePolicy(sizePolicy1);
        textLabel22->setAlignment(Qt::AlignVCenter);
        textLabel22->setIndent(-1);

        gridLayout->addWidget(textLabel22, 1, 0, 1, 1);

        Type = new QLabel(layoutWidget_2);
        Type->setObjectName("Type");
        sizePolicy1.setHeightForWidth(Type->sizePolicy().hasHeightForWidth());
        Type->setSizePolicy(sizePolicy1);

        gridLayout->addWidget(Type, 0, 0, 1, 1);

        textLabel24 = new QLabel(layoutWidget_2);
        textLabel24->setObjectName("textLabel24");
        sizePolicy1.setHeightForWidth(textLabel24->sizePolicy().hasHeightForWidth());
        textLabel24->setSizePolicy(sizePolicy1);

        gridLayout->addWidget(textLabel24, 3, 0, 1, 1);

        spacerItem1 = new QSpacerItem(146, 38, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout->addItem(spacerItem1, 2, 3, 1, 1);

        textLabel21 = new QLabel(layoutWidget_2);
        textLabel21->setObjectName("textLabel21");
        sizePolicy1.setHeightForWidth(textLabel21->sizePolicy().hasHeightForWidth());
        textLabel21->setSizePolicy(sizePolicy1);

        gridLayout->addWidget(textLabel21, 4, 0, 1, 1);

        saleEdit = new QLineEdit(layoutWidget_2);
        saleEdit->setObjectName("saleEdit");
        saleEdit->setMaximumSize(QSize(32767, 25));

        gridLayout->addWidget(saleEdit, 1, 1, 1, 3);

        originBox = new QComboBox(layoutWidget_2);
        originBox->setObjectName("originBox");
        QSizePolicy sizePolicy2(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Fixed);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(originBox->sizePolicy().hasHeightForWidth());
        originBox->setSizePolicy(sizePolicy2);
        originBox->setFocusPolicy(Qt::StrongFocus);

        gridLayout->addWidget(originBox, 0, 1, 1, 3);

        originTreeBox = new QComboBox(layoutWidget_2);
        originTreeBox->setObjectName("originTreeBox");
        originTreeBox->setEnabled(false);
        sizePolicy2.setHeightForWidth(originTreeBox->sizePolicy().hasHeightForWidth());
        originTreeBox->setSizePolicy(sizePolicy2);
        originTreeBox->setFocusPolicy(Qt::StrongFocus);

        gridLayout->addWidget(originTreeBox, 6, 1, 1, 3);

        spacerItem2 = new QSpacerItem(180, 38, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout->addItem(spacerItem2, 3, 2, 1, 2);

        priceSpin = new QSpinBox(layoutWidget_2);
        priceSpin->setObjectName("priceSpin");
        priceSpin->setMinimumSize(QSize(80, 0));
        priceSpin->setMaximum(99999);

        gridLayout->addWidget(priceSpin, 5, 1, 1, 1);

        textLabel23 = new QLabel(layoutWidget_2);
        textLabel23->setObjectName("textLabel23");
        QSizePolicy sizePolicy3(QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Preferred);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(textLabel23->sizePolicy().hasHeightForWidth());
        textLabel23->setSizePolicy(sizePolicy3);

        gridLayout->addWidget(textLabel23, 2, 0, 1, 1);

        originTreeLabel = new QLabel(layoutWidget_2);
        originTreeLabel->setObjectName("originTreeLabel");
        originTreeLabel->setEnabled(false);
        sizePolicy1.setHeightForWidth(originTreeLabel->sizePolicy().hasHeightForWidth());
        originTreeLabel->setSizePolicy(sizePolicy1);

        gridLayout->addWidget(originTreeLabel, 6, 0, 1, 1);

        ageSpin = new QSpinBox(layoutWidget_2);
        ageSpin->setObjectName("ageSpin");
        ageSpin->setMinimumSize(QSize(80, 0));
        ageSpin->setMaximum(500);

        gridLayout->addWidget(ageSpin, 3, 1, 1, 1);

        placeEdit = new QLineEdit(layoutWidget_2);
        placeEdit->setObjectName("placeEdit");

        gridLayout->addWidget(placeEdit, 4, 1, 1, 3);

        textLabel25 = new QLabel(layoutWidget_2);
        textLabel25->setObjectName("textLabel25");
        sizePolicy1.setHeightForWidth(textLabel25->sizePolicy().hasHeightForWidth());
        textLabel25->setSizePolicy(sizePolicy1);

        gridLayout->addWidget(textLabel25, 5, 0, 1, 1);

        dateEdit = new QDateEdit(layoutWidget_2);
        dateEdit->setObjectName("dateEdit");
        dateEdit->setMinimumSize(QSize(110, 0));

        gridLayout->addWidget(dateEdit, 2, 1, 1, 2);

        layoutWidget_3 = new QWidget(newTreeDlg);
        layoutWidget_3->setObjectName("layoutWidget_3");
        layoutWidget_3->setGeometry(QRect(23, 519, 451, 106));
        vboxLayout = new QVBoxLayout(layoutWidget_3);
        vboxLayout->setSpacing(6);
        vboxLayout->setContentsMargins(0, 0, 0, 0);
        vboxLayout->setObjectName("vboxLayout");
        vboxLayout->setContentsMargins(0, 0, 0, 0);
        textLabel27 = new QLabel(layoutWidget_3);
        textLabel27->setObjectName("textLabel27");

        vboxLayout->addWidget(textLabel27);

        noteEdit = new QTextEdit(layoutWidget_3);
        noteEdit->setObjectName("noteEdit");
        noteEdit->setLineWidth(1);

        vboxLayout->addWidget(noteEdit);

        layoutWidget_4 = new QWidget(newTreeDlg);
        layoutWidget_4->setObjectName("layoutWidget_4");
        layoutWidget_4->setGeometry(QRect(23, 627, 451, 52));
        hboxLayout = new QHBoxLayout(layoutWidget_4);
        hboxLayout->setSpacing(6);
        hboxLayout->setContentsMargins(11, 11, 11, 11);
        hboxLayout->setObjectName("hboxLayout");
        hboxLayout->setContentsMargins(0, 0, 0, 0);
        acceptButton = new QPushButton(layoutWidget_4);
        acceptButton->setObjectName("acceptButton");

        hboxLayout->addWidget(acceptButton);

        cancelButton = new QPushButton(layoutWidget_4);
        cancelButton->setObjectName("cancelButton");

        hboxLayout->addWidget(cancelButton);

        spacerItem3 = new QSpacerItem(71, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        hboxLayout->addItem(spacerItem3);

        layoutWidget_5 = new QWidget(newTreeDlg);
        layoutWidget_5->setObjectName("layoutWidget_5");
        layoutWidget_5->setGeometry(QRect(24, 9, 451, 181));
        gridLayout1 = new QGridLayout(layoutWidget_5);
        gridLayout1->setSpacing(6);
        gridLayout1->setContentsMargins(0, 0, 0, 0);
        gridLayout1->setObjectName("gridLayout1");
        gridLayout1->setContentsMargins(0, 0, 0, 0);
        spacerItem4 = new QSpacerItem(211, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout1->addItem(spacerItem4, 3, 2, 1, 1);

        textLabel17_2 = new QLabel(layoutWidget_5);
        textLabel17_2->setObjectName("textLabel17_2");
        sizePolicy1.setHeightForWidth(textLabel17_2->sizePolicy().hasHeightForWidth());
        textLabel17_2->setSizePolicy(sizePolicy1);

        gridLayout1->addWidget(textLabel17_2, 1, 0, 1, 1);

        textLabel16 = new QLabel(layoutWidget_5);
        textLabel16->setObjectName("textLabel16");
        sizePolicy1.setHeightForWidth(textLabel16->sizePolicy().hasHeightForWidth());
        textLabel16->setSizePolicy(sizePolicy1);

        gridLayout1->addWidget(textLabel16, 0, 0, 1, 1);

        styleBox = new QComboBox(layoutWidget_5);
        styleBox->setObjectName("styleBox");
        QSizePolicy sizePolicy4(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Preferred);
        sizePolicy4.setHorizontalStretch(0);
        sizePolicy4.setVerticalStretch(0);
        sizePolicy4.setHeightForWidth(styleBox->sizePolicy().hasHeightForWidth());
        styleBox->setSizePolicy(sizePolicy4);
        styleBox->setFocusPolicy(Qt::StrongFocus);

        gridLayout1->addWidget(styleBox, 4, 1, 1, 2);

        nameEdit = new QLineEdit(layoutWidget_5);
        nameEdit->setObjectName("nameEdit");

        gridLayout1->addWidget(nameEdit, 0, 1, 1, 2);

        numberSpin = new QSpinBox(layoutWidget_5);
        numberSpin->setObjectName("numberSpin");
        numberSpin->setMaximum(9999);
        numberSpin->setMinimum(1);

        gridLayout1->addWidget(numberSpin, 3, 1, 1, 1);

        treeType = new QComboBox(layoutWidget_5);
        treeType->setObjectName("treeType");
        sizePolicy2.setHeightForWidth(treeType->sizePolicy().hasHeightForWidth());
        treeType->setSizePolicy(sizePolicy2);

        gridLayout1->addWidget(treeType, 1, 1, 1, 2);

        textLabel17 = new QLabel(layoutWidget_5);
        textLabel17->setObjectName("textLabel17");
        sizePolicy1.setHeightForWidth(textLabel17->sizePolicy().hasHeightForWidth());
        textLabel17->setSizePolicy(sizePolicy1);

        gridLayout1->addWidget(textLabel17, 2, 0, 1, 1);

        textLabel18 = new QLabel(layoutWidget_5);
        textLabel18->setObjectName("textLabel18");
        sizePolicy1.setHeightForWidth(textLabel18->sizePolicy().hasHeightForWidth());
        textLabel18->setSizePolicy(sizePolicy1);

        gridLayout1->addWidget(textLabel18, 3, 0, 1, 1);

        speciesBox = new QComboBox(layoutWidget_5);
        speciesBox->setObjectName("speciesBox");
        sizePolicy2.setHeightForWidth(speciesBox->sizePolicy().hasHeightForWidth());
        speciesBox->setSizePolicy(sizePolicy2);
        speciesBox->setFocusPolicy(Qt::StrongFocus);

        gridLayout1->addWidget(speciesBox, 2, 1, 1, 2);

        textLabel19 = new QLabel(layoutWidget_5);
        textLabel19->setObjectName("textLabel19");
        sizePolicy1.setHeightForWidth(textLabel19->sizePolicy().hasHeightForWidth());
        textLabel19->setSizePolicy(sizePolicy1);

        gridLayout1->addWidget(textLabel19, 4, 0, 1, 1);

        layoutWidget = new QWidget(newTreeDlg);
        layoutWidget->setObjectName("layoutWidget");
        layoutWidget->setGeometry(QRect(497, 11, 461, 680));
        gridLayout2 = new QGridLayout(layoutWidget);
        gridLayout2->setSpacing(6);
        gridLayout2->setContentsMargins(11, 11, 11, 11);
        gridLayout2->setObjectName("gridLayout2");
        gridLayout2->setContentsMargins(0, 0, 0, 0);
        choosePicture = new QPushButton(layoutWidget);
        choosePicture->setObjectName("choosePicture");
        sizePolicy.setHeightForWidth(choosePicture->sizePolicy().hasHeightForWidth());
        choosePicture->setSizePolicy(sizePolicy);
        choosePicture->setMinimumSize(QSize(160, 0));

        gridLayout2->addWidget(choosePicture, 1, 1, 1, 1);

        spacerItem5 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout2->addItem(spacerItem5, 1, 0, 1, 1);

        spacerItem6 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout2->addItem(spacerItem6, 1, 2, 1, 1);

        treePic = new OTPixLabelNoDistort(layoutWidget);
        treePic->setObjectName("treePic");

        gridLayout2->addWidget(treePic, 0, 0, 1, 3);

        QWidget::setTabOrder(nameEdit, treeType);
        QWidget::setTabOrder(treeType, speciesBox);
        QWidget::setTabOrder(speciesBox, numberSpin);
        QWidget::setTabOrder(numberSpin, styleBox);
        QWidget::setTabOrder(styleBox, originBox);
        QWidget::setTabOrder(originBox, saleEdit);
        QWidget::setTabOrder(saleEdit, dateEdit);
        QWidget::setTabOrder(dateEdit, ageSpin);
        QWidget::setTabOrder(ageSpin, placeEdit);
        QWidget::setTabOrder(placeEdit, priceSpin);
        QWidget::setTabOrder(priceSpin, originTreeBox);
        QWidget::setTabOrder(originTreeBox, noteEdit);
        QWidget::setTabOrder(noteEdit, acceptButton);
        QWidget::setTabOrder(acceptButton, cancelButton);
        QWidget::setTabOrder(cancelButton, choosePicture);

        retranslateUi(newTreeDlg);
        QObject::connect(acceptButton, &QPushButton::clicked, newTreeDlg, qOverload<>(&QDialog::accept));
        QObject::connect(cancelButton, &QPushButton::clicked, newTreeDlg, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(newTreeDlg);
    } // setupUi

    void retranslateUi(QDialog *newTreeDlg)
    {
        newTreeDlg->setWindowTitle(QCoreApplication::translate("newTreeDlg", "Add or Edit a Tree", nullptr));
        groupBox1->setTitle(QCoreApplication::translate("newTreeDlg", "Origin : ", nullptr));
        textLabel22->setText(QCoreApplication::translate("newTreeDlg", "Donator or  resaler :   ", nullptr));
        Type->setText(QCoreApplication::translate("newTreeDlg", "Type : ", nullptr));
        textLabel24->setText(QCoreApplication::translate("newTreeDlg", "Age at creation : ", nullptr));
        textLabel21->setText(QCoreApplication::translate("newTreeDlg", "Place of origin : ", nullptr));
        textLabel23->setText(QCoreApplication::translate("newTreeDlg", "Date : ", nullptr));
        originTreeLabel->setText(QCoreApplication::translate("newTreeDlg", "Origin tree : ", nullptr));
        textLabel25->setText(QCoreApplication::translate("newTreeDlg", "Price : ", nullptr));
        textLabel27->setText(QCoreApplication::translate("newTreeDlg", "Notes : ", nullptr));
        acceptButton->setText(QCoreApplication::translate("newTreeDlg", "Accept", nullptr));
        cancelButton->setText(QCoreApplication::translate("newTreeDlg", "Cancel", nullptr));
        textLabel17_2->setText(QCoreApplication::translate("newTreeDlg", "Status : ", nullptr));
        textLabel16->setText(QCoreApplication::translate("newTreeDlg", "Name of tree : ", nullptr));
        nameEdit->setText(QString());
        textLabel17->setText(QCoreApplication::translate("newTreeDlg", "Species : ", nullptr));
        textLabel18->setText(QCoreApplication::translate("newTreeDlg", "Number : ", nullptr));
        textLabel19->setText(QCoreApplication::translate("newTreeDlg", "Style : ", nullptr));
        choosePicture->setText(QCoreApplication::translate("newTreeDlg", "Choose picture...", nullptr));
        treePic->setText(QCoreApplication::translate("newTreeDlg", "no picture yet", nullptr));
    } // retranslateUi

};

namespace Ui {
    class newTreeDlg: public Ui_newTreeDlg {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_NEWTREEDLG_H
