/********************************************************************************
** Form generated from reading UI file 'eventnavwidget.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_EVENTNAVWIDGET_H
#define UI_EVENTNAVWIDGET_H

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

class Ui_EventNavWidget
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
    QLabel *label;
    QComboBox *kindBox;

    void setupUi(QWidget *EventNavWidget)
    {
        if (EventNavWidget->objectName().isEmpty())
            EventNavWidget->setObjectName("EventNavWidget");
        EventNavWidget->resize(400, 300);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(EventNavWidget->sizePolicy().hasHeightForWidth());
        EventNavWidget->setSizePolicy(sizePolicy);
        EventNavWidget->setMinimumSize(QSize(16, 16));
        layoutWidget = new QWidget(EventNavWidget);
        layoutWidget->setObjectName("layoutWidget");
        layoutWidget->setGeometry(QRect(11, 21, 268, 141));
        gridLayout = new QGridLayout(layoutWidget);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setHorizontalSpacing(6);
        gridLayout->setVerticalSpacing(6);
        gridLayout->setContentsMargins(1, 1, 1, 1);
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

        gridLayout->addWidget(rangeBox, 3, 1, 1, 1);

        label_3 = new QLabel(layoutWidget);
        label_3->setObjectName("label_3");
        sizePolicy1.setHeightForWidth(label_3->sizePolicy().hasHeightForWidth());
        label_3->setSizePolicy(sizePolicy1);
        label_3->setMinimumSize(QSize(70, 22));

        gridLayout->addWidget(label_3, 3, 2, 1, 1);

        label_4 = new QLabel(layoutWidget);
        label_4->setObjectName("label_4");
        sizePolicy1.setHeightForWidth(label_4->sizePolicy().hasHeightForWidth());
        label_4->setSizePolicy(sizePolicy1);
        label_4->setMinimumSize(QSize(70, 22));

        gridLayout->addWidget(label_4, 4, 2, 1, 1);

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

        gridLayout->addWidget(orderButton, 4, 3, 1, 1);

        label_2_2 = new QLabel(layoutWidget);
        label_2_2->setObjectName("label_2_2");
        sizePolicy1.setHeightForWidth(label_2_2->sizePolicy().hasHeightForWidth());
        label_2_2->setSizePolicy(sizePolicy1);
        label_2_2->setMinimumSize(QSize(70, 22));

        gridLayout->addWidget(label_2_2, 3, 0, 1, 1);

        startBox = new QSpinBox(layoutWidget);
        startBox->setObjectName("startBox");
        sizePolicy1.setHeightForWidth(startBox->sizePolicy().hasHeightForWidth());
        startBox->setSizePolicy(sizePolicy1);
        startBox->setMinimumSize(QSize(25, 25));
        startBox->setMaximum(9999);

        gridLayout->addWidget(startBox, 3, 3, 1, 1);

        sortBox = new QComboBox(layoutWidget);
        sortBox->setObjectName("sortBox");
        sizePolicy1.setHeightForWidth(sortBox->sizePolicy().hasHeightForWidth());
        sortBox->setSizePolicy(sizePolicy1);
        sortBox->setMinimumSize(QSize(90, 22));

        gridLayout->addWidget(sortBox, 2, 2, 1, 2);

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
        hboxLayout->setSpacing(6);
        hboxLayout->setObjectName("hboxLayout");
        hboxLayout->setContentsMargins(1, 1, 1, 1);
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


        gridLayout->addLayout(hboxLayout, 4, 0, 1, 2);

        label_2 = new QLabel(layoutWidget);
        label_2->setObjectName("label_2");
        sizePolicy1.setHeightForWidth(label_2->sizePolicy().hasHeightForWidth());
        label_2->setSizePolicy(sizePolicy1);
        label_2->setMinimumSize(QSize(70, 22));

        gridLayout->addWidget(label_2, 2, 0, 1, 2);

        label = new QLabel(layoutWidget);
        label->setObjectName("label");

        gridLayout->addWidget(label, 1, 0, 1, 1);

        kindBox = new QComboBox(layoutWidget);
        kindBox->setObjectName("kindBox");

        gridLayout->addWidget(kindBox, 1, 2, 1, 2);


        retranslateUi(EventNavWidget);

        QMetaObject::connectSlotsByName(EventNavWidget);
    } // setupUi

    void retranslateUi(QWidget *EventNavWidget)
    {
        EventNavWidget->setWindowTitle(QCoreApplication::translate("EventNavWidget", "Form", nullptr));
        label_3->setText(QCoreApplication::translate("EventNavWidget", "from", nullptr));
        label_4->setText(QCoreApplication::translate("EventNavWidget", "order ", nullptr));
        label_5->setText(QCoreApplication::translate("EventNavWidget", "See", nullptr));
        orderButton->setText(QCoreApplication::translate("EventNavWidget", "...", nullptr));
        label_2_2->setText(QCoreApplication::translate("EventNavWidget", "show", nullptr));
        startButton->setText(QCoreApplication::translate("EventNavWidget", "...", nullptr));
        backButton->setText(QCoreApplication::translate("EventNavWidget", "...", nullptr));
        nextButton->setText(QCoreApplication::translate("EventNavWidget", "...", nullptr));
        endButton->setText(QCoreApplication::translate("EventNavWidget", "...", nullptr));
        label_2->setText(QCoreApplication::translate("EventNavWidget", "sort by ", nullptr));
        label->setText(QCoreApplication::translate("EventNavWidget", "of type", nullptr));
    } // retranslateUi

};

namespace Ui {
    class EventNavWidget: public Ui_EventNavWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_EVENTNAVWIDGET_H
