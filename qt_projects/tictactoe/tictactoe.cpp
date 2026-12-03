#include "tictactoe.h"
#include "./ui_tictactoe.h"
#include <QMessageBox>
#include <QRandomGenerator>
#include <QDebug>

TicTacToe::TicTacToe(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::TicTacToe)
{
    ui->setupUi(this);
}

TicTacToe::~TicTacToe()
{
    delete ui;
}

// --- Globale Variablen (besser wäre es in der tictactoe.h, aber so klappt es auch) ---
int currentPlayer = 1;      // Wer ist gerade dran? (1 oder 2)
int computerPlayerId = 0;   // 0 = Mensch vs Mensch. 1 = PC ist Spieler 1. 2 = PC ist Spieler 2.
int counter = 0;            // Zählt die Züge (bei 9 ist Unentschieden)
QList<int> board(9);        // Das unsichtbare Spielfeld (0 = leer, 1 = P1, 2 = P2)
bool gameActive = false;    // Verhindert Klicks nach Spielende


void TicTacToe::on_startb_clicked()
{
    // 1. Alles auf Null setzen
    for (int a = 0; a < 9; ++a) board[a] = 0;
    counter = 0;
    gameActive = true;

    // 2. Buttons zurücksetzen
    QList<QPushButton*> btnlist = {ui->b1, ui->b2, ui->b3, ui->b4, ui->b5, ui->b6, ui->b7, ui->b8, ui->b9 };
    for (QPushButton* btn : btnlist) {
        btn->setEnabled(true);
        btn->setIconSize(QSize(100, 100));
        btn->setIcon(QIcon("C:/Users/gamer/qt_projects/tictactoe/leer.png"));
        btn->disconnect();
        connect(btn, &QPushButton::clicked, this, &TicTacToe::onGridButtonClicked);
    }

    // 3. Modus herausfinden: Wer ist der Computer?
    if (ui->cb1->currentText() == "Computer") {
        computerPlayerId = 1;
    } else if (ui->cb2->currentText() == "Computer") {
        computerPlayerId = 2;
    } else {
        computerPlayerId = 0; // Beide sind Menschen
    }

    // 4. Wer fängt an?
    currentPlayer = QRandomGenerator::global()->bounded(1, 3);
    QMessageBox::information(this, "Auswahl", "Spieler " + QString::number(currentPlayer) + " beginnt!");

    // 5. Falls der PC anfangen darf, muss er direkt seinen Zug machen!
    if (computerPlayerId == currentPlayer) {
        ComputerGame();
    }
}


void TicTacToe::onGridButtonClicked()
{
    if (!gameActive) return; // Wenn Spiel vorbei, nichts mehr tun

    QPushButton* clickedBtn = qobject_cast<QPushButton*>(sender());
    if (!clickedBtn) return;

    QList<QPushButton*> btnlist = {ui->b1, ui->b2, ui->b3, ui->b4, ui->b5, ui->b6, ui->b7, ui->b8, ui->b9 };
    int index = btnlist.indexOf(clickedBtn);

    // --- ZUG DES MENSCHEN AUSFÜHREN ---
    board[index] = currentPlayer; // Speichern

    if (currentPlayer == 1) {
        clickedBtn->setIcon(QIcon("C:/Users/gamer/qt_projects/tictactoe/stern.png"));
    } else {
        clickedBtn->setIcon(QIcon("C:/Users/gamer/qt_projects/tictactoe/kreuz.png"));
    }

    clickedBtn->setEnabled(false);
    counter++;

    // Hat der Mensch gewonnen?
    if (WinCheck(currentPlayer)) {
        QMessageBox::information(this, "GEWONNEN!!", "Spieler " + QString::number(currentPlayer) + " hat das Spiel gewonnen!");
        gameActive = false;
        return; // Spiel stoppen
    }

    if (counter == 9) {
        QMessageBox::information(this, "Unentschieden", "Unentschieden! Keiner hat gewonnen.");
        gameActive = false;
        return;
    }

    // --- SPIELER WECHSELN ---
    currentPlayer = (currentPlayer == 1) ? 2 : 1;

    // --- IST JETZT DER COMPUTER DRAN? ---
    if (gameActive && currentPlayer == computerPlayerId) {
        ComputerGame();
    }
}


void TicTacToe::ComputerGame()
{
    if (!gameActive) return;

    QList<QPushButton*> btnlist = {ui->b1, ui->b2, ui->b3, ui->b4, ui->b5, ui->b6, ui->b7, ui->b8, ui->b9 };

    // 1. Freies Feld suchen
    bool taken = true;
    int randomchoice = 0;

    while (taken) {
        randomchoice = QRandomGenerator::global()->bounded(0, 9);
        if (board[randomchoice] == 0) {
            taken = false; // Freies Feld gefunden!
        }
    }

    // 2. PC-Zug ausführen
    board[randomchoice] = currentPlayer;
    QPushButton* clickedBtn = btnlist[randomchoice];

    if (currentPlayer == 1) {
        clickedBtn->setIcon(QIcon("C:/Users/gamer/qt_projects/tictactoe/stern.png"));
    } else {
        clickedBtn->setIcon(QIcon("C:/Users/gamer/qt_projects/tictactoe/kreuz.png"));
    }

    clickedBtn->setEnabled(false);
    counter++;

    // 3. Hat der PC gewonnen? (WICHTIG!)
    if (WinCheck(currentPlayer)) {
        QMessageBox::information(this, "GEWONNEN!!", "Der Computer (Spieler " + QString::number(currentPlayer) + ") hat gewonnen!");
        gameActive = false;
        return;
    }

    if (counter == 9) {
        QMessageBox::information(this, "Unentschieden", "Unentschieden! Keiner hat gewonnen.");
        gameActive = false;
        return;
    }

    // 4. Wieder an den Menschen übergeben
    currentPlayer = (currentPlayer == 1) ? 2 : 1;
}


bool TicTacToe::WinCheck(int player)
{
    if (board[0] == player && board[1] == player && board[2] == player) return true;
    if (board[3] == player && board[4] == player && board[5] == player) return true;
    if (board[6] == player && board[7] == player && board[8] == player) return true;

    if (board[0] == player && board[3] == player && board[6] == player) return true;
    if (board[1] == player && board[4] == player && board[7] == player) return true;
    if (board[2] == player && board[5] == player && board[8] == player) return true;

    if (board[0] == player && board[4] == player && board[8] == player) return true;
    if (board[2] == player && board[4] == player && board[6] == player) return true;

    return false;
}