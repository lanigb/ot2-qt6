/********************************************************************************
** Form generated from reading UI file 'dbprefpane.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DBPREFPANE_H
#define UI_DBPREFPANE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_dbPrefPane
{
public:
    QWidget *layoutWidget;
    QVBoxLayout *vboxLayout;
    QGroupBox *sqliteGroupBox;
    QWidget *widget;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *filePath;
    QPushButton *fileButton;
    QGroupBox *mySqlGroupBox;
    QHBoxLayout *hboxLayout;
    QVBoxLayout *vboxLayout1;
    QHBoxLayout *hboxLayout1;
    QLabel *label_4;
    QLineEdit *hostEdit;
    QHBoxLayout *hboxLayout2;
    QLabel *label_5;
    QLineEdit *userEdit;
    QHBoxLayout *hboxLayout3;
    QLabel *label_6;
    QLineEdit *dbEdit;
    QHBoxLayout *hboxLayout4;
    QLabel *label_7;
    QLineEdit *passEdit;

    void setupUi(QWidget *dbPrefPane)
    {
        if (dbPrefPane->objectName().isEmpty())
            dbPrefPane->setObjectName("dbPrefPane");
        dbPrefPane->resize(663, 357);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(dbPrefPane->sizePolicy().hasHeightForWidth());
        dbPrefPane->setSizePolicy(sizePolicy);
        layoutWidget = new QWidget(dbPrefPane);
        layoutWidget->setObjectName("layoutWidget");
        layoutWidget->setGeometry(QRect(20, 30, 571, 333));
        vboxLayout = new QVBoxLayout(layoutWidget);
        vboxLayout->setContentsMargins(5, 5, 5, 5);
        vboxLayout->setObjectName("vboxLayout");
        vboxLayout->setContentsMargins(0, 0, 0, 0);
        sqliteGroupBox = new QGroupBox(layoutWidget);
        sqliteGroupBox->setObjectName("sqliteGroupBox");
        sqliteGroupBox->setMinimumSize(QSize(387, 68));
        sqliteGroupBox->setMaximumSize(QSize(600, 16777215));
        sqliteGroupBox->setCheckable(true);
        sqliteGroupBox->setChecked(true);
        widget = new QWidget(sqliteGroupBox);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(19, 36, 531, 37));
        horizontalLayout = new QHBoxLayout(widget);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(widget);
        label->setObjectName("label");
        label->setMinimumSize(QSize(45, 25));

        horizontalLayout->addWidget(label);

        filePath = new QLineEdit(widget);
        filePath->setObjectName("filePath");
        filePath->setMinimumSize(QSize(200, 25));

        horizontalLayout->addWidget(filePath);

        fileButton = new QPushButton(widget);
        fileButton->setObjectName("fileButton");
        fileButton->setMinimumSize(QSize(45, 25));

        horizontalLayout->addWidget(fileButton);


        vboxLayout->addWidget(sqliteGroupBox);

        mySqlGroupBox = new QGroupBox(layoutWidget);
        mySqlGroupBox->setObjectName("mySqlGroupBox");
        mySqlGroupBox->setEnabled(true);
        mySqlGroupBox->setMinimumSize(QSize(0, 0));
        mySqlGroupBox->setMaximumSize(QSize(600, 16777215));
        mySqlGroupBox->setCheckable(true);
        mySqlGroupBox->setChecked(false);
        hboxLayout = new QHBoxLayout(mySqlGroupBox);
        hboxLayout->setObjectName("hboxLayout");
        vboxLayout1 = new QVBoxLayout();
        vboxLayout1->setContentsMargins(5, 5, 5, 5);
        vboxLayout1->setObjectName("vboxLayout1");
        hboxLayout1 = new QHBoxLayout();
        hboxLayout1->setContentsMargins(5, 5, 5, 5);
        hboxLayout1->setObjectName("hboxLayout1");
        label_4 = new QLabel(mySqlGroupBox);
        label_4->setObjectName("label_4");

        hboxLayout1->addWidget(label_4);

        hostEdit = new QLineEdit(mySqlGroupBox);
        hostEdit->setObjectName("hostEdit");

        hboxLayout1->addWidget(hostEdit);


        vboxLayout1->addLayout(hboxLayout1);

        hboxLayout2 = new QHBoxLayout();
        hboxLayout2->setContentsMargins(5, 5, 5, 5);
        hboxLayout2->setObjectName("hboxLayout2");
        label_5 = new QLabel(mySqlGroupBox);
        label_5->setObjectName("label_5");

        hboxLayout2->addWidget(label_5);

        userEdit = new QLineEdit(mySqlGroupBox);
        userEdit->setObjectName("userEdit");

        hboxLayout2->addWidget(userEdit);


        vboxLayout1->addLayout(hboxLayout2);

        hboxLayout3 = new QHBoxLayout();
        hboxLayout3->setContentsMargins(5, 5, 5, 5);
        hboxLayout3->setObjectName("hboxLayout3");
        label_6 = new QLabel(mySqlGroupBox);
        label_6->setObjectName("label_6");
        label_6->setScaledContents(false);
        label_6->setWordWrap(true);

        hboxLayout3->addWidget(label_6);

        dbEdit = new QLineEdit(mySqlGroupBox);
        dbEdit->setObjectName("dbEdit");

        hboxLayout3->addWidget(dbEdit);


        vboxLayout1->addLayout(hboxLayout3);

        hboxLayout4 = new QHBoxLayout();
        hboxLayout4->setContentsMargins(5, 5, 5, 5);
        hboxLayout4->setObjectName("hboxLayout4");
        label_7 = new QLabel(mySqlGroupBox);
        label_7->setObjectName("label_7");
        label_7->setWordWrap(true);

        hboxLayout4->addWidget(label_7);

        passEdit = new QLineEdit(mySqlGroupBox);
        passEdit->setObjectName("passEdit");

        hboxLayout4->addWidget(passEdit);


        vboxLayout1->addLayout(hboxLayout4);


        hboxLayout->addLayout(vboxLayout1);


        vboxLayout->addWidget(mySqlGroupBox);


        retranslateUi(dbPrefPane);

        QMetaObject::connectSlotsByName(dbPrefPane);
    } // setupUi

    void retranslateUi(QWidget *dbPrefPane)
    {
        dbPrefPane->setWindowTitle(QCoreApplication::translate("dbPrefPane", "Database settings", nullptr));
        sqliteGroupBox->setTitle(QCoreApplication::translate("dbPrefPane", "Store data in file (recommended)", nullptr));
        label->setText(QCoreApplication::translate("dbPrefPane", "File Path : ", nullptr));
        fileButton->setText(QCoreApplication::translate("dbPrefPane", "Choose", nullptr));
        mySqlGroupBox->setTitle(QCoreApplication::translate("dbPrefPane", "Use mySql server (for experienced users)", nullptr));
        label_4->setText(QCoreApplication::translate("dbPrefPane", "Host : ", nullptr));
        label_5->setText(QCoreApplication::translate("dbPrefPane", "User : ", nullptr));
        label_6->setText(QCoreApplication::translate("dbPrefPane", "Database : ", nullptr));
        label_7->setText(QCoreApplication::translate("dbPrefPane", "Password : ", nullptr));
    } // retranslateUi

};

namespace Ui {
    class dbPrefPane: public Ui_dbPrefPane {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DBPREFPANE_H
