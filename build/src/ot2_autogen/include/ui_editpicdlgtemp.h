/********************************************************************************
** Form generated from reading UI file 'editpicdlgtemp.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_EDITPICDLGTEMP_H
#define UI_EDITPICDLGTEMP_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>
#include "otpixlabelnodistort.h"

QT_BEGIN_NAMESPACE

class Ui_editPicDlgTemp
{
public:
    QWidget *layoutWidget;
    QHBoxLayout *hboxLayout;
    QGridLayout *gridLayout;
    QLineEdit *filenameEdit;
    QComboBox *typeBox;
    QLabel *textLabel23;
    QLineEdit *titleEdit;
    QPushButton *chooseFileButton;
    QDateEdit *dateEdit;
    QLabel *textLabel27;
    QLabel *referenceLabel;
    QLabel *filenameLabel;
    QHBoxLayout *hboxLayout1;
    QPushButton *acceptButton;
    QPushButton *cancelButton;
    QSpacerItem *spacerItem;
    QLabel *titleLabel;
    QCheckBox *checkBox;
    QGroupBox *buttonGroup;
    QGridLayout *gridLayout1;
    QRadioButton *resize3Button;
    QRadioButton *resize4Button;
    QRadioButton *resize5Button;
    QRadioButton *resize6Button;
    QRadioButton *resize8Button;
    QRadioButton *noResizeButton;
    QComboBox *referenceBox;
    QTextEdit *noteEdit;
    QLabel *Type;
    OTPixLabelNoDistort *picLabel;

    void setupUi(QDialog *editPicDlgTemp)
    {
        if (editPicDlgTemp->objectName().isEmpty())
            editPicDlgTemp->setObjectName("editPicDlgTemp");
        editPicDlgTemp->resize(759, 589);
        layoutWidget = new QWidget(editPicDlgTemp);
        layoutWidget->setObjectName("layoutWidget");
        layoutWidget->setGeometry(QRect(10, 11, 721, 567));
        hboxLayout = new QHBoxLayout(layoutWidget);
        hboxLayout->setSpacing(6);
        hboxLayout->setContentsMargins(0, 0, 0, 0);
        hboxLayout->setObjectName("hboxLayout");
        hboxLayout->setContentsMargins(0, 0, 0, 0);
        gridLayout = new QGridLayout();
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(0, 0, 0, 0);
        gridLayout->setObjectName("gridLayout");
        filenameEdit = new QLineEdit(layoutWidget);
        filenameEdit->setObjectName("filenameEdit");
        filenameEdit->setMinimumSize(QSize(0, 25));
        filenameEdit->setReadOnly(true);

        gridLayout->addWidget(filenameEdit, 1, 1, 1, 1);

        typeBox = new QComboBox(layoutWidget);
        typeBox->setObjectName("typeBox");
        typeBox->setMinimumSize(QSize(0, 25));

        gridLayout->addWidget(typeBox, 3, 1, 1, 2);

        textLabel23 = new QLabel(layoutWidget);
        textLabel23->setObjectName("textLabel23");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(textLabel23->sizePolicy().hasHeightForWidth());
        textLabel23->setSizePolicy(sizePolicy);
        textLabel23->setMinimumSize(QSize(0, 25));

        gridLayout->addWidget(textLabel23, 2, 0, 1, 1);

        titleEdit = new QLineEdit(layoutWidget);
        titleEdit->setObjectName("titleEdit");
        titleEdit->setMinimumSize(QSize(0, 25));
        titleEdit->setReadOnly(false);

        gridLayout->addWidget(titleEdit, 0, 1, 1, 2);

        chooseFileButton = new QPushButton(layoutWidget);
        chooseFileButton->setObjectName("chooseFileButton");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(chooseFileButton->sizePolicy().hasHeightForWidth());
        chooseFileButton->setSizePolicy(sizePolicy1);
        chooseFileButton->setMinimumSize(QSize(0, 25));

        gridLayout->addWidget(chooseFileButton, 1, 2, 1, 1);

        dateEdit = new QDateEdit(layoutWidget);
        dateEdit->setObjectName("dateEdit");
        sizePolicy1.setHeightForWidth(dateEdit->sizePolicy().hasHeightForWidth());
        dateEdit->setSizePolicy(sizePolicy1);
        dateEdit->setMinimumSize(QSize(0, 25));

        gridLayout->addWidget(dateEdit, 2, 1, 1, 1);

        textLabel27 = new QLabel(layoutWidget);
        textLabel27->setObjectName("textLabel27");
        sizePolicy.setHeightForWidth(textLabel27->sizePolicy().hasHeightForWidth());
        textLabel27->setSizePolicy(sizePolicy);

        gridLayout->addWidget(textLabel27, 7, 0, 1, 3);

        referenceLabel = new QLabel(layoutWidget);
        referenceLabel->setObjectName("referenceLabel");
        referenceLabel->setEnabled(true);
        sizePolicy.setHeightForWidth(referenceLabel->sizePolicy().hasHeightForWidth());
        referenceLabel->setSizePolicy(sizePolicy);
        referenceLabel->setMinimumSize(QSize(0, 25));

        gridLayout->addWidget(referenceLabel, 4, 0, 1, 1);

        filenameLabel = new QLabel(layoutWidget);
        filenameLabel->setObjectName("filenameLabel");
        sizePolicy.setHeightForWidth(filenameLabel->sizePolicy().hasHeightForWidth());
        filenameLabel->setSizePolicy(sizePolicy);
        filenameLabel->setMinimumSize(QSize(0, 25));

        gridLayout->addWidget(filenameLabel, 1, 0, 1, 1);

        hboxLayout1 = new QHBoxLayout();
        hboxLayout1->setSpacing(6);
        hboxLayout1->setContentsMargins(0, 0, 0, 0);
        hboxLayout1->setObjectName("hboxLayout1");
        acceptButton = new QPushButton(layoutWidget);
        acceptButton->setObjectName("acceptButton");
        acceptButton->setEnabled(false);

        hboxLayout1->addWidget(acceptButton);

        cancelButton = new QPushButton(layoutWidget);
        cancelButton->setObjectName("cancelButton");

        hboxLayout1->addWidget(cancelButton);

        spacerItem = new QSpacerItem(41, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        hboxLayout1->addItem(spacerItem);


        gridLayout->addLayout(hboxLayout1, 9, 0, 1, 3);

        titleLabel = new QLabel(layoutWidget);
        titleLabel->setObjectName("titleLabel");
        sizePolicy.setHeightForWidth(titleLabel->sizePolicy().hasHeightForWidth());
        titleLabel->setSizePolicy(sizePolicy);
        titleLabel->setMinimumSize(QSize(0, 25));

        gridLayout->addWidget(titleLabel, 0, 0, 1, 1);

        checkBox = new QCheckBox(layoutWidget);
        checkBox->setObjectName("checkBox");
        checkBox->setEnabled(false);

        gridLayout->addWidget(checkBox, 5, 0, 1, 3);

        buttonGroup = new QGroupBox(layoutWidget);
        buttonGroup->setObjectName("buttonGroup");
        buttonGroup->setMinimumSize(QSize(16, 122));
        gridLayout1 = new QGridLayout(buttonGroup);
        gridLayout1->setSpacing(6);
        gridLayout1->setContentsMargins(10, 10, 10, 10);
        gridLayout1->setObjectName("gridLayout1");
        resize3Button = new QRadioButton(buttonGroup);
        resize3Button->setObjectName("resize3Button");

        gridLayout1->addWidget(resize3Button, 1, 0, 1, 1);

        resize4Button = new QRadioButton(buttonGroup);
        resize4Button->setObjectName("resize4Button");

        gridLayout1->addWidget(resize4Button, 2, 0, 1, 1);

        resize5Button = new QRadioButton(buttonGroup);
        resize5Button->setObjectName("resize5Button");

        gridLayout1->addWidget(resize5Button, 0, 1, 1, 1);

        resize6Button = new QRadioButton(buttonGroup);
        resize6Button->setObjectName("resize6Button");

        gridLayout1->addWidget(resize6Button, 1, 1, 1, 1);

        resize8Button = new QRadioButton(buttonGroup);
        resize8Button->setObjectName("resize8Button");

        gridLayout1->addWidget(resize8Button, 2, 1, 1, 1);

        noResizeButton = new QRadioButton(buttonGroup);
        noResizeButton->setObjectName("noResizeButton");
        noResizeButton->setChecked(true);

        gridLayout1->addWidget(noResizeButton, 0, 0, 1, 1);


        gridLayout->addWidget(buttonGroup, 6, 0, 1, 3);

        referenceBox = new QComboBox(layoutWidget);
        referenceBox->setObjectName("referenceBox");
        referenceBox->setMinimumSize(QSize(0, 25));

        gridLayout->addWidget(referenceBox, 4, 1, 1, 2);

        noteEdit = new QTextEdit(layoutWidget);
        noteEdit->setObjectName("noteEdit");
        QSizePolicy sizePolicy2(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Fixed);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(noteEdit->sizePolicy().hasHeightForWidth());
        noteEdit->setSizePolicy(sizePolicy2);

        gridLayout->addWidget(noteEdit, 8, 0, 1, 3);

        Type = new QLabel(layoutWidget);
        Type->setObjectName("Type");
        sizePolicy.setHeightForWidth(Type->sizePolicy().hasHeightForWidth());
        Type->setSizePolicy(sizePolicy);

        gridLayout->addWidget(Type, 3, 0, 1, 1);


        hboxLayout->addLayout(gridLayout);

        picLabel = new OTPixLabelNoDistort(layoutWidget);
        picLabel->setObjectName("picLabel");
        picLabel->setMinimumSize(QSize(300, 0));

        hboxLayout->addWidget(picLabel);

        QWidget::setTabOrder(filenameEdit, chooseFileButton);
        QWidget::setTabOrder(chooseFileButton, noResizeButton);
        QWidget::setTabOrder(noResizeButton, resize3Button);
        QWidget::setTabOrder(resize3Button, resize4Button);
        QWidget::setTabOrder(resize4Button, resize5Button);
        QWidget::setTabOrder(resize5Button, resize6Button);
        QWidget::setTabOrder(resize6Button, resize8Button);
        QWidget::setTabOrder(resize8Button, acceptButton);
        QWidget::setTabOrder(acceptButton, cancelButton);

        retranslateUi(editPicDlgTemp);

        acceptButton->setDefault(true);


        QMetaObject::connectSlotsByName(editPicDlgTemp);
    } // setupUi

    void retranslateUi(QDialog *editPicDlgTemp)
    {
        editPicDlgTemp->setWindowTitle(QCoreApplication::translate("editPicDlgTemp", "Add or Edit picture", nullptr));
        textLabel23->setText(QCoreApplication::translate("editPicDlgTemp", "Date: ", nullptr));
        titleEdit->setText(QString());
        chooseFileButton->setText(QCoreApplication::translate("editPicDlgTemp", "Choose...", nullptr));
        textLabel27->setText(QCoreApplication::translate("editPicDlgTemp", "Notes : ", nullptr));
        referenceLabel->setText(QCoreApplication::translate("editPicDlgTemp", "Reference : ", nullptr));
        filenameLabel->setText(QCoreApplication::translate("editPicDlgTemp", "File name", nullptr));
        acceptButton->setText(QCoreApplication::translate("editPicDlgTemp", "Accept", nullptr));
        cancelButton->setText(QCoreApplication::translate("editPicDlgTemp", "Cancel", nullptr));
        titleLabel->setText(QCoreApplication::translate("editPicDlgTemp", "Title", nullptr));
        checkBox->setText(QCoreApplication::translate("editPicDlgTemp", "Use picture as default", nullptr));
        buttonGroup->setTitle(QCoreApplication::translate("editPicDlgTemp", "Resize picture", nullptr));
        resize3Button->setText(QCoreApplication::translate("editPicDlgTemp", "400 x 400", nullptr));
        resize4Button->setText(QCoreApplication::translate("editPicDlgTemp", "500 x 500", nullptr));
        resize5Button->setText(QCoreApplication::translate("editPicDlgTemp", "600 x 600", nullptr));
        resize6Button->setText(QCoreApplication::translate("editPicDlgTemp", "800 x 800", nullptr));
        resize8Button->setText(QCoreApplication::translate("editPicDlgTemp", "1 000 x 1000", nullptr));
        noResizeButton->setText(QCoreApplication::translate("editPicDlgTemp", "No resize", nullptr));
        Type->setText(QCoreApplication::translate("editPicDlgTemp", "Type : ", nullptr));
    } // retranslateUi

};

namespace Ui {
    class editPicDlgTemp: public Ui_editPicDlgTemp {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_EDITPICDLGTEMP_H
