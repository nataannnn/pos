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
    // Auto-Connect: on_<objectName>_<signal>()  -> Qt verbindet automatisch
    void on_btnBerechnen_clicked();      // Button "Berechnen"
    void on_lineEdit_returnPressed();    // Enter im Eingabefeld

private:
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
