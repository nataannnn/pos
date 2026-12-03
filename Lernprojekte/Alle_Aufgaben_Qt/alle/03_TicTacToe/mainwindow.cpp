#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QMessageBox>
#include <QRandomGenerator>   // Zufall
#include <QTimer>             // PC-Zug mit kleiner Verzoegerung

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // ComboBoxen befuellen (geht auch im Designer: Doppelklick auf die ComboBox)
    ui->cbSpieler1->addItems({"Mensch", "PC"});
    ui->cbSpieler2->addItems({"Mensch", "PC"});

    // Die 9 Buttons in eine Liste -> Index 0..8 statt 9 einzelner Slots
    m_buttons = { ui->btn0, ui->btn1, ui->btn2,
                  ui->btn3, ui->btn4, ui->btn5,
                  ui->btn6, ui->btn7, ui->btn8 };

    for (int i = 0; i < 9; i++) {
        m_buttons[i]->setIcon(QIcon(":/bilder/leer.png"));
        m_buttons[i]->setIconSize(QSize(80, 80));
        m_feld[i] = 0;

        // Jeder Button ruft feldGeklickt(i) auf - Lambda merkt sich das i
        connect(m_buttons[i], &QPushButton::clicked, this, [=]() {
            feldGeklickt(i);
        });
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ---------------- Spiel starten ----------------
void MainWindow::on_btnStart_clicked()
{
    // Spielfeld leeren
    for (int i = 0; i < 9; i++) {
        m_feld[i] = 0;
        m_buttons[i]->setIcon(QIcon(":/bilder/leer.png"));
    }

    // Zufaellig 1 oder 2  (bounded(1, 3) -> 1 oder 2, die 3 ist exklusiv!)
    m_spieler = QRandomGenerator::global()->bounded(1, 3);

    QString name = (m_spieler == 1) ? "Spieler 1 (Kreuz)" : "Spieler 2 (Stern)";
    QMessageBox::information(this, "Start", name + " beginnt!");

    m_spielLaeuft = true;
    naechsterZug();
}

// ---------------- Mensch klickt ----------------
void MainWindow::feldGeklickt(int index)
{
    if (!m_spielLaeuft)        return;   // Spiel noch nicht gestartet / schon vorbei
    if (m_feld[index] != 0)    return;   // Feld schon besetzt
    if (istPC(m_spieler))      return;   // PC ist dran, Mensch darf nicht klicken

    setzeFeld(index);
}

// ---------------- Zeichen setzen ----------------
void MainWindow::setzeFeld(int index)
{
    m_feld[index] = m_spieler;
    m_buttons[index]->setIcon(QIcon(m_spieler == 1 ? ":/bilder/kreuz.png"
                                                   : ":/bilder/stern.png"));

    int ergebnis = pruefeGewinner();
    if (ergebnis != 0) {
        m_spielLaeuft = false;
        ui->lblStatus->setText("Spiel vorbei");
        if (ergebnis == 3)
            QMessageBox::information(this, "Ende", "Unentschieden!");
        else
            QMessageBox::information(this, "Ende",
                QString("Spieler %1 (%2) hat gewonnen!")
                    .arg(ergebnis).arg(ergebnis == 1 ? "Kreuz" : "Stern"));
        return;
    }

    m_spieler = (m_spieler == 1) ? 2 : 1;   // Spieler wechseln
    naechsterZug();
}

// ---------------- Naechster Zug ----------------
void MainWindow::naechsterZug()
{
    ui->lblStatus->setText(QString("Spieler %1 ist dran").arg(m_spieler));

    // Wenn der aktuelle Spieler ein PC ist -> nach 400 ms automatisch ziehen
    if (istPC(m_spieler))
        QTimer::singleShot(400, this, &MainWindow::pcZug);
}

bool MainWindow::istPC(int spieler)
{
    if (spieler == 1) return ui->cbSpieler1->currentText() == "PC";
    else              return ui->cbSpieler2->currentText() == "PC";
}

// ---------------- Gewinner pruefen ----------------
int MainWindow::pruefeGewinner()
{
    // alle 8 Gewinnlinien: 3 Zeilen, 3 Spalten, 2 Diagonalen
    const int linien[8][3] = {
        {0,1,2}, {3,4,5}, {6,7,8},     // Zeilen
        {0,3,6}, {1,4,7}, {2,5,8},     // Spalten
        {0,4,8}, {2,4,6}               // Diagonalen
    };
    //  Feld-Nummern:   0 | 1 | 2
    //                  3 | 4 | 5
    //                  6 | 7 | 8

    for (auto &l : linien) {
        int a = m_feld[l[0]];
        if (a != 0 && a == m_feld[l[1]] && a == m_feld[l[2]])
            return a;                  // 3 gleiche -> Gewinner
    }

    for (int i = 0; i < 9; i++)
        if (m_feld[i] == 0)
            return 0;                  // noch freie Felder -> weiter

    return 3;                          // alles voll, keiner gewonnen
}

// ---------------- Computergegner (Erweiterung) ----------------
int MainWindow::findeGewinnzug(int spieler)
{
    for (int i = 0; i < 9; i++) {
        if (m_feld[i] != 0) continue;
        m_feld[i] = spieler;                 // probeweise setzen
        bool gewinnt = (pruefeGewinner() == spieler);
        m_feld[i] = 0;                       // wieder zuruecknehmen
        if (gewinnt) return i;
    }
    return -1;
}

void MainWindow::pcZug()
{
    if (!m_spielLaeuft || !istPC(m_spieler))
        return;

    int gegner = (m_spieler == 1) ? 2 : 1;

    // 1. selbst gewinnen, wenn moeglich
    int zug = findeGewinnzug(m_spieler);
    // 2. sonst den Gegner blockieren
    if (zug == -1) zug = findeGewinnzug(gegner);
    // 3. sonst die Mitte nehmen
    if (zug == -1 && m_feld[4] == 0) zug = 4;
    // 4. sonst ein zufaelliges freies Feld
    if (zug == -1) {
        QList<int> frei;
        for (int i = 0; i < 9; i++)
            if (m_feld[i] == 0) frei.append(i);
        zug = frei[QRandomGenerator::global()->bounded(frei.size())];
    }

    setzeFeld(zug);
}
