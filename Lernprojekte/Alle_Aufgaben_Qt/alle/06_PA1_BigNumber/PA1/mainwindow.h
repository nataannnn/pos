#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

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
    // Auto-Connect: on_<objectName>_<signal>()
    void on_btnPlus_clicked();
    void on_btnMinus_clicked();
    void on_btnMal_clicked();
    void on_btnDurch_clicked();

private:
    Ui::MainWindow *ui;

    void berechne(char op);   // eine Funktion fuer alle 4 Buttons
    void setzeZelle(int row, int col, const QString &text, bool korrekt);
};

#endif // MAINWINDOW_H
