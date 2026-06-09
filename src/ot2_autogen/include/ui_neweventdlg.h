/********************************************************************************
** Form generated from reading UI file 'neweventdlg.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_NEWEVENTDLG_H
#define UI_NEWEVENTDLG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_newEventDlg
{
public:
    QWidget *widget;
    QWidget *widget_2;
    QWidget *widget_4;
    QWidget *widget_6;
    QWidget *widget_5;
    QWidget *layoutWidget;
    QVBoxLayout *vboxLayout;
    QGridLayout *gridLayout;
    QVBoxLayout *vboxLayout1;
    QHBoxLayout *hboxLayout;
    QLabel *textLabel3;
    QDateEdit *plannedEdit;
    QGroupBox *doneCheckBox;
    QVBoxLayout *vboxLayout2;
    QWidget *layoutWidget_2;
    QHBoxLayout *hboxLayout1;
    QLabel *label;
    QDateEdit *doneEdit;
    QHBoxLayout *hboxLayout2;
    QLabel *textLabel1;
    QComboBox *eventType;
    QGridLayout *gridLayout1;
    QListWidget *treeListBox;
    QLabel *textLabel4;
    QLabel *textLabel2;
    QTextEdit *noteEdit;
    QHBoxLayout *hboxLayout3;
    QLabel *textLabel5;
    QComboBox *potChoice;
    QHBoxLayout *hboxLayout4;
    QSpacerItem *spacerItem;
    QPushButton *buttonCancel;
    QPushButton *buttonOk;

    void setupUi(QDialog *newEventDlg)
    {
        if (newEventDlg->objectName().isEmpty())
            newEventDlg->setObjectName("newEventDlg");
        newEventDlg->resize(755, 402);
        newEventDlg->setSizeGripEnabled(true);
        widget = new QWidget(newEventDlg);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(463, 11, 242, 188));
        widget_2 = new QWidget(newEventDlg);
        widget_2->setObjectName("widget_2");
        widget_2->setGeometry(QRect(11, 11, 681, 351));
        widget_4 = new QWidget(newEventDlg);
        widget_4->setObjectName("widget_4");
        widget_4->setGeometry(QRect(524, 44, 178, 219));
        widget_6 = new QWidget(newEventDlg);
        widget_6->setObjectName("widget_6");
        widget_6->setGeometry(QRect(21, 84, 342, 220));
        widget_5 = new QWidget(newEventDlg);
        widget_5->setObjectName("widget_5");
        widget_5->setGeometry(QRect(20, 50, 681, 351));
        layoutWidget = new QWidget(newEventDlg);
        layoutWidget->setObjectName("layoutWidget");
        layoutWidget->setGeometry(QRect(21, 51, 563, 323));
        vboxLayout = new QVBoxLayout(layoutWidget);
        vboxLayout->setSpacing(6);
        vboxLayout->setContentsMargins(11, 11, 11, 11);
        vboxLayout->setObjectName("vboxLayout");
        vboxLayout->setContentsMargins(0, 0, 0, 0);
        gridLayout = new QGridLayout();
        gridLayout->setSpacing(6);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setHorizontalSpacing(6);
        gridLayout->setVerticalSpacing(6);
        gridLayout->setContentsMargins(0, 0, 0, 0);
        vboxLayout1 = new QVBoxLayout();
        vboxLayout1->setSpacing(6);
        vboxLayout1->setObjectName("vboxLayout1");
        vboxLayout1->setContentsMargins(0, 0, 0, 0);
        hboxLayout = new QHBoxLayout();
        hboxLayout->setSpacing(6);
        hboxLayout->setObjectName("hboxLayout");
        hboxLayout->setContentsMargins(0, 0, 0, 0);
        textLabel3 = new QLabel(layoutWidget);
        textLabel3->setObjectName("textLabel3");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(textLabel3->sizePolicy().hasHeightForWidth());
        textLabel3->setSizePolicy(sizePolicy);
        textLabel3->setMinimumSize(QSize(0, 25));

        hboxLayout->addWidget(textLabel3);

        plannedEdit = new QDateEdit(layoutWidget);
        plannedEdit->setObjectName("plannedEdit");
        plannedEdit->setMinimumSize(QSize(0, 25));

        hboxLayout->addWidget(plannedEdit);


        vboxLayout1->addLayout(hboxLayout);

        doneCheckBox = new QGroupBox(layoutWidget);
        doneCheckBox->setObjectName("doneCheckBox");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(doneCheckBox->sizePolicy().hasHeightForWidth());
        doneCheckBox->setSizePolicy(sizePolicy1);
        doneCheckBox->setMaximumSize(QSize(16777215, 75));
        doneCheckBox->setCheckable(true);
        doneCheckBox->setChecked(false);
        vboxLayout2 = new QVBoxLayout(doneCheckBox);
        vboxLayout2->setSpacing(6);
        vboxLayout2->setContentsMargins(11, 11, 11, 11);
        vboxLayout2->setObjectName("vboxLayout2");
        vboxLayout2->setContentsMargins(9, 9, 9, 9);
        layoutWidget_2 = new QWidget(doneCheckBox);
        layoutWidget_2->setObjectName("layoutWidget_2");

        vboxLayout2->addWidget(layoutWidget_2);

        hboxLayout1 = new QHBoxLayout();
        hboxLayout1->setSpacing(6);
        hboxLayout1->setObjectName("hboxLayout1");
        hboxLayout1->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(doneCheckBox);
        label->setObjectName("label");
        QSizePolicy sizePolicy2(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Fixed);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy2);
        label->setMinimumSize(QSize(0, 25));

        hboxLayout1->addWidget(label);

        doneEdit = new QDateEdit(doneCheckBox);
        doneEdit->setObjectName("doneEdit");
        doneEdit->setMinimumSize(QSize(75, 25));

        hboxLayout1->addWidget(doneEdit);


        vboxLayout2->addLayout(hboxLayout1);


        vboxLayout1->addWidget(doneCheckBox);


        gridLayout->addLayout(vboxLayout1, 1, 1, 1, 1);

        hboxLayout2 = new QHBoxLayout();
        hboxLayout2->setSpacing(6);
        hboxLayout2->setObjectName("hboxLayout2");
        hboxLayout2->setContentsMargins(0, 0, 0, 0);
        textLabel1 = new QLabel(layoutWidget);
        textLabel1->setObjectName("textLabel1");
        sizePolicy.setHeightForWidth(textLabel1->sizePolicy().hasHeightForWidth());
        textLabel1->setSizePolicy(sizePolicy);
        textLabel1->setMinimumSize(QSize(0, 25));

        hboxLayout2->addWidget(textLabel1);

        eventType = new QComboBox(layoutWidget);
        eventType->setObjectName("eventType");
        eventType->setMinimumSize(QSize(0, 25));

        hboxLayout2->addWidget(eventType);


        gridLayout->addLayout(hboxLayout2, 0, 0, 1, 1);

        gridLayout1 = new QGridLayout();
        gridLayout1->setSpacing(6);
        gridLayout1->setObjectName("gridLayout1");
        gridLayout1->setHorizontalSpacing(6);
        gridLayout1->setVerticalSpacing(6);
        gridLayout1->setContentsMargins(0, 0, 0, 0);
        treeListBox = new QListWidget(layoutWidget);
        treeListBox->setObjectName("treeListBox");

        gridLayout1->addWidget(treeListBox, 0, 1, 1, 1);

        textLabel4 = new QLabel(layoutWidget);
        textLabel4->setObjectName("textLabel4");
        sizePolicy.setHeightForWidth(textLabel4->sizePolicy().hasHeightForWidth());
        textLabel4->setSizePolicy(sizePolicy);

        gridLayout1->addWidget(textLabel4, 1, 0, 1, 1);

        textLabel2 = new QLabel(layoutWidget);
        textLabel2->setObjectName("textLabel2");
        sizePolicy.setHeightForWidth(textLabel2->sizePolicy().hasHeightForWidth());
        textLabel2->setSizePolicy(sizePolicy);
        textLabel2->setAlignment(Qt::AlignLeading);

        gridLayout1->addWidget(textLabel2, 0, 0, 1, 1);

        noteEdit = new QTextEdit(layoutWidget);
        noteEdit->setObjectName("noteEdit");
        QSizePolicy sizePolicy3(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Preferred);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(noteEdit->sizePolicy().hasHeightForWidth());
        noteEdit->setSizePolicy(sizePolicy3);
        noteEdit->setMinimumSize(QSize(5, 50));
        noteEdit->setAutoFormatting(QTextEdit::AutoNone);
        noteEdit->setAcceptRichText(false);

        gridLayout1->addWidget(noteEdit, 1, 1, 1, 1);


        gridLayout->addLayout(gridLayout1, 1, 0, 1, 1);

        hboxLayout3 = new QHBoxLayout();
        hboxLayout3->setSpacing(6);
        hboxLayout3->setObjectName("hboxLayout3");
        hboxLayout3->setContentsMargins(0, 0, 0, 0);
        textLabel5 = new QLabel(layoutWidget);
        textLabel5->setObjectName("textLabel5");
        sizePolicy.setHeightForWidth(textLabel5->sizePolicy().hasHeightForWidth());
        textLabel5->setSizePolicy(sizePolicy);

        hboxLayout3->addWidget(textLabel5);

        potChoice = new QComboBox(layoutWidget);
        potChoice->setObjectName("potChoice");

        hboxLayout3->addWidget(potChoice);


        gridLayout->addLayout(hboxLayout3, 0, 1, 1, 1);


        vboxLayout->addLayout(gridLayout);

        hboxLayout4 = new QHBoxLayout();
        hboxLayout4->setSpacing(6);
        hboxLayout4->setObjectName("hboxLayout4");
        hboxLayout4->setContentsMargins(0, 0, 0, 0);
        spacerItem = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        hboxLayout4->addItem(spacerItem);

        buttonCancel = new QPushButton(layoutWidget);
        buttonCancel->setObjectName("buttonCancel");
        buttonCancel->setAutoDefault(true);

        hboxLayout4->addWidget(buttonCancel);

        buttonOk = new QPushButton(layoutWidget);
        buttonOk->setObjectName("buttonOk");
        buttonOk->setEnabled(false);
        buttonOk->setAutoDefault(true);

        hboxLayout4->addWidget(buttonOk);


        vboxLayout->addLayout(hboxLayout4);


        retranslateUi(newEventDlg);
        QObject::connect(buttonCancel, &QPushButton::clicked, newEventDlg, qOverload<>(&QDialog::reject));
        QObject::connect(buttonOk, &QPushButton::clicked, newEventDlg, qOverload<>(&QDialog::accept));

        buttonOk->setDefault(true);


        QMetaObject::connectSlotsByName(newEventDlg);
    } // setupUi

    void retranslateUi(QDialog *newEventDlg)
    {
        newEventDlg->setWindowTitle(QCoreApplication::translate("newEventDlg", "Add or Edit Event", nullptr));
        textLabel3->setText(QCoreApplication::translate("newEventDlg", "Planned for : ", nullptr));
        doneCheckBox->setTitle(QCoreApplication::translate("newEventDlg", "Mark as done", nullptr));
        label->setText(QCoreApplication::translate("newEventDlg", "Done the : ", nullptr));
        textLabel1->setText(QCoreApplication::translate("newEventDlg", "Type of event : ", nullptr));
        textLabel4->setText(QCoreApplication::translate("newEventDlg", "Comment : ", nullptr));
        textLabel2->setText(QCoreApplication::translate("newEventDlg", "Applied to : ", nullptr));
        textLabel5->setText(QCoreApplication::translate("newEventDlg", "Potted in pot : ", nullptr));
        buttonCancel->setText(QCoreApplication::translate("newEventDlg", "&Cancel", nullptr));
#if QT_CONFIG(shortcut)
        buttonCancel->setShortcut(QString());
#endif // QT_CONFIG(shortcut)
        buttonOk->setText(QCoreApplication::translate("newEventDlg", "&Accept", nullptr));
#if QT_CONFIG(shortcut)
        buttonOk->setShortcut(QString());
#endif // QT_CONFIG(shortcut)
    } // retranslateUi

};

namespace Ui {
    class newEventDlg: public Ui_newEventDlg {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_NEWEVENTDLG_H
