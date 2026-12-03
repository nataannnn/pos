#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QList>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnStart_clicked();      // Auto-Connect: Start-Button
    void pcZug();                    // Computer macht einen Zug

private:
    Ui::MainWindow *ui;

    QList<QPushButton*> m_buttons;   // die 9 Felder als Liste -> Index 0..8
    int  m_feld[9];                  // 0 = leer, 1 = Spieler 1 (Kreuz), 2 = Spieler 2 (Stern)
    int  m_spieler = 1;              // wer ist gerade dran (1 oder 2)
    bool m_spielLaeuft = false;

    void feldGeklickt(int index);    // Mensch klickt auf ein Feld
    void setzeFeld(int index);       // Zeichen setzen + Gewinner pruefen + Spieler wechseln
    void naechsterZug();             // Status anzeigen, ggf. PC ziehen lassen
    int  pruefeGewinner();           // 0 = noch keiner, 1/2 = Gewinner, 3 = unentschieden
    bool istPC(int spieler);         // steht in der ComboBox "PC"?
    int  findeGewinnzug(int spieler);// Feld, mit dem "spieler" sofort gewinnt (-1 = keins)
};

#endif // MAINWINDOW_H
