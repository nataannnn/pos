/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.11.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QWidget *verticalLayoutWidget;
    QVBoxLayout *verticalLayout;
    QLineEdit *lineEdit;
    QGridLayout *gridLayout;
    QPushButton *pushButton_7;
    QPushButton *pushButton_mod;
    QPushButton *pushButton_1;
    QPushButton *pushButton_2;
    QPushButton *pushButton_4;
    QPushButton *pushButton_9;
    QPushButton *pushButton_0;
    QPushButton *pushButton_8;
    QPushButton *pushButton_6;
    QPushButton *pushButton_3;
    QPushButton *pushButton_plus;
    QPushButton *pushButton_gleich;
    QPushButton *pushButton_div;
    QPushButton *pushButton_minus;
    QPushButton *pushButton_mal;
    QPushButton *pushButton_5;
    QMenuBar *menubar;
    QMenu *menuaufgabe;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayoutWidget = new QWidget(centralwidget);
        verticalLayoutWidget->setObjectName("verticalLayoutWidget");
        verticalLayoutWidget->setGeometry(QRect(150, 40, 451, 441));
        verticalLayout = new QVBoxLayout(verticalLayoutWidget);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        lineEdit = new QLineEdit(verticalLayoutWidget);
        lineEdit->setObjectName("lineEdit");
        lineEdit->setEnabled(true);
        lineEdit->setMinimumSize(QSize(0, 50));

        verticalLayout->addWidget(lineEdit);

        gridLayout = new QGridLayout();
        gridLayout->setObjectName("gridLayout");
        pushButton_7 = new QPushButton(verticalLayoutWidget);
        pushButton_7->setObjectName("pushButton_7");
        pushButton_7->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(pushButton_7, 2, 1, 1, 1);

        pushButton_mod = new QPushButton(verticalLayoutWidget);
        pushButton_mod->setObjectName("pushButton_mod");
        pushButton_mod->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(pushButton_mod, 4, 0, 1, 1);

        pushButton_1 = new QPushButton(verticalLayoutWidget);
        pushButton_1->setObjectName("pushButton_1");
        pushButton_1->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(pushButton_1, 0, 1, 1, 1);

        pushButton_2 = new QPushButton(verticalLayoutWidget);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(pushButton_2, 0, 2, 1, 1);

        pushButton_4 = new QPushButton(verticalLayoutWidget);
        pushButton_4->setObjectName("pushButton_4");
        pushButton_4->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(pushButton_4, 1, 1, 1, 1);

        pushButton_9 = new QPushButton(verticalLayoutWidget);
        pushButton_9->setObjectName("pushButton_9");
        pushButton_9->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(pushButton_9, 3, 0, 1, 1);

        pushButton_0 = new QPushButton(verticalLayoutWidget);
        pushButton_0->setObjectName("pushButton_0");
        pushButton_0->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(pushButton_0, 0, 0, 1, 1);

        pushButton_8 = new QPushButton(verticalLayoutWidget);
        pushButton_8->setObjectName("pushButton_8");
        pushButton_8->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(pushButton_8, 2, 2, 1, 1);

        pushButton_6 = new QPushButton(verticalLayoutWidget);
        pushButton_6->setObjectName("pushButton_6");
        pushButton_6->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(pushButton_6, 2, 0, 1, 1);

        pushButton_3 = new QPushButton(verticalLayoutWidget);
        pushButton_3->setObjectName("pushButton_3");
        pushButton_3->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(pushButton_3, 1, 0, 1, 1);

        pushButton_plus = new QPushButton(verticalLayoutWidget);
        pushButton_plus->setObjectName("pushButton_plus");
        pushButton_plus->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(pushButton_plus, 3, 1, 1, 1);

        pushButton_gleich = new QPushButton(verticalLayoutWidget);
        pushButton_gleich->setObjectName("pushButton_gleich");
        pushButton_gleich->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(pushButton_gleich, 5, 2, 1, 1);

        pushButton_div = new QPushButton(verticalLayoutWidget);
        pushButton_div->setObjectName("pushButton_div");
        pushButton_div->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(pushButton_div, 4, 1, 1, 1);

        pushButton_minus = new QPushButton(verticalLayoutWidget);
        pushButton_minus->setObjectName("pushButton_minus");
        pushButton_minus->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(pushButton_minus, 3, 2, 1, 1);

        pushButton_mal = new QPushButton(verticalLayoutWidget);
        pushButton_mal->setObjectName("pushButton_mal");
        pushButton_mal->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(pushButton_mal, 4, 2, 1, 1);

        pushButton_5 = new QPushButton(verticalLayoutWidget);
        pushButton_5->setObjectName("pushButton_5");
        pushButton_5->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(pushButton_5, 1, 2, 1, 1);


        verticalLayout->addLayout(gridLayout);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 25));
        menuaufgabe = new QMenu(menubar);
        menuaufgabe->setObjectName("menuaufgabe");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menuaufgabe->menuAction());

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        pushButton_7->setText(QCoreApplication::translate("MainWindow", "7", nullptr));
        pushButton_mod->setText(QCoreApplication::translate("MainWindow", "%", nullptr));
        pushButton_1->setText(QCoreApplication::translate("MainWindow", "1", nullptr));
        pushButton_2->setText(QCoreApplication::translate("MainWindow", "2", nullptr));
        pushButton_4->setText(QCoreApplication::translate("MainWindow", "4", nullptr));
        pushButton_9->setText(QCoreApplication::translate("MainWindow", "9", nullptr));
        pushButton_0->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        pushButton_8->setText(QCoreApplication::translate("MainWindow", "8", nullptr));
        pushButton_6->setText(QCoreApplication::translate("MainWindow", "6", nullptr));
        pushButton_3->setText(QCoreApplication::translate("MainWindow", "3", nullptr));
        pushButton_plus->setText(QCoreApplication::translate("MainWindow", "+", nullptr));
        pushButton_gleich->setText(QCoreApplication::translate("MainWindow", "=", nullptr));
        pushButton_div->setText(QCoreApplication::translate("MainWindow", "/", nullptr));
        pushButton_minus->setText(QCoreApplication::translate("MainWindow", "-", nullptr));
        pushButton_mal->setText(QCoreApplication::translate("MainWindow", "*", nullptr));
        pushButton_5->setText(QCoreApplication::translate("MainWindow", "5", nullptr));
        menuaufgabe->setTitle(QCoreApplication::translate("MainWindow", "aufgabe", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
