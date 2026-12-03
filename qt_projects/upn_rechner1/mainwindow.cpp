#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QPlainTextEdit>
#include <QDebug>
#include <QMessageBox>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->frame_2->setStyleSheet("background-color: white");
    ui->frame_3->setStyleSheet("background-color: red");
    ui->frame->setStyleSheet("border: 2px solid black");


}

MainWindow::~MainWindow()
{
    delete ui;


}


void MainWindow::on_pushButton_clicked()
{

    double sum = 0;

    if (ui->lineEdit->text().isEmpty() or ui->lineEdit->text() == ""){
        ui->lineEdit->setText("Du musst was gescheites eingeben du trottel!");
        ui->lineEdit->setStyleSheet("color: red");
    }
    else{
        QList<double> numbers;
        ui->lineEdit->setStyleSheet("color: black");
        QString text = ui->lineEdit->text();
        QList<QString> list = text.split(" ", Qt::SkipEmptyParts);

        qDebug() << "start";
        try {

            for (int i = 0; i < list.length(); i++) {
                bool ok;

                double number = list[i].toDouble(&ok);

                qDebug() << "Symbol:" << list[i] << " i:" << i;

                if (ok){
                    numbers.push_back(number);
                    qDebug() << "Number pushed in the back: " << number << " --this was it: " << list[i];
                }
                else if (!ok){
                            int len = numbers.length();
                            QString op = list[i];

                            qDebug() << "current number: " << number << " list length: " << len << " operator: " << op << "SUM: " << sum;

                            if (numbers.size() >= 2 ){
                                if(op == "+"){
                                    sum = numbers[len-1] + numbers[len-2];
                                }
                                else if(op == "-"){
                                    sum = numbers[len-2] - numbers[len-1];
                                }
                                else if(op == "/"){
                                    sum = numbers[len-2] / numbers[len-1];
                                }
                                else if(op == "*"){
                                    sum = numbers[len-1] * numbers[len-2];
                                }
                                else{
                                    QMessageBox::warning(this,"Fehler", "falche zeichen");
                                    ui->ausgabe->setText("");
                                    ui->lineEdit->setText("");
                                    numbers.clear();
                                    list.clear();
                                }
                                qDebug() << "1stnumber to pop: " << numbers[len-1];
                                numbers.pop_back();
                                qDebug() << "2ndnumber to pop: " << numbers[len-2];

                                numbers.pop_back();
                                numbers.push_back(sum);
                                qDebug() << "the list after the calc: " << numbers << "sum: " << sum;
                            }
                            else{
                                QMessageBox::warning(this,"Fehler", "fehler eingabe falsch anzahl");

                                ui->ausgabe->setText("");
                                ui->lineEdit->setText("");
                                numbers.clear();
                                list.clear();
                            }

                        }
                        else{
                            QMessageBox::warning(this,"Fehler", "falche zeichen");

                            ui->ausgabe->setText("");
                            ui->lineEdit->setText("");
                            numbers.clear();
                            list.clear();
                        }
                    }


        }
        catch (...) {
            QMessageBox::warning(this,"Fehler", "falche zeichen");
            ui->ausgabe->setText("");
            ui->lineEdit->setText("");
            numbers.clear();
            list.clear();
        }

        QString sums = QString::number(sum);
        ui->ausgabe->setText(sums);
        numbers.clear();
        list.clear();
    }
}

