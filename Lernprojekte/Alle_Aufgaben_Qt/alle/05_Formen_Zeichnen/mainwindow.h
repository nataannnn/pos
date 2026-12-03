#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "zeichenflaeche.h"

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
    void on_cbForm_currentTextChanged(const QString &form);   // Auto-Connect
    void on_spinEcken_valueChanged(int ecken);                 // Auto-Connect

private:
    Ui::MainWindow *ui;
    Zeichenflaeche *m_flaeche;      // unser eigenes Zeichen-Widget
};

#endif // MAINWINDOW_H
