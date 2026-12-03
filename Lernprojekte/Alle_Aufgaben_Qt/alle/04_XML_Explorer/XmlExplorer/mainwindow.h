#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTreeWidgetItem>
#include <QHash>
#include "tinyxml2.h"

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
    // alle per Auto-Connect (Rechtsklick im Designer -> "Slot anzeigen...")
    void on_btnOeffnen_clicked();
    void on_treeWidget_currentItemChanged(QTreeWidgetItem *current, QTreeWidgetItem *previous);
    void on_cbAttribute_currentTextChanged(const QString &name);
    void on_btnAendern_clicked();
    void on_btnSpeichern_clicked();

private:
    Ui::MainWindow *ui;

    tinyxml2::XMLDocument m_doc;     // das geoeffnete XML-Dokument (bleibt offen)
    QString m_pfad;                  // Pfad der geoeffneten Datei

    // Welcher Baum-Eintrag gehoert zu welchem XML-Element?
    QHash<QTreeWidgetItem*, tinyxml2::XMLElement*> m_elemente;

    void fuegeKinderHinzu(tinyxml2::XMLElement *element, QTreeWidgetItem *item);
    tinyxml2::XMLElement *aktuellesElement();
    void zeigeDetails(tinyxml2::XMLElement *element);
};

#endif // MAINWINDOW_H
