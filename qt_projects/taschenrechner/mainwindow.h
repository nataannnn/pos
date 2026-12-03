#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    // Slot für alle Zeichen (0-9, +, -, *, /, (, ), ., ,)
    void onCharacterClicked();

    // Auto-Connect für '=' (der Button im Designer muss 'btnEvaluate' heißen)
    void on_btnEvaluate_clicked();

    // Auto-Connect für 'C' (Löschen)
    void on_btnClear_clicked();

private:
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H