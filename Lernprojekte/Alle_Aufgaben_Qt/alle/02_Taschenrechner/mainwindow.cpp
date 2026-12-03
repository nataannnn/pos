#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QMessageBox>
#include <QPushButton>
#include <cmath>          // std::isinf, std::isnan

// Angabe: bei MinGW VOR dem Include diese Zeile!
#define exprtk_disable_enhanced_features
#include "exprtk.hpp"     // Header-only Bibliothek: nur includen, nichts bauen/linken

/*
 * Rechnet einen Text wie "(3+4)*5" mit exprtk aus.
 * ok = false, wenn die Formel ungueltig ist (z.B. "3+" oder "(1+2").
 */
static double rechneMitExprtk(const std::string &formel, bool &ok)
{
    exprtk::expression<double> expression;   // die Formel
    exprtk::parser<double>     parser;       // der "Uebersetzer"

    ok = parser.compile(formel, expression); // Text -> Formel uebersetzen
    if (!ok)
        return 0;

    return expression.value();               // ausrechnen
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    /*
     * Alle Buttons, die nur ein Zeichen anhaengen (0-9 , + - * / ( ) ),
     * bekommen EINEN gemeinsamen Code -> statt 16 einzelner Slots.
     * Der Button-Text (z.B. "7") wird einfach ans Display angehaengt.
     */
    QList<QPushButton*> zeichenButtons = {
        ui->btn0, ui->btn1, ui->btn2, ui->btn3, ui->btn4,
        ui->btn5, ui->btn6, ui->btn7, ui->btn8, ui->btn9,
        ui->btnKomma, ui->btnPlus, ui->btnMinus, ui->btnMal, ui->btnDurch,
        ui->btnKlAuf, ui->btnKlZu
    };

    for (QPushButton *btn : zeichenButtons) {
        // Lambda [=]: kleine Funktion direkt hier, "btn" wird mitgenommen
        connect(btn, &QPushButton::clicked, this, [=]() {
            ui->lineEdit->setText(ui->lineEdit->text() + btn->text());
        });
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btnGleich_clicked()
{
    QString formel = ui->lineEdit->text();
    if (formel.isEmpty())
        return;

    // Anpassung an die Syntax der Bibliothek:
    // exprtk kennt kein Komma als Dezimaltrennzeichen -> , durch . ersetzen
    formel.replace(",", ".");

    bool ok;
    double ergebnis = rechneMitExprtk(formel.toStdString(), ok);

    if (!ok) {
        QMessageBox::warning(this, "Fehler", "Ungueltige Formel: " + formel);
        return;
    }
    if (std::isinf(ergebnis) || std::isnan(ergebnis)) {   // z.B. 1/0 -> inf
        QMessageBox::warning(this, "Fehler", "Division durch 0!");
        return;
    }

    // Ergebnis anzeigen (Punkt wieder durch Komma ersetzen, sieht schoener aus)
    ui->lineEdit->setText(QString::number(ergebnis).replace(".", ","));
}

void MainWindow::on_btnC_clicked()
{
    ui->lineEdit->clear();
}

void MainWindow::on_btnBack_clicked()
{
    QString t = ui->lineEdit->text();
    t.chop(1);                       // letztes Zeichen abschneiden
    ui->lineEdit->setText(t);
}
