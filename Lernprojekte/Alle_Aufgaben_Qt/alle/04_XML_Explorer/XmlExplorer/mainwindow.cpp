#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFileDialog>
#include <QFile>
#include <QMessageBox>

using namespace tinyxml2;   // damit wir XMLElement statt tinyxml2::XMLElement schreiben koennen

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->treeWidget->setHeaderLabel("XML-Elemente");
    ui->textDetails->setReadOnly(true);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ================= Datei oeffnen =================
void MainWindow::on_btnOeffnen_clicked()
{
    QString pfad = QFileDialog::getOpenFileName(this, "XML-Datei oeffnen", "",
                                                "XML-Dateien (*.xml);;Alle Dateien (*)");
    if (pfad.isEmpty())
        return;                                    // Abbrechen gedrueckt

    // QString -> const char* (fuer tinyxml2). encodeName passt auch bei Umlauten im Pfad
    XMLError fehler = m_doc.LoadFile(QFile::encodeName(pfad).constData());
    if (fehler != XML_SUCCESS) {
        QMessageBox::warning(this, "Fehler", QString("Datei konnte nicht gelesen werden:\n")
                                             + m_doc.ErrorStr());
        return;
    }
    m_pfad = pfad;

    // alten Baum loeschen
    ui->treeWidget->clear();
    m_elemente.clear();
    ui->textDetails->clear();
    ui->cbAttribute->clear();

    // Wurzel-Element als oberster Eintrag
    XMLElement *wurzel = m_doc.RootElement();
    if (!wurzel) return;

    QTreeWidgetItem *wurzelItem = new QTreeWidgetItem(ui->treeWidget);
    wurzelItem->setText(0, wurzel->Name());
    m_elemente[wurzelItem] = wurzel;

    fuegeKinderHinzu(wurzel, wurzelItem);          // rekursiv alle Kinder
    ui->treeWidget->expandAll();                    // alles aufklappen
    setWindowTitle("XML-Explorer - " + pfad);
}

// ================= Rekursion: Kinder in den Baum =================
// Die Funktion ruft sich fuer jedes Kind SELBST auf -> beliebig tiefe XML-Dateien
void MainWindow::fuegeKinderHinzu(XMLElement *element, QTreeWidgetItem *item)
{
    for (XMLElement *kind = element->FirstChildElement();
         kind != nullptr;
         kind = kind->NextSiblingElement())
    {
        QTreeWidgetItem *kindItem = new QTreeWidgetItem(item);   // item = Eltern-Eintrag
        kindItem->setText(0, kind->Name());
        m_elemente[kindItem] = kind;

        fuegeKinderHinzu(kind, kindItem);                        // REKURSION
    }
}

XMLElement *MainWindow::aktuellesElement()
{
    QTreeWidgetItem *item = ui->treeWidget->currentItem();
    if (!item) return nullptr;
    return m_elemente.value(item, nullptr);
}

// ================= Auswahl im Baum geaendert =================
void MainWindow::on_treeWidget_currentItemChanged(QTreeWidgetItem *current, QTreeWidgetItem *)
{
    if (!current) return;
    XMLElement *element = m_elemente.value(current, nullptr);
    if (!element) return;

    zeigeDetails(element);

    // Erweiterung: Attribute in die ComboBox
    ui->cbAttribute->clear();
    for (const XMLAttribute *a = element->FirstAttribute(); a != nullptr; a = a->Next())
        ui->cbAttribute->addItem(a->Name());
}

void MainWindow::zeigeDetails(XMLElement *element)
{
    QString text = "Element: " + QString(element->Name()) + "\n\n";

    text += "Attribute:\n";
    const XMLAttribute *a = element->FirstAttribute();
    if (!a) text += "  (keine)\n";
    for (; a != nullptr; a = a->Next())
        text += "  " + QString(a->Name()) + " = " + QString::fromUtf8(a->Value()) + "\n";

    // GetText() gibt nullptr zurueck, wenn das Element keinen Text hat -> pruefen!
    const char *inhalt = element->GetText();
    if (inhalt)
        text += "\nInhalt:\n  " + QString::fromUtf8(inhalt);

    ui->textDetails->setPlainText(text);
}

// ================= Erweiterung: Attribut aendern =================
void MainWindow::on_cbAttribute_currentTextChanged(const QString &name)
{
    XMLElement *element = aktuellesElement();
    if (!element || name.isEmpty()) {
        ui->lineEditWert->clear();
        return;
    }
    const char *wert = element->Attribute(name.toUtf8().constData());
    ui->lineEditWert->setText(wert ? QString::fromUtf8(wert) : "");
}

void MainWindow::on_btnAendern_clicked()
{
    XMLElement *element = aktuellesElement();
    QString name = ui->cbAttribute->currentText();
    if (!element || name.isEmpty()) {
        QMessageBox::warning(this, "Fehler", "Bitte zuerst ein Element und ein Attribut waehlen!");
        return;
    }

    element->SetAttribute(name.toUtf8().constData(),
                          ui->lineEditWert->text().toUtf8().constData());
    zeigeDetails(element);      // Anzeige aktualisieren
}

void MainWindow::on_btnSpeichern_clicked()
{
    if (m_pfad.isEmpty()) {
        QMessageBox::warning(this, "Fehler", "Es ist keine Datei geoeffnet!");
        return;
    }
    QString pfad = QFileDialog::getSaveFileName(this, "XML speichern", m_pfad,
                                                "XML-Dateien (*.xml)");
    if (pfad.isEmpty()) return;

    if (m_doc.SaveFile(QFile::encodeName(pfad).constData()) != XML_SUCCESS)
        QMessageBox::warning(this, "Fehler", "Speichern fehlgeschlagen!");
    else
        QMessageBox::information(this, "Gespeichert", "Datei wurde gespeichert.");
}
