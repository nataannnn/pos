#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "bignumber.h"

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
QString a = 0 ;
QString b = 0 ;
long sum = 0 ;
int rc;

QString MainWindow::getA(){
    QString t = ui->lineEdit->text();
    return t;
}

QString MainWindow::getB(){
    QString t = ui->lineEdit_2->text();
    return t;
}


void MainWindow::on_pushButton_clicked()
{       // +
    addCell('+');
}


void MainWindow::on_pushButton_2_clicked()
{
    addCell('-');

}


void MainWindow::on_pushButton_3_clicked()
{
    addCell('*');

}


void MainWindow::on_pushButton_4_clicked()
{
    addCell('/');

}


void MainWindow::addCell(char op){
    QString texta = getA();
    QString textb = getB();
    qint64 a = texta.toLongLong();
    qint64 b = textb.toLongLong();

    BigNumber bigA = texta.toStdString();
    BigNumber bigB = textb.toStdString();

    qint8 sum8;
    qint16 sum16;
    qint32 sum32;
    BigNumber sumBN("0");


    switch (op) {
    case '+':
        sum = a+b;
        sum8 = qint8(a) + qint8(b);
        sum16 = qint16(a) + qint16(b);
        sum32 = qint32(a) + qint32(b);
        sumBN = bigA.add(bigB);

        break;
    case '-':
        sum = a-b;
        sum8 = qint8(a) - qint8(b);
        sum16 = qint16(a) - qint16(b);
        sum32 = qint32(a) - qint32(b);
        sumBN = bigA.subtract(bigB);

        break;
    case '*':
        sum = a*b;
        sum8 = qint8(a) * qint8(b);
        sum16 = qint16(a) * qint16(b);
        sum32 = qint32(a) * qint32(b);
        sumBN = bigA.multiply(bigB);

        break;
    case '/':
        sum = a/b;
        sum8 = qint8(a) / qint8(b);
        sum16 = qint16(a) / qint16(b);
        sum32 = qint32(a) / qint32(b);
        sumBN = bigA.divide(bigB);

        break;
    default:
        break;
    }
    rc = ui->tableWidget->rowCount();
    ui->label_7->setText((QString::number(sum8)));
    ui->label_8->setText(QString::number(sum16));
    ui->label_9->setText(QString::number(sum32));
    ui->label_10->setText(QString::fromStdString(BigNumber(sumBN).getString()));

    ui->tableWidget->insertRow(rc);

    QIcon alert(":/icons/alert.png");
    QIcon check(":/icons/check.png");

    ui->tableWidget->setItem(rc,0, new QTableWidgetItem( QString::number(a)));
    ui->tableWidget->setItem(rc,1, new QTableWidgetItem( QString::number(b)));

    ui->tableWidget->setItem(rc,2, new QTableWidgetItem(QString::number(sum8) == sumBN.getString() ? check : alert, QString::number(sum8)));
    ui->tableWidget->setItem(rc,3, new QTableWidgetItem(QString::number(sum16) == sumBN.getString() ? check : alert, QString::number(sum16)));
    ui->tableWidget->setItem(rc,4, new QTableWidgetItem(QString::number(sum32) == sumBN.getString() ? check : alert, QString::number(sum32)));
    ui->tableWidget->setItem(rc,5, new QTableWidgetItem(QString::fromStdString(BigNumber(sumBN).getString())));

    ui->tableWidget->scrollToBottom();

}
