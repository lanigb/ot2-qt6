/********************************************************************************
** Form generated from reading UI file 'navwidget.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_NAVWIDGET_H
#define UI_NAVWIDGET_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_NavWidget
{
public:
    QWidget *layoutWidget;
    QGridLayout *gridLayout;
    QSpinBox *rangeBox;
    QLabel *label_3;
    QLabel *label_4;
    QLabel *label_5;
    QToolButton *orderButton;
    QLabel *label_2_2;
    QSpinBox *startBox;
    QComboBox *sortBox;
    QComboBox *whatBox;
    QHBoxLayout *hboxLayout;
    QToolButton *startButton;
    QToolButton *backButton;
    QToolButton *nextButton;
    QToolButton *endButton;
    QLabel *label_2;

    void setupUi(QWidget *NavWidget)
    {
        if (NavWidget->objectName().isEmpty())
            NavWidget->setObjectName("NavWidget");
        NavWidget->resize(400, 300);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(NavWidget->sizePolicy().hasHeightForWidth());
        NavWidget->setSizePolicy(sizePolicy);
        NavWidget->setMinimumSize(QSize(16, 16));
        layoutWidget = new QWidget(NavWidget);
        layoutWidget->setObjectName("layoutWidget");
        layoutWidget->setGeometry(QRect(11, 21, 268, 126));
        gridLayout = new QGridLayout(layoutWidget);
#ifndef Q_OS_MAC
        gridLayout->setSpacing(6);
#endif
        gridLayout->setContentsMargins(1, 1, 1, 1);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setContentsMargins(0, 0, 0, 0);
        rangeBox = new QSpinBox(layoutWidget);
        rangeBox->setObjectName("rangeBox");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::MinimumExpanding, QSizePolicy::Policy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(rangeBox->sizePolicy().hasHeightForWidth());
        rangeBox->setSizePolicy(sizePolicy1);
        rangeBox->setMinimumSize(QSize(25, 25));
        rangeBox->setMaximum(999);
        rangeBox->setValue(10);

        gridLayout->addWidget(rangeBox, 2, 1, 1, 1);

        label_3 = new QLabel(layoutWidget);
        label_3->setObjectName("label_3");
        sizePolicy1.setHeightForWidth(label_3->sizePolicy().hasHeightForWidth());
        label_3->setSizePolicy(sizePolicy1);
        label_3->setMinimumSize(QSize(70, 22));

        gridLayout->addWidget(label_3, 2, 2, 1, 1);

        label_4 = new QLabel(layoutWidget);
        label_4->setObjectName("label_4");
        sizePolicy1.setHeightForWidth(label_4->sizePolicy().hasHeightForWidth());
        label_4->setSizePolicy(sizePolicy1);
        label_4->setMinimumSize(QSize(70, 22));

        gridLayout->addWidget(label_4, 3, 2, 1, 1);

        label_5 = new QLabel(layoutWidget);
        label_5->setObjectName("label_5");
        sizePolicy1.setHeightForWidth(label_5->sizePolicy().hasHeightForWidth());
        label_5->setSizePolicy(sizePolicy1);

        gridLayout->addWidget(label_5, 0, 0, 1, 1);

        orderButton = new QToolButton(layoutWidget);
        orderButton->setObjectName("orderButton");
        sizePolicy1.setHeightForWidth(orderButton->sizePolicy().hasHeightForWidth());
        orderButton->setSizePolicy(sizePolicy1);
        orderButton->setMinimumSize(QSize(22, 22));

        gridLayout->addWidget(orderButton, 3, 3, 1, 1);

        label_2_2 = new QLabel(layoutWidget);
        label_2_2->setObjectName("label_2_2");
        sizePolicy1.setHeightForWidth(label_2_2->sizePolicy().hasHeightForWidth());
        label_2_2->setSizePolicy(sizePolicy1);
        label_2_2->setMinimumSize(QSize(70, 22));

        gridLayout->addWidget(label_2_2, 2, 0, 1, 1);

        startBox = new QSpinBox(layoutWidget);
        startBox->setObjectName("startBox");
        sizePolicy1.setHeightForWidth(startBox->sizePolicy().hasHeightForWidth());
        startBox->setSizePolicy(sizePolicy1);
        startBox->setMinimumSize(QSize(25, 25));
        startBox->setMaximum(9999);

        gridLayout->addWidget(startBox, 2, 3, 1, 1);

        sortBox = new QComboBox(layoutWidget);
        sortBox->setObjectName("sortBox");
        sizePolicy1.setHeightForWidth(sortBox->sizePolicy().hasHeightForWidth());
        sortBox->setSizePolicy(sizePolicy1);
        sortBox->setMinimumSize(QSize(90, 22));

        gridLayout->addWidget(sortBox, 1, 2, 1, 2);

        whatBox = new QComboBox(layoutWidget);
        whatBox->setObjectName("whatBox");
        QSizePolicy sizePolicy2(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Fixed);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(whatBox->sizePolicy().hasHeightForWidth());
        whatBox->setSizePolicy(sizePolicy2);
        whatBox->setMinimumSize(QSize(90, 22));

        gridLayout->addWidget(whatBox, 0, 2, 1, 2);

        hboxLayout = new QHBoxLayout();
#ifndef Q_OS_MAC
        hboxLayout->setSpacing(6);
#endif
        hboxLayout->setContentsMargins(1, 1, 1, 1);
        hboxLayout->setObjectName("hboxLayout");
        startButton = new QToolButton(layoutWidget);
        startButton->setObjectName("startButton");
        QSizePolicy sizePolicy3(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Fixed);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(startButton->sizePolicy().hasHeightForWidth());
        startButton->setSizePolicy(sizePolicy3);
        startButton->setMinimumSize(QSize(22, 22));
        const QIcon icon = QIcon(QString::fromUtf8(":/nav_start.png"));
        startButton->setIcon(icon);

        hboxLayout->addWidget(startButton);

        backButton = new QToolButton(layoutWidget);
        backButton->setObjectName("backButton");
        sizePolicy3.setHeightForWidth(backButton->sizePolicy().hasHeightForWidth());
        backButton->setSizePolicy(sizePolicy3);
        backButton->setMinimumSize(QSize(22, 22));
        const QIcon icon1 = QIcon(QString::fromUtf8(":/nav_back.png"));
        backButton->setIcon(icon1);

        hboxLayout->addWidget(backButton);

        nextButton = new QToolButton(layoutWidget);
        nextButton->setObjectName("nextButton");
        sizePolicy3.setHeightForWidth(nextButton->sizePolicy().hasHeightForWidth());
        nextButton->setSizePolicy(sizePolicy3);
        nextButton->setMinimumSize(QSize(22, 22));
        const QIcon icon2 = QIcon(QString::fromUtf8(":/nav_forward.png"));
        nextButton->setIcon(icon2);

        hboxLayout->addWidget(nextButton);

        endButton = new QToolButton(layoutWidget);
        endButton->setObjectName("endButton");
        sizePolicy3.setHeightForWidth(endButton->sizePolicy().hasHeightForWidth());
        endButton->setSizePolicy(sizePolicy3);
        endButton->setMinimumSize(QSize(22, 22));
        const QIcon icon3 = QIcon(QString::fromUtf8(":/nav_end.png"));
        endButton->setIcon(icon3);

        hboxLayout->addWidget(endButton);


        gridLayout->addLayout(hboxLayout, 3, 0, 1, 2);

        label_2 = new QLabel(layoutWidget);
        label_2->setObjectName("label_2");
        sizePolicy1.setHeightForWidth(label_2->sizePolicy().hasHeightForWidth());
        label_2->setSizePolicy(sizePolicy1);
        label_2->setMinimumSize(QSize(70, 22));

        gridLayout->addWidget(label_2, 1, 0, 1, 2);


        retranslateUi(NavWidget);

        QMetaObject::connectSlotsByName(NavWidget);
    } // setupUi

    void retranslateUi(QWidget *NavWidget)
    {
        NavWidget->setWindowTitle(QCoreApplication::translate("NavWidget", "Form", nullptr));
        label_3->setText(QCoreApplication::translate("NavWidget", "from", nullptr));
        label_4->setText(QCoreApplication::translate("NavWidget", "order ", nullptr));
        label_5->setText(QCoreApplication::translate("NavWidget", "See", nullptr));
        orderButton->setText(QCoreApplication::translate("NavWidget", "...", nullptr));
        label_2_2->setText(QCoreApplication::translate("NavWidget", "show", nullptr));
        startButton->setText(QCoreApplication::translate("NavWidget", "...", nullptr));
        backButton->setText(QCoreApplication::translate("NavWidget", "...", nullptr));
        nextButton->setText(QCoreApplication::translate("NavWidget", "...", nullptr));
        endButton->setText(QCoreApplication::translate("NavWidget", "...", nullptr));
        label_2->setText(QCoreApplication::translate("NavWidget", "sort by ", nullptr));
    } // retranslateUi

};

namespace Ui {
    class NavWidget: public Ui_NavWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_NAVWIDGET_H
