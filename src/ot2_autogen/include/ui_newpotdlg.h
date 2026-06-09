/********************************************************************************
** Form generated from reading UI file 'newpotdlg.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_NEWPOTDLG_H
#define UI_NEWPOTDLG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTextEdit>

QT_BEGIN_NAMESPACE

class Ui_NewPotDlg
{
public:
    QGridLayout *gridLayout;
    QHBoxLayout *hboxLayout;
    QLabel *textLabel12;
    QTextEdit *textEdit;
    QHBoxLayout *hboxLayout1;
    QSpacerItem *spacerItem;
    QPushButton *buttonCancel;
    QPushButton *buttonOk;
    QGridLayout *gridLayout1;
    QSpinBox *depthBox;
    QLabel *textLabel8;
    QLineEdit *nameEdit;
    QLabel *textLabel1;
    QLineEdit *originEdit;
    QDateEdit *dateEdit;
    QLabel *textLabel6;
    QLabel *textLabel3;
    QLabel *textLabel4;
    QLabel *textLabel2;
    QSpinBox *priceBox;
    QLabel *textLabel11;
    QSpinBox *volumeBox;
    QCheckBox *checkBox;
    QSpinBox *lengthBox;
    QLabel *textLabel9;
    QSpinBox *widthBox;
    QLabel *textLabel7;
    QLineEdit *colorEdit;
    QLabel *textLabel10;
    QLineEdit *potterEdit;
    QLabel *textLabel_;
    QComboBox *shapeBox;

    void setupUi(QDialog *NewPotDlg)
    {
        if (NewPotDlg->objectName().isEmpty())
            NewPotDlg->setObjectName("NewPotDlg");
        NewPotDlg->resize(593, 499);
        gridLayout = new QGridLayout(NewPotDlg);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setHorizontalSpacing(6);
        gridLayout->setVerticalSpacing(6);
        gridLayout->setContentsMargins(10, 10, 10, 10);
        hboxLayout = new QHBoxLayout();
        hboxLayout->setSpacing(6);
        hboxLayout->setObjectName("hboxLayout");
        hboxLayout->setContentsMargins(0, 0, 0, 0);
        textLabel12 = new QLabel(NewPotDlg);
        textLabel12->setObjectName("textLabel12");
        textLabel12->setAlignment(Qt::AlignTop);

        hboxLayout->addWidget(textLabel12);

        textEdit = new QTextEdit(NewPotDlg);
        textEdit->setObjectName("textEdit");
        textEdit->setAutoFormatting(QTextEdit::AutoAll);
        textEdit->setTabChangesFocus(true);

        hboxLayout->addWidget(textEdit);


        gridLayout->addLayout(hboxLayout, 1, 0, 1, 2);

        hboxLayout1 = new QHBoxLayout();
        hboxLayout1->setSpacing(6);
        hboxLayout1->setObjectName("hboxLayout1");
        hboxLayout1->setContentsMargins(0, 0, 0, 0);
        spacerItem = new QSpacerItem(20, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        hboxLayout1->addItem(spacerItem);

        buttonCancel = new QPushButton(NewPotDlg);
        buttonCancel->setObjectName("buttonCancel");
        buttonCancel->setAutoDefault(true);

        hboxLayout1->addWidget(buttonCancel);

        buttonOk = new QPushButton(NewPotDlg);
        buttonOk->setObjectName("buttonOk");
        buttonOk->setAutoDefault(true);

        hboxLayout1->addWidget(buttonOk);


        gridLayout->addLayout(hboxLayout1, 2, 0, 1, 2);

        gridLayout1 = new QGridLayout();
        gridLayout1->setSpacing(6);
        gridLayout1->setObjectName("gridLayout1");
        gridLayout1->setHorizontalSpacing(6);
        gridLayout1->setVerticalSpacing(6);
        gridLayout1->setContentsMargins(0, 0, 0, 0);
        depthBox = new QSpinBox(NewPotDlg);
        depthBox->setObjectName("depthBox");
        depthBox->setMaximumSize(QSize(150, 32767));
        depthBox->setMaximum(999);

        gridLayout1->addWidget(depthBox, 5, 1, 1, 1);

        textLabel8 = new QLabel(NewPotDlg);
        textLabel8->setObjectName("textLabel8");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(textLabel8->sizePolicy().hasHeightForWidth());
        textLabel8->setSizePolicy(sizePolicy);

        gridLayout1->addWidget(textLabel8, 9, 0, 1, 1);

        nameEdit = new QLineEdit(NewPotDlg);
        nameEdit->setObjectName("nameEdit");
        nameEdit->setMaximumSize(QSize(150, 32767));

        gridLayout1->addWidget(nameEdit, 0, 1, 1, 1);

        textLabel1 = new QLabel(NewPotDlg);
        textLabel1->setObjectName("textLabel1");
        sizePolicy.setHeightForWidth(textLabel1->sizePolicy().hasHeightForWidth());
        textLabel1->setSizePolicy(sizePolicy);

        gridLayout1->addWidget(textLabel1, 0, 0, 1, 1);

        originEdit = new QLineEdit(NewPotDlg);
        originEdit->setObjectName("originEdit");
        originEdit->setMaximumSize(QSize(150, 32767));

        gridLayout1->addWidget(originEdit, 1, 1, 1, 1);

        dateEdit = new QDateEdit(NewPotDlg);
        dateEdit->setObjectName("dateEdit");
        dateEdit->setMaximumSize(QSize(150, 32767));

        gridLayout1->addWidget(dateEdit, 10, 1, 1, 1);

        textLabel6 = new QLabel(NewPotDlg);
        textLabel6->setObjectName("textLabel6");
        sizePolicy.setHeightForWidth(textLabel6->sizePolicy().hasHeightForWidth());
        textLabel6->setSizePolicy(sizePolicy);

        gridLayout1->addWidget(textLabel6, 7, 0, 1, 1);

        textLabel3 = new QLabel(NewPotDlg);
        textLabel3->setObjectName("textLabel3");
        sizePolicy.setHeightForWidth(textLabel3->sizePolicy().hasHeightForWidth());
        textLabel3->setSizePolicy(sizePolicy);

        gridLayout1->addWidget(textLabel3, 4, 0, 1, 1);

        textLabel4 = new QLabel(NewPotDlg);
        textLabel4->setObjectName("textLabel4");
        sizePolicy.setHeightForWidth(textLabel4->sizePolicy().hasHeightForWidth());
        textLabel4->setSizePolicy(sizePolicy);

        gridLayout1->addWidget(textLabel4, 5, 0, 1, 1);

        textLabel2 = new QLabel(NewPotDlg);
        textLabel2->setObjectName("textLabel2");
        sizePolicy.setHeightForWidth(textLabel2->sizePolicy().hasHeightForWidth());
        textLabel2->setSizePolicy(sizePolicy);

        gridLayout1->addWidget(textLabel2, 3, 0, 1, 1);

        priceBox = new QSpinBox(NewPotDlg);
        priceBox->setObjectName("priceBox");
        priceBox->setMaximumSize(QSize(150, 32767));
        priceBox->setMaximum(99999);

        gridLayout1->addWidget(priceBox, 9, 1, 1, 1);

        textLabel11 = new QLabel(NewPotDlg);
        textLabel11->setObjectName("textLabel11");
        sizePolicy.setHeightForWidth(textLabel11->sizePolicy().hasHeightForWidth());
        textLabel11->setSizePolicy(sizePolicy);

        gridLayout1->addWidget(textLabel11, 2, 0, 1, 1);

        volumeBox = new QSpinBox(NewPotDlg);
        volumeBox->setObjectName("volumeBox");
        volumeBox->setMaximumSize(QSize(150, 32767));
        volumeBox->setMaximum(999);

        gridLayout1->addWidget(volumeBox, 6, 1, 1, 1);

        checkBox = new QCheckBox(NewPotDlg);
        checkBox->setObjectName("checkBox");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(checkBox->sizePolicy().hasHeightForWidth());
        checkBox->setSizePolicy(sizePolicy1);

        gridLayout1->addWidget(checkBox, 11, 0, 1, 1);

        lengthBox = new QSpinBox(NewPotDlg);
        lengthBox->setObjectName("lengthBox");
        lengthBox->setMaximumSize(QSize(150, 32767));
        lengthBox->setMaximum(999);

        gridLayout1->addWidget(lengthBox, 3, 1, 1, 1);

        textLabel9 = new QLabel(NewPotDlg);
        textLabel9->setObjectName("textLabel9");
        sizePolicy.setHeightForWidth(textLabel9->sizePolicy().hasHeightForWidth());
        textLabel9->setSizePolicy(sizePolicy);

        gridLayout1->addWidget(textLabel9, 10, 0, 1, 1);

        widthBox = new QSpinBox(NewPotDlg);
        widthBox->setObjectName("widthBox");
        widthBox->setMaximumSize(QSize(150, 32767));
        widthBox->setMaximum(999);

        gridLayout1->addWidget(widthBox, 4, 1, 1, 1);

        textLabel7 = new QLabel(NewPotDlg);
        textLabel7->setObjectName("textLabel7");
        sizePolicy.setHeightForWidth(textLabel7->sizePolicy().hasHeightForWidth());
        textLabel7->setSizePolicy(sizePolicy);

        gridLayout1->addWidget(textLabel7, 8, 0, 1, 1);

        colorEdit = new QLineEdit(NewPotDlg);
        colorEdit->setObjectName("colorEdit");
        colorEdit->setMaximumSize(QSize(150, 32767));

        gridLayout1->addWidget(colorEdit, 8, 1, 1, 1);

        textLabel10 = new QLabel(NewPotDlg);
        textLabel10->setObjectName("textLabel10");
        sizePolicy.setHeightForWidth(textLabel10->sizePolicy().hasHeightForWidth());
        textLabel10->setSizePolicy(sizePolicy);

        gridLayout1->addWidget(textLabel10, 1, 0, 1, 1);

        potterEdit = new QLineEdit(NewPotDlg);
        potterEdit->setObjectName("potterEdit");
        potterEdit->setMaximumSize(QSize(150, 32767));

        gridLayout1->addWidget(potterEdit, 2, 1, 1, 1);

        textLabel_ = new QLabel(NewPotDlg);
        textLabel_->setObjectName("textLabel_");
        sizePolicy.setHeightForWidth(textLabel_->sizePolicy().hasHeightForWidth());
        textLabel_->setSizePolicy(sizePolicy);

        gridLayout1->addWidget(textLabel_, 6, 0, 1, 1);

        shapeBox = new QComboBox(NewPotDlg);
        shapeBox->setObjectName("shapeBox");
        QSizePolicy sizePolicy2(QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(shapeBox->sizePolicy().hasHeightForWidth());
        shapeBox->setSizePolicy(sizePolicy2);
        shapeBox->setMaximumSize(QSize(150, 32767));

        gridLayout1->addWidget(shapeBox, 7, 1, 1, 1);


        gridLayout->addLayout(gridLayout1, 0, 0, 1, 1);

        QWidget::setTabOrder(nameEdit, originEdit);
        QWidget::setTabOrder(originEdit, potterEdit);
        QWidget::setTabOrder(potterEdit, lengthBox);
        QWidget::setTabOrder(lengthBox, widthBox);
        QWidget::setTabOrder(widthBox, depthBox);
        QWidget::setTabOrder(depthBox, volumeBox);
        QWidget::setTabOrder(volumeBox, shapeBox);
        QWidget::setTabOrder(shapeBox, colorEdit);
        QWidget::setTabOrder(colorEdit, priceBox);
        QWidget::setTabOrder(priceBox, dateEdit);
        QWidget::setTabOrder(dateEdit, checkBox);
        QWidget::setTabOrder(checkBox, textEdit);
        QWidget::setTabOrder(textEdit, buttonCancel);
        QWidget::setTabOrder(buttonCancel, buttonOk);

        retranslateUi(NewPotDlg);

        buttonOk->setDefault(true);


        QMetaObject::connectSlotsByName(NewPotDlg);
    } // setupUi

    void retranslateUi(QDialog *NewPotDlg)
    {
        NewPotDlg->setWindowTitle(QCoreApplication::translate("NewPotDlg", "Add or Edit pot", nullptr));
        textLabel12->setText(QCoreApplication::translate("NewPotDlg", "Notes : ", nullptr));
        buttonCancel->setText(QCoreApplication::translate("NewPotDlg", "&Cancel", nullptr));
        buttonOk->setText(QCoreApplication::translate("NewPotDlg", "&Accept", nullptr));
        textLabel8->setText(QCoreApplication::translate("NewPotDlg", "Price : ", nullptr));
        nameEdit->setText(QString());
        textLabel1->setText(QCoreApplication::translate("NewPotDlg", "Name : ", nullptr));
        textLabel6->setText(QCoreApplication::translate("NewPotDlg", "Shape : ", nullptr));
        textLabel3->setText(QCoreApplication::translate("NewPotDlg", "Width : ", nullptr));
        textLabel4->setText(QCoreApplication::translate("NewPotDlg", "Depth : ", nullptr));
        textLabel2->setText(QCoreApplication::translate("NewPotDlg", "Length : ", nullptr));
        textLabel11->setText(QCoreApplication::translate("NewPotDlg", "Potter : ", nullptr));
        checkBox->setText(QCoreApplication::translate("NewPotDlg", "glazed", nullptr));
        textLabel9->setText(QCoreApplication::translate("NewPotDlg", "Date : ", nullptr));
        textLabel7->setText(QCoreApplication::translate("NewPotDlg", "Color : ", nullptr));
        textLabel10->setText(QCoreApplication::translate("NewPotDlg", "Origin : ", nullptr));
        textLabel_->setText(QCoreApplication::translate("NewPotDlg", "Volume : ", nullptr));
    } // retranslateUi

};

namespace Ui {
    class NewPotDlg: public Ui_NewPotDlg {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_NEWPOTDLG_H
