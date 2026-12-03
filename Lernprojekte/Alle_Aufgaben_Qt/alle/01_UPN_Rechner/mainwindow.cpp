#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QStack>         // Qt-Container fuer den Stack
#include <QMessageBox>    // Fehlermeldungen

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

/*
 * UPN = umgekehrt polnische Notation, z.B. "3 4 5 * +"  (= 3 + 4*5 = 23)
 *  - Zahl     -> auf den Stack pushen
 *  - Operator -> 2 Zahlen poppen, rechnen, Ergebnis pushen
 *  - am Ende muss GENAU 1 Zahl auf dem Stack liegen = Ergebnis
 */
void MainWindow::on_btnBerechnen_clicked()
{
    // 1. Eingabe holen und an den Leerzeichen zerteilen
    //    SkipEmptyParts: doppelte Leerzeichen erzeugen keine leeren Teile
    QStringList teile = ui->lineEdit->text().split(' ', Qt::SkipEmptyParts);

    if (teile.isEmpty()) {
        QMessageBox::warning(this, "Fehler", "Bitte einen Ausdruck eingeben, z.B. 3 4 5 * +");
        return;
    }

    QStack<double> stack;

    // 2. jedes Teil der Reihe nach verarbeiten
    for (const QString &t : teile) {
        bool ok;
        double zahl = t.toDouble(&ok);      // ok == true, wenn t eine Zahl ist

        if (ok) {
            stack.push(zahl);               // Operand -> auf den Stack
            continue;                       // naechstes Teil
        }

        // ab hier: t ist KEINE Zahl -> muss ein Operator sein
        if (t != "+" && t != "-" && t != "*" && t != "/") {
            QMessageBox::warning(this, "Fehler", "Unbekanntes Zeichen: " + t);
            return;
        }

        if (stack.size() < 2) {
            QMessageBox::warning(this, "Fehler", "Zu wenige Zahlen vor dem Operator " + t);
            return;
        }

        // ACHTUNG Reihenfolge: zuerst kommt die OBERE Zahl raus!
        // "5 3 -" -> b = 3, a = 5 -> a - b = 2
        double b = stack.pop();
        double a = stack.pop();

        if (t == "+") stack.push(a + b);
        if (t == "-") stack.push(a - b);
        if (t == "*") stack.push(a * b);
        if (t == "/") {
            if (b == 0) {
                QMessageBox::warning(this, "Fehler", "Division durch 0!");
                return;
            }
            stack.push(a / b);
        }
    }

    // 3. am Ende muss genau eine Zahl uebrig sein
    if (stack.size() != 1) {
        QMessageBox::warning(this, "Fehler", "Ungueltiger Ausdruck (zu viele Zahlen)");
        return;
    }

    // 4. Ergebnis anzeigen
    ui->lblErgebnis->setText(QString::number(stack.pop()));
}

// Enter im LineEdit -> einfach dieselbe Funktion aufrufen
void MainWindow::on_lineEdit_returnPressed()
{
    on_btnBerechnen_clicked();
}

/*
 * TESTFAELLE:
 *   3 4 5 * +      -> 23
 *   5 3 -          -> 2
 *   2 3 4 + *      -> 14
 *   1 0 /          -> Fehler: Division durch 0
 *   3 +            -> Fehler: zu wenige Zahlen
 *   3 4            -> Fehler: zu viele Zahlen
 *   3 a +          -> Fehler: unbekanntes Zeichen
 */
