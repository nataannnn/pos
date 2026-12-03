#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QPushButton>

// Vor exprtk definieren, um die Kompilierzeit drastisch zu verkürzen:
#define exprtk_disable_enhanced_features
#include "exprtk.hpp"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Alle Buttons, die nur Text tippen, mit onCharacterClicked verbinden:
    // (Passe die Namen hier an die Buttons aus deinem Qt Designer an)
    const auto buttons = {
        ui->pushButton_0, ui->pushButton_1, ui->pushButton_2,
        ui->pushButton_3, ui->pushButton_4, ui->pushButton_5,
        ui->pushButton_6, ui->pushButton_7, ui->pushButton_8,
        ui->pushButton_9, ui->pushButton_plus, ui->pushButton_minus,
        ui->pushButton_mal, ui->pushButton_div,
    };

    for (QPushButton *btn : buttons) {
        if (btn) {
            //verbinde
            connect(btn, &QPushButton::clicked, this, &MainWindow::onCharacterClicked);
        }
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Schreibt das Zeichen des gedrückten Buttons in das Eingabefeld
void MainWindow::onCharacterClicked()
{
    // Richtige Syntax für den Cast:
    QPushButton *gedrueckterbtn = qobject_cast<QPushButton*>(sender());
    if (gedrueckterbtn) {
        // Hinweis: Wenn dein Textfeld im Designer anders heißt als 'lineEdit',
        // passe den Namen hier an (z. B. ui->display->insert(...))
        ui->lineEdit->insert(gedrueckterbtn->text());
    }
}

// Auto-Connect: Löscht das Feld
void MainWindow::on_btnClear_clicked()
{
    ui->lineEdit->clear();
}

// Auto-Connect: Berechnet das Ergebnis
void MainWindow::on_btnEvaluate_clicked()
{
    QString input = ui->lineEdit->text().trimmed();
    if (input.isEmpty()) return;

    // Syntax-Anpassung: Kommas durch Punkte ersetzen, da ExprTk nur '.' versteht
    input.replace(',', '.');

    typedef exprtk::symbol_table<double> symbol_table_t;
    typedef exprtk::expression<double>   expression_t;
    typedef exprtk::parser<double>       parser_t;

    symbol_table_t symbol_table;
    symbol_table.add_constants(); // Ermöglicht z. B. pi und e

    expression_t expression;
    expression.register_symbol_table(symbol_table);

    parser_t parser;
    if (parser.compile(input.toStdString(), expression)) {
        double result = expression.value();
        ui->lineEdit->setText(QString::number(result, 'g', 10));
    } else {
        ui->lineEdit->setText("Fehler");
    }
}