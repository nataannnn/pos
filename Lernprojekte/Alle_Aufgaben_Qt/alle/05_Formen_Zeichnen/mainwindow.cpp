#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    /*
     * Zeichenflaeche im Code erzeugen und ins Layout einfuegen.
     * (Alternative im Designer: ein leeres "Widget" reinziehen ->
     *  Rechtsklick -> "Als Platzhalter fuer benutzerdefinierte Klasse festlegen"
     *  (Promote to...) -> Klassenname "Zeichenflaeche", Header "zeichenflaeche.h")
     */
    m_flaeche = new Zeichenflaeche(this);
    ui->verticalLayout->addWidget(m_flaeche, 1);    // 1 = nimmt den restlichen Platz

    // ComboBox befuellen
    ui->cbForm->addItems({"Alle", "Rechteck", "Quadrat", "Kreis", "Ellipse",
                          "Dreieck", "Trapez", "Parallelogramm", "Raute",
                          "Sechseck", "Polygon", "Stern"});

    ui->spinEcken->setRange(3, 12);
    ui->spinEcken->setValue(5);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_cbForm_currentTextChanged(const QString &form)
{
    m_flaeche->setForm(form);       // setForm ruft update() -> neu zeichnen
}

void MainWindow::on_spinEcken_valueChanged(int ecken)
{
    m_flaeche->setEcken(ecken);
}
