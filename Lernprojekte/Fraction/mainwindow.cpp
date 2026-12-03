#include "mainwindow.h"
#include "libs/shared/fraction.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QRandomGenerator>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>

#include <QPainter>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->pushButton->setDefault(true);

}

MainWindow::~MainWindow()
{
    delete ui;
}

int rc = 0;
void MainWindow::on_pushButton_clicked()
{

    QString t1 = ui->lineEdit->text();
    QString t2 = ui->lineEdit_2->text();

    if (!t1.contains("/") || !t2.contains("/")){
        QMessageBox qm;
        qm.setText("hallooooFEHLERRRR ////////// / //  // /  // //  /");
        qm.exec();
    }


    QList<QString> listt1 = t1.split("/");
    QList<QString> listt2 = t2.split("/");

    if (listt1.length() < 2 || listt2.length() < 2){
        QMessageBox qm;
        qm.setText("hallooooFEHLERRRR 5/2  3 / 1 1 / 10 Und sooo" );
        qm.exec();
        return;

    }

    if (listt1[0].toInt() == false || listt1[1].toInt() == false || listt2[0].toInt() == false|| listt2[1].toInt() == false){
        QMessageBox qm;
        qm.setText("hallMUSS NUMMER SEIN YALLLLAHHH" );
        qm.exec();
        return;
    }

    double dz1t1 = listt1[0].toDouble();
    double dz2t1 = listt1[1].toDouble();

    double dz1t2 = listt2[0].toDouble();
    double dz2t2 = listt2[1].toDouble();

    qDebug() << "halloooo" << dz1t1 << dz2t1 << dz1t2;
    if (dz1t1 == 0.0 || dz2t1 == 0.0 || dz1t2 == 0.0 || dz2t2 == 0.0){
        QMessageBox qm;
        qm.setText("hallooooFEHLERRRR YARAK 000000000000000000000000000000.0.00.0.000.000.0");
        qm.exec();
        return;

    }
    Fraction f1;
    Fraction f2;
    try {
        f1 =(ui->lineEdit->text().toStdString());
        f2 = (ui->lineEdit_2->text().toStdString());
    } catch (std::invalid_argument & e) {
        QMessageBox qm;
        e.what();
        qm.setText(e.what());
        qm.exec();
        return;
    }


    float z1t1 = listt1[0].toFloat();
    float z2t1 = listt1[1].toFloat();

    float z1t2 = listt2[0].toFloat();
    float z2t2 = listt2[1].toFloat();

    QString t = ui->comboBox->currentText();
    char op = t.at(0).toLatin1();
    float sum = 0.0;
    double dsum = 0.0;
    Fraction fsum;

    switch (op) {
    case '+':
        sum = (z1t1 / z2t1) + (z1t2 / z2t2);
        dsum = (dz1t1 / dz2t1) + (dz1t2 / dz2t2);
        fsum = f1.add(f2);
        break;
    case '-':
        sum = (z1t1 / z2t1) - (z1t2 / z2t2);
        dsum = (dz1t1 / dz2t1) - (dz1t2 / dz2t2);
        fsum = f1.subtract(f2);

        break;
    case '*':
        sum = (z1t1 / z2t1) * (z1t2 / z2t2);
        dsum = (dz1t1 / dz2t1) * (dz1t2 / dz2t2);
        fsum = f1.multiply(f2);

        break;
    case '/':
        sum = (z1t1 / z2t1) / (z1t2 / z2t2);
        dsum = (dz1t1 / dz2t1) / (dz1t2 / dz2t2);
        fsum = f1.divide(f2);

        break;
    default:
        break;
    }
    QIcon alert(":/img/alert.png");
    QIcon check(":/img/check.png");

    qDebug() << "halloooo" << op << op << op;


    rc = ui->tableWidget->rowCount();
    ui->tableWidget->insertRow(rc);

    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget->setItem(rc, 0, new QTableWidgetItem(t1));
    ui->tableWidget->setItem(rc, 1, new QTableWidgetItem(op + op + op + 3));
    ui->tableWidget->setItem(rc, 2, new QTableWidgetItem(t2));
    double test = fsum.toDouble();

    ui->tableWidget->setItem(rc, 3, new QTableWidgetItem(test == sum ? check : alert, QString::number(sum,'f', 10)));

    ui->tableWidget->setItem(rc, 4, new QTableWidgetItem(test == dsum ? check : alert, QString::number(dsum,'f', 10)));

    ui->tableWidget->setItem(rc,5,new QTableWidgetItem(QString::fromStdString(fsum.toString())));

    ui->label_7->setText(QString::number(sum,'f', 10));
    ui->label_8->setText(QString::number(dsum,'f', 10));
    ui->label_9->setText(QString::fromStdString(fsum.toString()));

    zeichneDiagramm(dsum);
}

void MainWindow::zeichneDiagramm(double wert)
{
    QPixmap bild(300, 120);          // empty image, 300×120 pixels
    bild.fill(Qt::white);            // white background

    QPainter p(&bild);               // draw ON the image
    p.setRenderHint(QPainter::Antialiasing);   // smooth edges
    p.setPen(QPen(Qt::black, 2));    // outline: black, 2px
    p.setBrush(wert < 0 ? Qt::red : QColor(74, 144, 217));   // fill: red if negative, otherwise blue

    double w = std::abs(wert);
    int ganze = (int)w;              // e.g. 5/4 = 1.25 → 1 full circle
    double rest = w - ganze;         //                 → 0.25 remaining

    int x = 10;
    int groesse = 90;                // circle diameter

    // full circles
    for (int i = 0; i < ganze && x < 300; i++) {
        p.drawEllipse(x, 15, groesse, groesse);
        x += groesse + 10;
    }

    // partial circle (the rest)
    if (rest > 0) {
        p.setBrush(Qt::white);
        p.drawEllipse(x, 15, groesse, groesse);           // empty circle as background
        p.setBrush(wert < 0 ? Qt::red : QColor(74, 144, 217));
        int start = 90 * 16;                              // start at the top (12 o'clock)
        int span  = -(int)(rest * 360 * 16);              // negative = clockwise
        p.drawPie(x, 15, groesse, groesse, start, span);
    }

    p.end();                         // finish drawing
    ui->label_10->setPixmap(bild); // show it in the label
}

void MainWindow::on_pushButton_2_clicked()
{
    int r1 = QRandomGenerator::global()->bounded(1, 21);
    int r2 = QRandomGenerator::global()->bounded(1, 21);
    int r3 = QRandomGenerator::global()->bounded(1, 21);
    int r4 = QRandomGenerator::global()->bounded(1, 21);
    int r5 = QRandomGenerator::global()->bounded(0, 4);

    ui->comboBox->setCurrentIndex(r5);
    ui->lineEdit->setText(QString::number(r1) + "/" + QString::number(r2));
    ui->lineEdit_2->setText(QString::number(r3) + "/" + QString::number(r4));

    on_pushButton_clicked();

}


void MainWindow::on_pushButton_3_clicked()
{


    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Test", "Sicher?",
                                  QMessageBox::Yes|QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        qDebug() << "Geleert";
        ui->tableWidget->clear();
    } else {
        qDebug() << "Yes was *not* clicked";
        return;
    }
}



void MainWindow::on_pushButton_4_clicked()

{
    // 1. ask for a file name
    QString pfad = QFileDialog::getSaveFileName(this, "Speichern", "", "Textdateien (*.txt)");
    if (pfad.isEmpty()) return;               // user clicked "Abbrechen"

    // 2. open the file for writing
    QFile datei(pfad);
    if (!datei.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Fehler", "Datei konnte nicht geöffnet werden!");
        return;
    }

    // 3. write every row
    QTextStream out(&datei);
    for (int row = 0; row < ui->tableWidget->rowCount(); row++) {
        QString a  = ui->tableWidget->item(row, 0)->text();
        QString op = ui->tableWidget->item(row, 1)->text();
        QString b  = ui->tableWidget->item(row, 2)->text();
        out << a << " " << op << " " << b << "\n";
    }
    // the file closes automatically at the end of the function
}


void MainWindow::on_pushButton_5_clicked()
{
    // 1. choose a file
    QString pfad = QFileDialog::getOpenFileName(this, "Laden", "", "Textdateien (*.txt)");
    if (pfad.isEmpty()) return;

    // 2. open it for reading
    QFile datei(pfad);
    if (!datei.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Fehler", "Datei konnte nicht geöffnet werden!");
        return;
    }

    // 3. read line by line
    QTextStream in(&datei);
    while (!in.atEnd()) {
        QString zeile = in.readLine().trimmed();
        if (zeile.isEmpty()) continue;                         // skip empty lines

        QStringList teile = zeile.split(' ', Qt::SkipEmptyParts);   // "3/4 + 1/2" → ["3/4", "+", "1/2"]
        if (teile.size() != 3) {
            QMessageBox::warning(this, "Fehler", "Ungültige Zeile: " + zeile);
            continue;                                          // skip, next line
        }

        // 4. fill the fields and calculate
        ui->lineEdit->setText(teile[0]);
        ui->comboBox->setCurrentText(teile[1]);
        ui->lineEdit_2->setText(teile[2]);
        on_pushButton_clicked();                                            // ← YOUR calculate function
    }
}


