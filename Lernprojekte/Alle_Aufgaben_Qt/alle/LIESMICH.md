# Alle Übungsaufgaben – fertige Qt-Creator-Projekte (qmake)

Öffnen: Qt Creator → Datei → Datei oder Projekt öffnen → die **.pro** Datei wählen → Kit "MinGW 64-bit" → Konfigurieren.

| Ordner | Aufgabe | Was du daraus kopieren kannst |
|---|---|---|
| 01_UPN_Rechner | UPN-Rechner | `split`, `QStack` push/pop, `toDouble(&ok)`, Enter-Taste (`returnPressed`), MessageBox |
| 02_Taschenrechner | Taschenrechner + exprtk | viele Buttons → **ein** Lambda-`connect`, Header-only Bibliothek, `QMAKE_CXXFLAGS` (bigobj), `replace(",", ".")` |
| 03_TicTacToe | TicTacToe + PC-Gegner | Icons auf Buttons, `.qrc`, ComboBox, `QRandomGenerator`, Gewinnprüfung, `QTimer::singleShot` |
| 04_XML_Explorer | XML-Explorer + tinyxml2 | Bibliothek **dynamisch + statisch**, `QFileDialog`, `QTreeWidget` + **Rekursion**, Attribute ändern + speichern |
| 05_Formen_Zeichnen | Formen | eigenes Widget mit `paintEvent`, `QPainter`, `drawRect/Ellipse/Polygon`, Polygon + Stern mit **sin/cos** |
| 06_PA1_BigNumber | deine PA1 | statische + dynamische Bibliothek, Tabelle, Überlauf qint8/16/32, Icons |

## Reihenfolge beim Bauen (Projekte mit Bibliothek)
**04_XML_Explorer:**
1. `TinyXml2Shared` öffnen → qmake ausführen → bauen 🔨
2. `tinyxml2.dll` + `libtinyxml2.a` aus `build/.../debug/` nach `XmlExplorer/lib/shared/` kopieren
3. `XmlExplorer` öffnen → bauen → `tinyxml2.dll` neben `XmlExplorer.exe` kopieren → starten
4. Statisch: `TinyXml2Static` bauen → `libtinyxml2.a` nach `XmlExplorer/lib/static/` → in `XmlExplorer.pro` Variante B aktivieren
5. Testen mit `XmlExplorer/beispiel.xml`

**06_PA1_BigNumber:** siehe `ANLEITUNG.md` im Ordner.

## Die wichtigsten Muster (kommen überall vor)
```cpp
// Text lesen / schreiben
QString t = ui->lineEdit->text();            ui->label->setText("Hallo");
int x = t.toInt(&ok);                        QString s = QString::number(3.14, 'f', 2);

// Fehlermeldung / Info / Ja-Nein
QMessageBox::warning(this, "Fehler", "Text");
QMessageBox::information(this, "Info", "Text");
if (QMessageBox::question(this, "Frage", "Sicher?") == QMessageBox::Yes) { ... }

// Zufall: 1..6 (obere Grenze exklusiv!)
int w = QRandomGenerator::global()->bounded(1, 7);

// Viele Buttons -> ein Code
for (QPushButton *b : {ui->btn1, ui->btn2}) connect(b, &QPushButton::clicked, this, [=]() { ... });

// Datei-Dialog
QString pfad = QFileDialog::getOpenFileName(this, "Öffnen", "", "*.xml");

// Tabelle: neue Zeile
int r = ui->tableWidget->rowCount();  ui->tableWidget->insertRow(r);
ui->tableWidget->setItem(r, 0, new QTableWidgetItem(QIcon(":/icons/check.png"), "Text"));
ui->tableWidget->setRowCount(0);   // alles leeren (NICHT clear()!)

// Umwandlungen
std::string s = qs.toStdString();    QString qs = QString::fromStdString(s);
const char *c = qs.toUtf8().constData();   // nur direkt als Argument verwenden!
```
