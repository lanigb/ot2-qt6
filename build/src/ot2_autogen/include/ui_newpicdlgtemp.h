/********************************************************************************
** Form generated from reading UI file 'newpicdlgtemp.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_NEWPICDLGTEMP_H
#define UI_NEWPICDLGTEMP_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "otpicturelistwidget.h"

QT_BEGIN_NAMESPACE

class Ui_newPicDlgTemp
{
public:
    QWidget *layoutWidget;
    QVBoxLayout *vboxLayout;
    OTPictureListWidget *m_PictureList;
    QHBoxLayout *hboxLayout;
    QGridLayout *gridLayout;
    QDateEdit *dateEdit;
    QLabel *referenceLabel;
    QLabel *textLabel23;
    QComboBox *typeBox;
    QLabel *Type;
    QComboBox *referenceBox;
    QGroupBox *buttonGroup;
    QWidget *layoutWidget1;
    QGridLayout *gridLayout1;
    QRadioButton *resize8Button;
    QRadioButton *resize5Button;
    QRadioButton *resize3Button;
    QRadioButton *resize6Button;
    QRadioButton *noResizeButton;
    QRadioButton *resize4Button;
    QHBoxLayout *hboxLayout1;
    QSpacerItem *spacerItem;
    QPushButton *chooseFileButton;
    QSpacerItem *spacerItem1;
    QPushButton *acceptButton;
    QPushButton *cancelButton;

    void setupUi(QDialog *newPicDlgTemp)
    {
        if (newPicDlgTemp->objectName().isEmpty())
            newPicDlgTemp->setObjectName("newPicDlgTemp");
        newPicDlgTemp->resize(913, 585);
        layoutWidget = new QWidget(newPicDlgTemp);
        layoutWidget->setObjectName("layoutWidget");
        layoutWidget->setGeometry(QRect(50, 10, 811, 561));
        vboxLayout = new QVBoxLayout(layoutWidget);
        vboxLayout->setSpacing(6);
        vboxLayout->setContentsMargins(0, 0, 0, 0);
        vboxLayout->setObjectName("vboxLayout");
        vboxLayout->setContentsMargins(0, 0, 0, 0);
        m_PictureList = new OTPictureListWidget(layoutWidget);
        m_PictureList->setObjectName("m_PictureList");
        m_PictureList->setMinimumSize(QSize(550, 350));

        vboxLayout->addWidget(m_PictureList);

        hboxLayout = new QHBoxLayout();
        hboxLayout->setSpacing(6);
        hboxLayout->setContentsMargins(0, 0, 0, 0);
        hboxLayout->setObjectName("hboxLayout");
        gridLayout = new QGridLayout();
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(0, 0, 0, 0);
        gridLayout->setObjectName("gridLayout");
        dateEdit = new QDateEdit(layoutWidget);
        dateEdit->setObjectName("dateEdit");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(dateEdit->sizePolicy().hasHeightForWidth());
        dateEdit->setSizePolicy(sizePolicy);
        dateEdit->setMinimumSize(QSize(100, 25));

        gridLayout->addWidget(dateEdit, 0, 1, 1, 1);

        referenceLabel = new QLabel(layoutWidget);
        referenceLabel->setObjectName("referenceLabel");
        referenceLabel->setEnabled(true);
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(referenceLabel->sizePolicy().hasHeightForWidth());
        referenceLabel->setSizePolicy(sizePolicy1);
        referenceLabel->setMinimumSize(QSize(0, 25));

        gridLayout->addWidget(referenceLabel, 2, 0, 1, 1);

        textLabel23 = new QLabel(layoutWidget);
        textLabel23->setObjectName("textLabel23");
        sizePolicy1.setHeightForWidth(textLabel23->sizePolicy().hasHeightForWidth());
        textLabel23->setSizePolicy(sizePolicy1);
        textLabel23->setMinimumSize(QSize(0, 25));

        gridLayout->addWidget(textLabel23, 0, 0, 1, 1);

        typeBox = new QComboBox(layoutWidget);
        typeBox->setObjectName("typeBox");
        typeBox->setMinimumSize(QSize(150, 25));

        gridLayout->addWidget(typeBox, 1, 1, 1, 1);

        Type = new QLabel(layoutWidget);
        Type->setObjectName("Type");
        sizePolicy1.setHeightForWidth(Type->sizePolicy().hasHeightForWidth());
        Type->setSizePolicy(sizePolicy1);

        gridLayout->addWidget(Type, 1, 0, 1, 1);

        referenceBox = new QComboBox(layoutWidget);
        referenceBox->setObjectName("referenceBox");
        referenceBox->setMinimumSize(QSize(0, 25));

        gridLayout->addWidget(referenceBox, 2, 1, 1, 1);


        hboxLayout->addLayout(gridLayout);

        buttonGroup = new QGroupBox(layoutWidget);
        buttonGroup->setObjectName("buttonGroup");
        buttonGroup->setMinimumSize(QSize(281, 122));
        layoutWidget1 = new QWidget(buttonGroup);
        layoutWidget1->setObjectName("layoutWidget1");
        layoutWidget1->setGeometry(QRect(12, 29, 310, 89));
        gridLayout1 = new QGridLayout(layoutWidget1);
        gridLayout1->setSpacing(6);
        gridLayout1->setContentsMargins(0, 0, 0, 0);
        gridLayout1->setObjectName("gridLayout1");
        gridLayout1->setContentsMargins(0, 0, 0, 0);
        resize8Button = new QRadioButton(layoutWidget1);
        resize8Button->setObjectName("resize8Button");

        gridLayout1->addWidget(resize8Button, 2, 1, 1, 1);

        resize5Button = new QRadioButton(layoutWidget1);
        resize5Button->setObjectName("resize5Button");

        gridLayout1->addWidget(resize5Button, 0, 1, 1, 1);

        resize3Button = new QRadioButton(layoutWidget1);
        resize3Button->setObjectName("resize3Button");

        gridLayout1->addWidget(resize3Button, 1, 0, 1, 1);

        resize6Button = new QRadioButton(layoutWidget1);
        resize6Button->setObjectName("resize6Button");

        gridLayout1->addWidget(resize6Button, 1, 1, 1, 1);

        noResizeButton = new QRadioButton(layoutWidget1);
        noResizeButton->setObjectName("noResizeButton");
        noResizeButton->setMinimumSize(QSize(190, 0));
        noResizeButton->setChecked(true);

        gridLayout1->addWidget(noResizeButton, 0, 0, 1, 1);

        resize4Button = new QRadioButton(layoutWidget1);
        resize4Button->setObjectName("resize4Button");

        gridLayout1->addWidget(resize4Button, 2, 0, 1, 1);


        hboxLayout->addWidget(buttonGroup);


        vboxLayout->addLayout(hboxLayout);

        hboxLayout1 = new QHBoxLayout();
        hboxLayout1->setSpacing(6);
        hboxLayout1->setContentsMargins(0, 0, 0, 0);
        hboxLayout1->setObjectName("hboxLayout1");
        spacerItem = new QSpacerItem(350, 20, QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Minimum);

        hboxLayout1->addItem(spacerItem);

        chooseFileButton = new QPushButton(layoutWidget);
        chooseFileButton->setObjectName("chooseFileButton");
        sizePolicy.setHeightForWidth(chooseFileButton->sizePolicy().hasHeightForWidth());
        chooseFileButton->setSizePolicy(sizePolicy);
        chooseFileButton->setMinimumSize(QSize(100, 25));

        hboxLayout1->addWidget(chooseFileButton);

        spacerItem1 = new QSpacerItem(20, 20, QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Minimum);

        hboxLayout1->addItem(spacerItem1);

        acceptButton = new QPushButton(layoutWidget);
        acceptButton->setObjectName("acceptButton");
        acceptButton->setEnabled(false);

        hboxLayout1->addWidget(acceptButton);

        cancelButton = new QPushButton(layoutWidget);
        cancelButton->setObjectName("cancelButton");

        hboxLayout1->addWidget(cancelButton);


        vboxLayout->addLayout(hboxLayout1);

        QWidget::setTabOrder(chooseFileButton, noResizeButton);
        QWidget::setTabOrder(noResizeButton, resize3Button);
        QWidget::setTabOrder(resize3Button, resize4Button);
        QWidget::setTabOrder(resize4Button, resize5Button);
        QWidget::setTabOrder(resize5Button, resize6Button);
        QWidget::setTabOrder(resize6Button, resize8Button);
        QWidget::setTabOrder(resize8Button, acceptButton);
        QWidget::setTabOrder(acceptButton, cancelButton);

        retranslateUi(newPicDlgTemp);

        acceptButton->setDefault(true);


        QMetaObject::connectSlotsByName(newPicDlgTemp);
    } // setupUi

    void retranslateUi(QDialog *newPicDlgTemp)
    {
        newPicDlgTemp->setWindowTitle(QCoreApplication::translate("newPicDlgTemp", "Add or Edit picture", nullptr));
        referenceLabel->setText(QCoreApplication::translate("newPicDlgTemp", "Reference : ", nullptr));
        textLabel23->setText(QCoreApplication::translate("newPicDlgTemp", "Date: ", nullptr));
        Type->setText(QCoreApplication::translate("newPicDlgTemp", "Type : ", nullptr));
        buttonGroup->setTitle(QCoreApplication::translate("newPicDlgTemp", "Resize picture", nullptr));
        resize8Button->setText(QCoreApplication::translate("newPicDlgTemp", "1 000 x 1000", nullptr));
        resize5Button->setText(QCoreApplication::translate("newPicDlgTemp", "600 x 600", nullptr));
        resize3Button->setText(QCoreApplication::translate("newPicDlgTemp", "400 x 400", nullptr));
        resize6Button->setText(QCoreApplication::translate("newPicDlgTemp", "800 x 800", nullptr));
        noResizeButton->setText(QCoreApplication::translate("newPicDlgTemp", "No resize", nullptr));
        resize4Button->setText(QCoreApplication::translate("newPicDlgTemp", "500 x 500", nullptr));
        chooseFileButton->setText(QCoreApplication::translate("newPicDlgTemp", "Add Files...", nullptr));
        acceptButton->setText(QCoreApplication::translate("newPicDlgTemp", "Accept", nullptr));
        cancelButton->setText(QCoreApplication::translate("newPicDlgTemp", "Cancel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class newPicDlgTemp: public Ui_newPicDlgTemp {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_NEWPICDLGTEMP_H
