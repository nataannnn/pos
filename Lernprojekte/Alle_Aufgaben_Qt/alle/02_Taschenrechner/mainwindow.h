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
    // Auto-Connect fuer die "Spezial"-Buttons
    void on_btnGleich_clicked();   // =  -> auswerten
    void on_btnC_clicked();        // C  -> alles loeschen
    void on_btnBack_clicked();     // <- -> letztes Zeichen loeschen

private:
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
