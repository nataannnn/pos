#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QMessageBox>
#include <QTableWidgetItem>
#include "bignumber.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Aufgabe 4: Tabelle vorbereiten (Spaltenanzahl + Header!)
    ui->tableWidget->setColumnCount(6);
    ui->tableWidget->setHorizontalHeaderLabels(
        {"A", "B", "qint8", "qint16", "qint32", "BigNumber"});
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ---------- Aufgabe 3: die 4 Buttons rufen alle dieselbe Funktion auf ----------
void MainWindow::on_btnPlus_clicked()  { berechne('+'); }
void MainWindow::on_btnMinus_clicked() { berechne('-'); }
void MainWindow::on_btnMal_clicked()   { berechne('*'); }
void MainWindow::on_btnDurch_clicked() { berechne('/'); }

void MainWindow::berechne(char op)
{
    // 1. Eingabe lesen und pruefen
    QString textA = ui->lineEditA->text().trimmed();
    QString textB = ui->lineEditB->text().trimmed();

    bool okA, okB;
    qint64 a = textA.toLongLong(&okA);
    qint64 b = textB.toLongLong(&okB);
    if (!okA || !okB) {
        QMessageBox::warning(this, "Fehler", "Bitte zwei ganze Zahlen eingeben!");
        return;
    }
    if (op == '/' && b == 0) {
        QMessageBox::warning(this, "Fehler", "Division durch 0!");
        return;
    }

    // 2. Operanden in den jeweiligen Datentyp umwandeln (hier "laeuft es ueber")
    qint8  a8  = a;  qint8  b8  = b;
    qint16 a16 = a;  qint16 b16 = b;
    qint32 a32 = a;  qint32 b32 = b;

    // Aufgabe 5: BigNumber parst den Text selbst (std::string)
    BigNumber bigA(textA.toStdString());
    BigNumber bigB(textB.toStdString());

    // 3. Rechnen - jedes Ergebnis im passenden Datentyp
    qint8  r8  = 0;
    qint16 r16 = 0;
    qint32 r32 = 0;
    BigNumber rBig(0LL);
    bool div0_8 = false, div0_16 = false, div0_32 = false;  // z.B. B=256 -> als qint8 ist das 0!

    switch (op) {
    case '+':
        r8 = a8 + b8;  r16 = a16 + b16;  r32 = a32 + b32;  rBig = bigA.add(bigB);
        break;
    case '-':
        r8 = a8 - b8;  r16 = a16 - b16;  r32 = a32 - b32;  rBig = bigA.subtract(bigB);
        break;
    case '*':
        r8 = a8 * b8;  r16 = a16 * b16;  r32 = a32 * b32;  rBig = bigA.multiply(bigB);
        break;
    case '/':
        if (b8  != 0) r8  = a8  / b8;  else div0_8  = true;
        if (b16 != 0) r16 = a16 / b16; else div0_16 = true;
        if (b32 != 0) r32 = a32 / b32; else div0_32 = true;
        rBig = bigA.divide(bigB);
        break;
    }

    // 4. In Text umwandeln (BigNumber erzeugt den Text selbst)
    QString s8   = div0_8  ? "Div/0" : QString::number(r8);
    QString s16  = div0_16 ? "Div/0" : QString::number(r16);
    QString s32  = div0_32 ? "Div/0" : QString::number(r32);
    QString sBig = QString::fromStdString(rBig.getString());

    // Aufgabe 3: Anzeigefelder (Labels)
    ui->lblQint8->setText(s8);
    ui->lblQint16->setText(s16);
    ui->lblQint32->setText(s32);
    ui->lblBigNumber->setText(sBig);

    // Aufgabe 4: neue Zeile in der Tabelle
    int row = ui->tableWidget->rowCount();
    ui->tableWidget->insertRow(row);          // <-- Zeile wirklich anlegen!

    ui->tableWidget->setItem(row, 0, new QTableWidgetItem(textA));
    ui->tableWidget->setItem(row, 1, new QTableWidgetItem(textB));
    // Aufgabe 7: korrekt = gleich wie das BigNumber-Ergebnis
    setzeZelle(row, 2, s8,  s8  == sBig);
    setzeZelle(row, 3, s16, s16 == sBig);
    setzeZelle(row, 4, s32, s32 == sBig);
    ui->tableWidget->setItem(row, 5, new QTableWidgetItem(sBig));

    ui->tableWidget->scrollToBottom();
}

// Aufgabe 7: Zelle mit Icon aus der Ressourcendatei
void MainWindow::setzeZelle(int row, int col, const QString &text, bool korrekt)
{
    QIcon icon(korrekt ? ":/icons/check.png" : ":/icons/alert.png");
    ui->tableWidget->setItem(row, col, new QTableWidgetItem(icon, text));
}
