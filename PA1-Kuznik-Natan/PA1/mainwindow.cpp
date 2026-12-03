#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QStandardItemModel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;


}

int numA;
int numB;
int ergebnis;

void MainWindow::on_pushButton_clicked()
{

    numA = ui->lineEdit->text().toInt();
    numB = ui->lineEdit_2->text().toInt();

    ergebnis = numA + numB;
    qint8 qa8 = numA;
    qint8 qb8 = numB;

    qint16 qa16 = numA;
    qint16 qb16 = numB;

    qint32 qa32 = numA;
    qint32 qb32 = numB;

    qint8 ergebnis8 = qa8+qb8;
    qint16 ergebnis16 = qa16+qb16;
    qint32 ergebnis32 = qa32+qb32;

    //BigNumber b = numA + numB;

    int row = ui->tableWidget->rowCount();

    QString text = QString::number(numA);
    ui->tableWidget->setItem(row+1, 0, new QTableWidgetItem(text));
    text = QString::number(numB);
    ui->tableWidget->setItem(row+1, 1, new QTableWidgetItem(text));
    text = QString::number(ergebnis8);
    ui->tableWidget->setItem(row+1, 2, new QTableWidgetItem(text));
    text = QString::number(ergebnis16);
    ui->tableWidget->setItem(row+1, 3, new QTableWidgetItem(text));
    text = QString::number(ergebnis32);
    ui->tableWidget->setItem(row+1, 4, new QTableWidgetItem(text));
   // text = QString::number(b);
    //ui->tableWidget->setItem(row+1, 5, new QTableWidgetItem(text));



}



void MainWindow::on_pushButton_2_clicked()
{

    numA = ui->lineEdit->text().toInt();
    numB = ui->lineEdit_2->text().toInt();

    qDebug() << numA;
    ergebnis = numA - numB;
    qint8 qa8 = numA;
    qint8 qb8 = numB;

    qint16 qa16 = numA;
    qint16 qb16 = numB;

    qint32 qa32 = numA;
    qint32 qb32 = numB;

    qint8 ergebnis8 = qa8-qb8;
    qint16 ergebnis16 = qa16-qb16;
    qint32 ergebnis32 = qa32-qb32;

    //BigNumber b = numA + numB;

    int row = ui->tableWidget->rowCount();

    QString text = QString::number(numA);
    ui->tableWidget->setItem(row+1, 0, new QTableWidgetItem(text));
    text = QString::number(numB);
    ui->tableWidget->setItem(row+1, 1, new QTableWidgetItem(text));
    text = QString::number(ergebnis8);
    ui->tableWidget->setItem(row+1, 2, new QTableWidgetItem(text));
    text = QString::number(ergebnis16);
    ui->tableWidget->setItem(row+1, 3, new QTableWidgetItem(text));
    text = QString::number(ergebnis32);
    ui->tableWidget->setItem(row+1, 4, new QTableWidgetItem(text));
    // text = QString::number(b);
    //ui->tableWidget->setItem(row+1, 5, new QTableWidgetItem(text));



}


void MainWindow::on_pushButton_3_clicked()
{

    numA = ui->lineEdit->text().toInt();
    numB = ui->lineEdit_2->text().toInt();

    ergebnis = numA * numB;
    qint8 qa8 = numA;
    qint8 qb8 = numB;

    qint16 qa16 = numA;
    qint16 qb16 = numB;

    qint32 qa32 = numA;
    qint32 qb32 = numB;

    qint8 ergebnis8 = qa8*qb8;
    qint16 ergebnis16 = qa16*qb16;
    qint32 ergebnis32 = qa32*qb32;

    //BigNumber b = numA + numB;

    int row = ui->tableWidget->rowCount();

    QString text = QString::number(numA);
    ui->tableWidget->setItem(row+1, 0, new QTableWidgetItem(text));
    text = QString::number(numB);
    ui->tableWidget->setItem(row+1, 1, new QTableWidgetItem(text));
    text = QString::number(ergebnis8);
    ui->tableWidget->setItem(row+1, 2, new QTableWidgetItem(text));
    text = QString::number(ergebnis16);
    ui->tableWidget->setItem(row+1, 3, new QTableWidgetItem(text));
    text = QString::number(ergebnis32);
    ui->tableWidget->setItem(row+1, 4, new QTableWidgetItem(text));
    // text = QString::number(b);
    //ui->tableWidget->setItem(row+1, 5, new QTableWidgetItem(text));



}


void MainWindow::on_pushButton_4_clicked()
{

    numA = ui->lineEdit->text().toInt();
    numB = ui->lineEdit_2->text().toInt();

    ergebnis = numA / numB;
    qint8 qa8 = numA;
    qint8 qb8 = numB;

    qint16 qa16 = numA;
    qint16 qb16 = numB;

    qint32 qa32 = numA;
    qint32 qb32 = numB;

    qint8 ergebnis8 = qa8/qb8;
    qint16 ergebnis16 = qa16/qb16;
    qint32 ergebnis32 = qa32/qb32;

    //BigNumber b = numA + numB;

    int row = ui->tableWidget->rowCount();

    QString text = QString::number(numA);
    ui->tableWidget->setItem(row+1, 0, new QTableWidgetItem(text));
    text = QString::number(numB);
    ui->tableWidget->setItem(row+1, 1, new QTableWidgetItem(text));
    text = QString::number(ergebnis8);
    ui->tableWidget->setItem(row+1, 2, new QTableWidgetItem(text));
    text = QString::number(ergebnis16);
    ui->tableWidget->setItem(row+1, 3, new QTableWidgetItem(text));
    text = QString::number(ergebnis32);
    ui->tableWidget->setItem(row+1, 4, new QTableWidgetItem(text));
    // text = QString::number(b);
    //ui->tableWidget->setItem(row+1, 5, new QTableWidgetItem(text));



}

