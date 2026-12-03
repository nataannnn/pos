/********************************************************************************
** Form generated from reading UI file 'tictactoe.ui'
**
** Created by: Qt User Interface Compiler version 6.11.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TICTACTOE_H
#define UI_TICTACTOE_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_TicTacToe
{
public:
    QWidget *centralwidget;
    QComboBox *cb1;
    QComboBox *cb2;
    QLabel *label;
    QLabel *label_2;
    QPushButton *startb;
    QLabel *label_3;
    QWidget *layoutWidget;
    QGridLayout *gridLayout;
    QPushButton *b1;
    QPushButton *b2;
    QPushButton *b3;
    QPushButton *b4;
    QPushButton *b5;
    QPushButton *b6;
    QPushButton *b7;
    QPushButton *b8;
    QPushButton *b9;
    QMenuBar *menubar;
    QMenu *menuilovetoes;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *TicTacToe)
    {
        if (TicTacToe->objectName().isEmpty())
            TicTacToe->setObjectName("TicTacToe");
        TicTacToe->resize(800, 600);
        centralwidget = new QWidget(TicTacToe);
        centralwidget->setObjectName("centralwidget");
        cb1 = new QComboBox(centralwidget);
        cb1->addItem(QString());
        cb1->setObjectName("cb1");
        cb1->setGeometry(QRect(600, 120, 131, 28));
        cb2 = new QComboBox(centralwidget);
        cb2->addItem(QString());
        cb2->addItem(QString());
        cb2->setObjectName("cb2");
        cb2->setGeometry(QRect(600, 220, 131, 28));
        label = new QLabel(centralwidget);
        label->setObjectName("label");
        label->setGeometry(QRect(600, 100, 63, 20));
        label_2 = new QLabel(centralwidget);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(600, 190, 63, 20));
        startb = new QPushButton(centralwidget);
        startb->setObjectName("startb");
        startb->setGeometry(QRect(600, 290, 131, 29));
        label_3 = new QLabel(centralwidget);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(280, 10, 201, 31));
        QFont font;
        font.setPointSize(20);
        label_3->setFont(font);
        layoutWidget = new QWidget(centralwidget);
        layoutWidget->setObjectName("layoutWidget");
        layoutWidget->setGeometry(QRect(200, 110, 302, 302));
        gridLayout = new QGridLayout(layoutWidget);
        gridLayout->setSpacing(0);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setSizeConstraint(QLayout::SizeConstraint::SetDefaultConstraint);
        gridLayout->setContentsMargins(0, 0, 0, 0);
        b1 = new QPushButton(layoutWidget);
        b1->setObjectName("b1");
        b1->setMinimumSize(QSize(100, 100));

        gridLayout->addWidget(b1, 0, 0, 1, 1);

        b2 = new QPushButton(layoutWidget);
        b2->setObjectName("b2");
        b2->setMinimumSize(QSize(100, 100));

        gridLayout->addWidget(b2, 0, 1, 1, 1);

        b3 = new QPushButton(layoutWidget);
        b3->setObjectName("b3");
        b3->setMinimumSize(QSize(100, 100));

        gridLayout->addWidget(b3, 0, 2, 1, 1);

        b4 = new QPushButton(layoutWidget);
        b4->setObjectName("b4");
        b4->setMinimumSize(QSize(100, 100));

        gridLayout->addWidget(b4, 1, 0, 1, 1);

        b5 = new QPushButton(layoutWidget);
        b5->setObjectName("b5");
        b5->setMinimumSize(QSize(100, 100));

        gridLayout->addWidget(b5, 1, 1, 1, 1);

        b6 = new QPushButton(layoutWidget);
        b6->setObjectName("b6");
        b6->setMinimumSize(QSize(100, 100));

        gridLayout->addWidget(b6, 1, 2, 1, 1);

        b7 = new QPushButton(layoutWidget);
        b7->setObjectName("b7");
        b7->setMinimumSize(QSize(100, 100));

        gridLayout->addWidget(b7, 2, 0, 1, 1);

        b8 = new QPushButton(layoutWidget);
        b8->setObjectName("b8");
        b8->setMinimumSize(QSize(100, 100));

        gridLayout->addWidget(b8, 2, 1, 1, 1);

        b9 = new QPushButton(layoutWidget);
        b9->setObjectName("b9");
        b9->setMinimumSize(QSize(100, 100));

        gridLayout->addWidget(b9, 2, 2, 1, 1);

        TicTacToe->setCentralWidget(centralwidget);
        menubar = new QMenuBar(TicTacToe);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 25));
        menuilovetoes = new QMenu(menubar);
        menuilovetoes->setObjectName("menuilovetoes");
        TicTacToe->setMenuBar(menubar);
        statusbar = new QStatusBar(TicTacToe);
        statusbar->setObjectName("statusbar");
        TicTacToe->setStatusBar(statusbar);

        menubar->addAction(menuilovetoes->menuAction());

        retranslateUi(TicTacToe);

        QMetaObject::connectSlotsByName(TicTacToe);
    } // setupUi

    void retranslateUi(QMainWindow *TicTacToe)
    {
        TicTacToe->setWindowTitle(QCoreApplication::translate("TicTacToe", "TicTacToe", nullptr));
        cb1->setItemText(0, QCoreApplication::translate("TicTacToe", "Mensch", nullptr));

        cb2->setItemText(0, QCoreApplication::translate("TicTacToe", "Mensch", nullptr));
        cb2->setItemText(1, QCoreApplication::translate("TicTacToe", "Computer", nullptr));

        label->setText(QCoreApplication::translate("TicTacToe", "Spieler 1", nullptr));
        label_2->setText(QCoreApplication::translate("TicTacToe", "Spieler 2", nullptr));
        startb->setText(QCoreApplication::translate("TicTacToe", "Start", nullptr));
        label_3->setText(QCoreApplication::translate("TicTacToe", "TIC TAC TOE", nullptr));
        b1->setText(QString());
        b2->setText(QString());
        b3->setText(QString());
        b4->setText(QString());
        b5->setText(QString());
        b6->setText(QString());
        b7->setText(QString());
        b8->setText(QString());
        b9->setText(QString());
        menuilovetoes->setTitle(QCoreApplication::translate("TicTacToe", "ilovetoes", nullptr));
    } // retranslateUi

};

namespace Ui {
    class TicTacToe: public Ui_TicTacToe {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TICTACTOE_H
