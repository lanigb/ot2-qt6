/********************************************************************************
** Form generated from reading UI file 'linenavwidget.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LINENAVWIDGET_H
#define UI_LINENAVWIDGET_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_LineNavWidget
{
public:
    QWidget *layoutWidget;
    QHBoxLayout *hboxLayout;
    QLabel *label_5;
    QComboBox *whatBox;
    QComboBox *sortBox;
    QLabel *label_2_2;
    QSpinBox *rangeBox;
    QLabel *label_3;
    QSpinBox *startBox;
    QHBoxLayout *hboxLayout1;
    QToolButton *startButton;
    QToolButton *backButton;
    QToolButton *nextButton;
    QToolButton *endButton;
    QLabel *label_4;
    QToolButton *orderButton;

    void setupUi(QWidget *LineNavWidget)
    {
        if (LineNavWidget->objectName().isEmpty())
            LineNavWidget->setObjectName("LineNavWidget");
        LineNavWidget->resize(823, 72);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(LineNavWidget->sizePolicy().hasHeightForWidth());
        LineNavWidget->setSizePolicy(sizePolicy);
        LineNavWidget->setMinimumSize(QSize(16, 16));
        layoutWidget = new QWidget(LineNavWidget);
        layoutWidget->setObjectName("layoutWidget");
        layoutWidget->setGeometry(QRect(13, 20, 782, 28));
        hboxLayout = new QHBoxLayout(layoutWidget);
#ifndef Q_OS_MAC
        hboxLayout->setSpacing(6);
#endif
        hboxLayout->setContentsMargins(0, 0, 0, 0);
        hboxLayout->setObjectName("hboxLayout");
        hboxLayout->setContentsMargins(0, 0, 0, 0);
        label_5 = new QLabel(layoutWidget);
        label_5->setObjectName("label_5");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::MinimumExpanding, QSizePolicy::Policy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(label_5->sizePolicy().hasHeightForWidth());
        label_5->setSizePolicy(sizePolicy1);

        hboxLayout->addWidget(label_5);

        whatBox = new QComboBox(layoutWidget);
        whatBox->setObjectName("whatBox");
        QSizePolicy sizePolicy2(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Fixed);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(whatBox->sizePolicy().hasHeightForWidth());
        whatBox->setSizePolicy(sizePolicy2);
        whatBox->setMinimumSize(QSize(90, 22));

        hboxLayout->addWidget(whatBox);

        sortBox = new QComboBox(layoutWidget);
        sortBox->setObjectName("sortBox");
        sizePolicy1.setHeightForWidth(sortBox->sizePolicy().hasHeightForWidth());
        sortBox->setSizePolicy(sizePolicy1);
        sortBox->setMinimumSize(QSize(90, 22));

        hboxLayout->addWidget(sortBox);

        label_2_2 = new QLabel(layoutWidget);
        label_2_2->setObjectName("label_2_2");
        sizePolicy1.setHeightForWidth(label_2_2->sizePolicy().hasHeightForWidth());
        label_2_2->setSizePolicy(sizePolicy1);
        label_2_2->setMinimumSize(QSize(70, 22));

        hboxLayout->addWidget(label_2_2);

        rangeBox = new QSpinBox(layoutWidget);
        rangeBox->setObjectName("rangeBox");
        sizePolicy1.setHeightForWidth(rangeBox->sizePolicy().hasHeightForWidth());
        rangeBox->setSizePolicy(sizePolicy1);
        rangeBox->setMinimumSize(QSize(25, 25));
        rangeBox->setValue(10);

        hboxLayout->addWidget(rangeBox);

        label_3 = new QLabel(layoutWidget);
        label_3->setObjectName("label_3");
        sizePolicy1.setHeightForWidth(label_3->sizePolicy().hasHeightForWidth());
        label_3->setSizePolicy(sizePolicy1);
        label_3->setMinimumSize(QSize(70, 22));

        hboxLayout->addWidget(label_3);

        startBox = new QSpinBox(layoutWidget);
        startBox->setObjectName("startBox");
        sizePolicy1.setHeightForWidth(startBox->sizePolicy().hasHeightForWidth());
        startBox->setSizePolicy(sizePolicy1);
        startBox->setMinimumSize(QSize(25, 25));
        startBox->setMaximum(9999);

        hboxLayout->addWidget(startBox);

        hboxLayout1 = new QHBoxLayout();
#ifndef Q_OS_MAC
        hboxLayout1->setSpacing(6);
#endif
        hboxLayout1->setContentsMargins(1, 1, 1, 1);
        hboxLayout1->setObjectName("hboxLayout1");
        startButton = new QToolButton(layoutWidget);
        startButton->setObjectName("startButton");
        sizePolicy.setHeightForWidth(startButton->sizePolicy().hasHeightForWidth());
        startButton->setSizePolicy(sizePolicy);
        startButton->setMinimumSize(QSize(22, 22));
        const QIcon icon = QIcon(QString::fromUtf8(":/nav_start.png"));
        startButton->setIcon(icon);

        hboxLayout1->addWidget(startButton);

        backButton = new QToolButton(layoutWidget);
        backButton->setObjectName("backButton");
        sizePolicy.setHeightForWidth(backButton->sizePolicy().hasHeightForWidth());
        backButton->setSizePolicy(sizePolicy);
        backButton->setMinimumSize(QSize(22, 22));
        const QIcon icon1 = QIcon(QString::fromUtf8(":/nav_back.png"));
        backButton->setIcon(icon1);

        hboxLayout1->addWidget(backButton);

        nextButton = new QToolButton(layoutWidget);
        nextButton->setObjectName("nextButton");
        sizePolicy.setHeightForWidth(nextButton->sizePolicy().hasHeightForWidth());
        nextButton->setSizePolicy(sizePolicy);
        nextButton->setMinimumSize(QSize(22, 22));
        const QIcon icon2 = QIcon(QString::fromUtf8(":/nav_forward.png"));
        nextButton->setIcon(icon2);

        hboxLayout1->addWidget(nextButton);

        endButton = new QToolButton(layoutWidget);
        endButton->setObjectName("endButton");
        sizePolicy.setHeightForWidth(endButton->sizePolicy().hasHeightForWidth());
        endButton->setSizePolicy(sizePolicy);
        endButton->setMinimumSize(QSize(22, 22));
        const QIcon icon3 = QIcon(QString::fromUtf8(":/nav_end.png"));
        endButton->setIcon(icon3);

        hboxLayout1->addWidget(endButton);


        hboxLayout->addLayout(hboxLayout1);

        label_4 = new QLabel(layoutWidget);
        label_4->setObjectName("label_4");
        sizePolicy1.setHeightForWidth(label_4->sizePolicy().hasHeightForWidth());
        label_4->setSizePolicy(sizePolicy1);
        label_4->setMinimumSize(QSize(70, 22));

        hboxLayout->addWidget(label_4);

        orderButton = new QToolButton(layoutWidget);
        orderButton->setObjectName("orderButton");
        sizePolicy1.setHeightForWidth(orderButton->sizePolicy().hasHeightForWidth());
        orderButton->setSizePolicy(sizePolicy1);
        orderButton->setMinimumSize(QSize(22, 22));

        hboxLayout->addWidget(orderButton);


        retranslateUi(LineNavWidget);

        QMetaObject::connectSlotsByName(LineNavWidget);
    } // setupUi

    void retranslateUi(QWidget *LineNavWidget)
    {
        LineNavWidget->setWindowTitle(QCoreApplication::translate("LineNavWidget", "Form", nullptr));
        label_5->setText(QCoreApplication::translate("LineNavWidget", "See", nullptr));
        label_2_2->setText(QCoreApplication::translate("LineNavWidget", "show", nullptr));
        label_3->setText(QCoreApplication::translate("LineNavWidget", "from", nullptr));
        startButton->setText(QCoreApplication::translate("LineNavWidget", "...", nullptr));
        backButton->setText(QCoreApplication::translate("LineNavWidget", "...", nullptr));
        nextButton->setText(QCoreApplication::translate("LineNavWidget", "...", nullptr));
        endButton->setText(QCoreApplication::translate("LineNavWidget", "...", nullptr));
        label_4->setText(QCoreApplication::translate("LineNavWidget", "order ", nullptr));
        orderButton->setText(QCoreApplication::translate("LineNavWidget", "...", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LineNavWidget: public Ui_LineNavWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LINENAVWIDGET_H
