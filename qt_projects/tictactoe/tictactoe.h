#ifndef TICTACTOE_H
#define TICTACTOE_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class TicTacToe;
}
QT_END_NAMESPACE

class TicTacToe : public QMainWindow
{
    Q_OBJECT

public:
    explicit TicTacToe(QWidget *parent = nullptr);
    ~TicTacToe() override;

private slots:
    void on_startb_clicked();
    void onGridButtonClicked();
    bool WinCheck(int player);
    void ComputerGame();
private:
    Ui::TicTacToe *ui;
};
#endif // TICTACTOE_H
