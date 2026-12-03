# 🧾 SPICKZETTEL Qt / C++ – Praktische Arbeit

> Mit **Strg+F** suchen! Stichworte: `TABELLE`, `BIBLIOTHEK`, `DLL`, `ICON`, `ZUFALL`, `DATEI`, `ZEICHNEN`, `FEHLER` …

---

## 0. ⏱️ ABLAUF IN DER PA (Reihenfolge = Punkte sichern)

1. Ordner `PA2_Nachname_Vorname` anlegen → **alle Projekte da hinein**
2. GUI-Projekt anlegen + GUI bauen (mit Layouts!) → **Header der Tabelle nicht vergessen**
3. Rechnen + Labels befüllen
4. Tabelle (insertRow!)
5. Statische Bibliothek → kopieren → einbinden
6. Icons (.qrc)
7. Dynamische Bibliothek
8. Extras
9. **Vor der Abgabe:** alle `build`-Ordner löschen (die Kopien in `lib/` bleiben!) → zippen

**Nach JEDER Änderung an einer `.pro`: Rechtsklick aufs Projekt → „qmake ausführen“ → dann 🔨 bauen**

**Fehlermeldungen immer mit normalem Text, z. B. „Bitte eine gültige Zahl eingeben!“**

---

## 1. PROJEKT ANLEGEN

| Was | Qt Creator |
|---|---|
| GUI-Programm | Neues Projekt → **Qt Widgets Application** → Build-System **qmake** → `QMainWindow` |
| Statische Bibliothek | Neues Projekt → **Library → C++ Library** → Typ **Statically Linked Library** → qmake |
| Dynamische Bibliothek | Neues Projekt → **Library → C++ Library** → Typ **Shared Library** → qmake |

✅ Kontrolle: Links im Projektbaum muss eine **`.pro`** stehen (keine `CMakeLists.txt`).

**Dateien zum Projekt hinzufügen:** Rechtsklick aufs Projekt → **„Vorhandene Dateien hinzufügen…“**. Wenn du sie nur in den Ordner kopierst, reicht das nicht!

**Ungewollte Dateien:** Rechtsklick → „Entfernen…“

### Grund-`.pro` (GUI)
```
QT += core gui widgets
CONFIG += c++17

SOURCES += main.cpp mainwindow.cpp
HEADERS += mainwindow.h
FORMS   += mainwindow.ui

RESOURCES += resources.qrc          # wenn Bilder/Icons
```

---

## 2. DESIGNER, LAYOUTS, SLOTS

### Widgets (links in der Liste)
| Brauche ich | Widget | Bereich |
|---|---|---|
| Eingabe 1 Zeile | **Line Edit** | Input Widgets |
| Nur anzeigen (nicht editierbar) | **Label** | Display Widgets |
| Mehrzeiliger Text | **Plain Text Edit** (readOnly anhaken) | Input Widgets |
| Auswahl-Liste | **Combo Box** | Input Widgets |
| Zahl mit Pfeilen | **Spin Box** | Input Widgets |
| Tabelle | **Table Widget** | Item Widgets |
| Baum | **Tree Widget** | Item Widgets |

**objectName** immer sinnvoll setzen (rechts im Eigenschaften-Fenster): `lineEditA`, `btnPlus`, `lblErgebnis` …

### Layouts (damit das Fenster mitskaliert)
1. Widgets einer Zeile markieren → Rechtsklick → **Layout → Horizontal anordnen**
2. Am Ende: auf eine **leere Stelle im Fenster** klicken → Rechtsklick → **Layout → Vertikal anordnen** (bzw. im Raster)
3. Spaltenbreite im Grid: Layout anklicken → `layoutColumnStretch` = `1,2,1,2`
4. Breite in einer HBox: `layoutStretch` = `1,2,1,2`

### Slots – Auto-Connect
Rechtsklick auf Widget → **„Slot anzeigen…“** → Signal wählen → Qt erzeugt:
```cpp
void MainWindow::on_btnBerechnen_clicked()        // Button
void MainWindow::on_lineEdit_returnPressed()      // ENTER im LineEdit
void MainWindow::on_comboBox_currentTextChanged(const QString &text)
void MainWindow::on_spinBox_valueChanged(int wert)
void MainWindow::on_treeWidget_currentItemChanged(QTreeWidgetItem *current, QTreeWidgetItem *previous)
```
Schema: `on_<objectName>_<signal>()`, und es muss in der `.h` unter `private slots:` stehen.

### Enter-Taste = Button
```cpp
void MainWindow::on_lineEdit_returnPressed() { on_btnBerechnen_clicked(); }
```
⚠️ `setDefault(true)` funktioniert im MainWindow **nicht**!

### Viele Buttons → EIN Code (Lambda)
```cpp
// im Konstruktor nach setupUi:
QList<QPushButton*> buttons = { ui->btn0, ui->btn1, ui->btn2 };
for (QPushButton *btn : buttons) {
    connect(btn, &QPushButton::clicked, this, [=]() {
        ui->lineEdit->setText(ui->lineEdit->text() + btn->text());
    });
}

// mit Index (z. B. TicTacToe-Felder):
for (int i = 0; i < 9; i++)
    connect(m_buttons[i], &QPushButton::clicked, this, [=]() { feldGeklickt(i); });
```

### 4 Buttons → 1 Funktion
```cpp
void MainWindow::on_btnPlus_clicked()  { berechne('+'); }
void MainWindow::on_btnMinus_clicked() { berechne('-'); }
// .h unter private:   void berechne(char op);
```

---

## 3. TEXT ↔ ZAHLEN (Umwandlungen)

| Von → Nach | Code |
|---|---|
| LineEdit → QString | `QString t = ui->lineEdit->text().trimmed();` |
| QString → int | `int x = t.toInt(&ok);` |
| QString → qint64 | `qint64 x = t.toLongLong(&ok);` ⚠️ `toLong()` ist unter Windows nur 32 Bit! |
| QString → double | `double d = t.toDouble(&ok);` |
| QString → float | `float f = t.toFloat(&ok);` |
| Zahl → QString | `QString::number(x)` |
| double mit 10 Nachkommastellen | `QString::number(d, 'f', 10)` |
| QString → std::string | `t.toStdString()` |
| std::string → QString | `QString::fromStdString(s)` |
| QString → const char* | `t.toUtf8().constData()` ⚠️ nur **direkt als Argument** verwenden |
| Pfad → const char* | `QFile::encodeName(pfad).constData()` |
| const char* → QString | `QString::fromUtf8(c)` oder `QString(c)` |
| QString → 1 char | `t.at(0).toLatin1()` |
| char → QString | `QString(QChar(c))` |
| Text anzeigen | `ui->label->setText(...)` |
| Text anhängen | `ui->lineEdit->setText(ui->lineEdit->text() + "5");` |
| Text formatieren | `QString("Spieler %1 hat %2 Punkte").arg(nr).arg(punkte)` |

⚠️ **`char + char` ist eine ZAHL!** `op + op` → 86. Für Text immer `QString` verwenden.

---

## 4. MESSAGEBOX

```cpp
#include <QMessageBox>

QMessageBox::warning(this, "Fehler", "Bitte eine gültige Zahl eingeben!");
QMessageBox::information(this, "Info", "Spieler 1 beginnt!");
QMessageBox::critical(this, "Fehler", "Schwerer Fehler");

// Ja / Nein
if (QMessageBox::question(this, "Frage", "Wirklich alles löschen?")
        == QMessageBox::Yes) {
    // Ja gedrückt
}
```
**Nach einer Fehlermeldung fast immer `return;`!**

---

## 5. EINGABE PRÜFEN (Fehlerbehandlung)

```cpp
QString textA = ui->lineEditA->text().trimmed();
bool ok;
qint64 a = textA.toLongLong(&ok);
if (!ok) {
    QMessageBox::warning(this, "Fehler", "A ist keine gültige Zahl!");
    return;
}
if (op == '/' && b == 0) {
    QMessageBox::warning(this, "Fehler", "Division durch 0!");
    return;
}
```

### Bruch „3/4“ selbst zerlegen
```cpp
QStringList teile = text.split('/');
if (teile.size() != 2) { /* Fehler */ return; }
bool ok1, ok2;
int zaehler = teile[0].trimmed().toInt(&ok1);
int nenner  = teile[1].trimmed().toInt(&ok2);
if (!ok1 || !ok2) { /* keine Zahl */ return; }
if (nenner == 0)  { /* Nenner 0 */ return; }
```

---

## 6. DATENTYPEN & ÜBERLAUF

| Typ | Bereich |
|---|---|
| `qint8` | -128 … 127 |
| `quint8` | 0 … 255 |
| `qint16` | -32 768 … 32 767 |
| `quint16` | 0 … 65 535 |
| `qint32` | ca. ±2,1 Milliarden |
| `qint64` | ca. ±9,2 Trillionen |
| `float` | ~7 Stellen genau |
| `double` | ~15 Stellen genau |

### Im jeweiligen Typ rechnen (= Überlauf sichtbar machen)
```cpp
qint64 a = textA.toLongLong();
qint64 b = textB.toLongLong();

qint8  a8  = a,  b8  = b;      // HIER läuft es über (111111 → 7)
qint16 a16 = a,  b16 = b;
qint32 a32 = a,  b32 = b;

qint8  r8  = a8  * b8;
qint16 r16 = a16 * b16;
qint32 r32 = a32 * b32;
// 111111 * 123456 → qint8: -64 | qint16: -20544 | qint32: 832417728 | echt: 13717319616
```
⚠️ **Division:** `qint8(256)` ist **0** → vorher prüfen: `r8 = (b8 != 0) ? a8 / b8 : 0;`

### float vs. double
```cpp
float  f = (float)z1 / n1 + (float)z2 / n2;
double d = (double)z1 / n1 + (double)z2 / n2;
bool floatOk  = ((double)f == exakt);    // 1/3 → float ungenau → false
bool doubleOk = (d == exakt);            // 0.1 + 0.2 != 0.3 → auch false!
```

---

## 7. TABELLE (QTableWidget)

```cpp
// ---- im Konstruktor (einmal) ----
ui->tableWidget->setColumnCount(6);
ui->tableWidget->setHorizontalHeaderLabels({"A", "B", "qint8", "qint16", "qint32", "BigNumber"});
ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);   // nicht editierbar
ui->tableWidget->horizontalHeader()->setStretchLastSection(true);       // optional

// ---- bei jeder Berechnung: NEUE ZEILE ----
int row = ui->tableWidget->rowCount();
ui->tableWidget->insertRow(row);                              // ⚠️ ZEILE ANLEGEN!
ui->tableWidget->setItem(row, 0, new QTableWidgetItem(textA));
ui->tableWidget->setItem(row, 1, new QTableWidgetItem(textB));
ui->tableWidget->setItem(row, 2, new QTableWidgetItem(QString::number(r8)));
ui->tableWidget->scrollToBottom();                            // neueste Zeile sichtbar

// ---- auslesen ----
QString t = ui->tableWidget->item(row, 0)->text();

// ---- alles leeren ----
ui->tableWidget->setRowCount(0);      // ✅ Zeilen weg, Header bleiben
// ui->tableWidget->clear();          // ❌ löscht auch die Header, die Zeilen bleiben → Absturz beim Auslesen
```
Header gehen auch im Designer: Doppelklick auf die Tabelle → Spalten hinzufügen.

---

## 8. COMBOBOX, SPINBOX, LABEL-BILD

```cpp
// ComboBox befüllen (im Konstruktor)
ui->comboBox->addItems({"+", "-", "*", "/"});
ui->comboBox->addItem("Mensch");

QString op  = ui->comboBox->currentText();      // gewählter Text
int index   = ui->comboBox->currentIndex();     // 0, 1, 2 …
ui->comboBox->setCurrentIndex(2);
ui->comboBox->setCurrentText("*");
ui->comboBox->clear();

// SpinBox
ui->spinBox->setRange(3, 12);
int n = ui->spinBox->value();

// Bild in Label
ui->label->setPixmap(QPixmap(":/bilder/foto.png"));
ui->label->setScaledContents(true);
```

---

## 9. ICONS & BILDER (.qrc)

1. Bilder in den **Projektordner** kopieren
2. Rechtsklick aufs Projekt → **Hinzufügen → Qt → Qt Resource File** → `resources`
3. In der .qrc: **Präfix hinzufügen** `/icons` → **Dateien hinzufügen** → **Strg+S**
4. **qmake ausführen**

```xml
<RCC>
    <qresource prefix="/icons">
        <file>check.png</file>
        <file>alert.png</file>
    </qresource>
</RCC>
```
Pfad im Code: **`:/icons/check.png`** (Präfix + Dateiname). Rechtsklick auf das Bild in der .qrc → „Pfad kopieren“.

```cpp
QIcon ok(":/icons/check.png");
QIcon fehler(":/icons/alert.png");

// Tabelle: Icon + Text
ui->tableWidget->setItem(row, 2, new QTableWidgetItem(s8 == sBig ? ok : fehler, s8));

// mit if
QTableWidgetItem *item = new QTableWidgetItem(s8);
if (korrekt) item->setIcon(ok); else item->setIcon(fehler);
ui->tableWidget->setItem(row, 2, item);

// kein Icon = leeres Icon
QIcon leer;     // oder QIcon()

// Button
ui->pushButton->setIcon(QIcon(":/bilder/kreuz.png"));
ui->pushButton->setIconSize(QSize(80, 80));
```
| Klasse | Für |
|---|---|
| `QIcon` | Buttons, Tabellenzellen, ComboBox-Einträge |
| `QPixmap` | Bild in einem QLabel / zum Draufzeichnen |

⚠️ Die Icons werden nicht angezeigt? Dann prüf: den Pfad mit Präfix, ob qmake ausgeführt wurde, und **zu viele Klammern** `new QTableWidgetItem((icon, text))` → der Komma-Operator wirft das Icon weg!

---

## 10. ZUFALL & TIMER

```cpp
#include <QRandomGenerator>
int w = QRandomGenerator::global()->bounded(1, 7);    // 1..6  (obere Grenze NICHT dabei!)
int i = QRandomGenerator::global()->bounded(4);       // 0..3
int spieler = QRandomGenerator::global()->bounded(1, 3);   // 1 oder 2

#include <QTimer>
QTimer::singleShot(400, this, &MainWindow::pcZug);    // in 400 ms einmal aufrufen
```

---

## 11. 📚 BIBLIOTHEKEN (das Wichtigste!)

| Art | Datei | Code steckt … | Extra |
|---|---|---|---|
| **Statisch** | `libX.a` (MSVC: `X.lib`) | **in** der .exe | nichts |
| **Dynamisch** | `X.dll` + `libX.a` (Import-Lib) | in der .dll | **DLL neben die .exe!** Export-Makro |
| **Header-only** | nur `.h`/`.hpp` (exprtk) | im Header | nur `#include` |

### A) STATISCHE Bibliothek bauen
```
# BigNumber.pro
QT -= gui
TEMPLATE = lib
CONFIG += staticlib          # ← DAS macht sie statisch
CONFIG += c++17

SOURCES += bignumber.cpp
HEADERS += bignumber.h
```
- Die Angabe-Dateien in den Ordner → **„Vorhandene Dateien hinzufügen“**, generierte leere Dateien entfernen
- qmake → 🔨 (nicht ▶️!) → `build/Desktop_Qt_..._Debug/debug/libBigNumber.a`

### B) DYNAMISCHE Bibliothek bauen
```
# SharedBigNumbers.pro
QT -= gui
TEMPLATE = lib               # KEIN staticlib
DEFINES += SHAREDBIGNUMBERS_LIBRARY
CONFIG += c++17

SOURCES += bignumber.cpp
HEADERS += SharedBigNumbers_global.h bignumber.h
```
```cpp
// SharedBigNumbers_global.h  (Qt erzeugt die automatisch)
#include <QtCore/qglobal.h>
#if defined(SHAREDBIGNUMBERS_LIBRARY)
#  define SHAREDBIGNUMBERS_EXPORT Q_DECL_EXPORT     // beim Bauen der DLL
#else
#  define SHAREDBIGNUMBERS_EXPORT Q_DECL_IMPORT     // im Programm
#endif
```
```cpp
// bignumber.h  ← DIESE 2 ÄNDERUNGEN sind die Aufgabe!
#include "SharedBigNumbers_global.h"
class SHAREDBIGNUMBERS_EXPORT BigNumber {
```
⚠️ Den Makro-Namen genau aus der `_global.h` abschreiben!
⚠️ **Mehrere Klassen** in der Bibliothek? → **jede** Klasse bekommt das Makro.
Ergebnis: `SharedBigNumbers.dll` + `libSharedBigNumbers.a`

💡 **tinyxml2** hat das Makro schon eingebaut: in der Bibliothek `DEFINES += TINYXML2_EXPORT`, im Programm `DEFINES += TINYXML2_IMPORT`.

### C) EINBINDEN ins GUI-Projekt
1. Im GUI-Projekt die Ordner `lib/static` bzw. `lib/shared` anlegen
2. **KOPIEREN** (nicht auf build zeigen!):
   - statisch: `libBigNumber.a` + `bignumber.h`
   - dynamisch: `SharedBigNumbers.dll` + `libSharedBigNumbers.a` + `bignumber.h` (die **geänderte**!) + `SharedBigNumbers_global.h`
3. `.pro`:
```
# statisch
INCLUDEPATH += $$PWD/lib/static
LIBS        += -L$$PWD/lib/static -lBigNumber

# dynamisch (statisch auskommentieren mit #)
#INCLUDEPATH += $$PWD/lib/shared
#LIBS        += -L$$PWD/lib/shared -lSharedBigNumbers
```
`-L` = Ordner, `-l` = Name **ohne** `lib` und **ohne** `.a`

4. qmake → 🔨 → `#include "bignumber.h"`
5. Bei dynamisch: **`.dll` neben die `.exe`** kopieren (`GUI/build/.../debug/`)

### ⚠️ DLL-FALLE: Operatoren
`friend`-Operatoren (`+ - * / == <<`) werden **nicht exportiert** → `undefined reference to operator==`

| ❌ | ✅ |
|---|---|
| `a + b` | `a.add(b)` |
| `a - b` | `a.subtract(b)` |
| `a * b` | `a.multiply(b)` |
| `a / b` | `a.divide(b)` |
| `a == b` | `a.equals(b)` oder als QString vergleichen |

### Statisch vs. dynamisch (erklären können)
- **Statisch:** Der Code wird in die exe **eingebacken**. Die exe ist größer und läuft alleine. Wenn sich die Bibliothek ändert, musst du die exe neu bauen.
- **Dynamisch:** Der Code wird **beim Start nachgeladen**. Die exe ist kleiner, aber die DLL muss daneben liegen. Du kannst die DLL austauschen, ohne die exe neu zu bauen, und mehrere Programme können sich eine DLL teilen.

---

## 12. KLASSEN AUS DER BIBLIOTHEK BENUTZEN

### BigNumber
```cpp
BigNumber bigA(ui->lineEditA->text().toStdString());   // Text → BigNumber
BigNumber bigB(textB.toStdString());
BigNumber r(0LL);                                      // 0LL! (long long)

r = bigA.add(bigB);   // subtract / multiply / divide
QString s = QString::fromStdString(r.getString());     // BigNumber → Text
ui->lblBigNumber->setText(s);

// Vergleich mit qint8 → als TEXT:
bool korrekt = (QString::number(r8) == s);
```

### Fraction (Bruch)
```cpp
Fraction fa(textA.toStdString());   // "3/4"
Fraction fb(1, 2);                  // Zähler, Nenner
Fraction r = fa.add(fb);            // subtract / multiply / divide
QString s = QString::fromStdString(r.toString());   // "5/4"
double  d = r.toDouble();                           // 1.25
```

### try / catch (Bibliothek wirft Fehler)
```cpp
#include <stdexcept>
try {
    Fraction fa(textA.toStdString());
    Fraction fb(textB.toStdString());
    Fraction r = fa.divide(fb);
    // ... anzeigen ...
}
catch (const std::exception &e) {
    QMessageBox::warning(this, "Fehler", e.what());
    return;
}
```

### Eine Methode zur Bibliothek HINZUFÜGEN
```cpp
// .h  (in der Klasse, unter public:)
BigNumber modulo(BigNumber other);

// .cpp
BigNumber BigNumber::modulo(BigNumber other) {
    BigNumber q = this->divide(other);
    return this->subtract(q.multiply(other));
}
```
→ die Bibliothek **neu bauen** → `.a`/`.dll` **und die .h** neu ins GUI-Projekt kopieren → GUI neu bauen

---

## 13. SPLIT, QSTACK, UPN

```cpp
QStringList teile = text.split(' ', Qt::SkipEmptyParts);   // "3 4 +" → ["3","4","+"]
for (const QString &t : teile) { ... }

#include <QStack>
QStack<double> stack;
stack.push(5);
double oben = stack.pop();     // nimmt das oberste
stack.size();  stack.isEmpty();  stack.top();
```
### UPN-Kern
```cpp
for (const QString &t : teile) {
    bool ok;
    double zahl = t.toDouble(&ok);
    if (ok) { stack.push(zahl); continue; }
    if (stack.size() < 2) { /* Fehler */ return; }
    double b = stack.pop();       // ZUERST b (oben)!
    double a = stack.pop();
    if      (t == "+") stack.push(a + b);
    else if (t == "-") stack.push(a - b);
    else if (t == "*") stack.push(a * b);
    else if (t == "/") { if (b == 0) { /* Fehler */ return; } stack.push(a / b); }
    else { /* unbekanntes Zeichen */ return; }
}
if (stack.size() != 1) { /* Fehler */ return; }
ui->lblErgebnis->setText(QString::number(stack.pop()));
```
Test: `3 4 5 * +` → 23 · `5 3 -` → 2

---

## 14. EXPRTK (Taschenrechner, header-only)

```
# .pro
win32-g++:   QMAKE_CXXFLAGS += -m64 -Wa,-mbig-obj      # MinGW
win32-msvc*: QMAKE_CXXFLAGS += -bigobj                 # Visual Studio
```
```cpp
#define exprtk_disable_enhanced_features   // MinGW, VOR dem include
#include "exprtk.hpp"
#include <cmath>

exprtk::expression<double> expression;
exprtk::parser<double> parser;
QString formel = ui->lineEdit->text().replace(",", ".");   // Komma → Punkt
if (!parser.compile(formel.toStdString(), expression)) {
    QMessageBox::warning(this, "Fehler", "Ungültige Formel");
    return;
}
double r = expression.value();
if (std::isinf(r) || std::isnan(r)) { /* Division durch 0 */ }
```
💡 Das erste Bauen dauert lange (exprtk ist riesig). Einfach warten.

---

## 15. 📂 DATEI SPEICHERN / LADEN

```cpp
#include <QFileDialog>
#include <QFile>
#include <QTextStream>

// ---- SPEICHERN ----
QString pfad = QFileDialog::getSaveFileName(this, "Speichern", "", "Textdateien (*.txt)");
if (pfad.isEmpty()) return;
QFile datei(pfad);
if (!datei.open(QIODevice::WriteOnly | QIODevice::Text)) {
    QMessageBox::warning(this, "Fehler", "Datei konnte nicht geöffnet werden!");
    return;
}
QTextStream out(&datei);
for (int row = 0; row < ui->tableWidget->rowCount(); row++) {
    out << ui->tableWidget->item(row, 0)->text() << " "
        << ui->tableWidget->item(row, 1)->text() << " "
        << ui->tableWidget->item(row, 2)->text() << "\n";
}

// ---- LADEN ----
QString pfad = QFileDialog::getOpenFileName(this, "Laden", "", "Textdateien (*.txt)");
if (pfad.isEmpty()) return;
QFile datei(pfad);
if (!datei.open(QIODevice::ReadOnly | QIODevice::Text)) { /* Fehler */ return; }
QTextStream in(&datei);
while (!in.atEnd()) {
    QString zeile = in.readLine().trimmed();
    if (zeile.isEmpty()) continue;
    QStringList teile = zeile.split(' ', Qt::SkipEmptyParts);
    if (teile.size() != 3) {
        QMessageBox::warning(this, "Fehler", "Ungültige Zeile: " + zeile);
        continue;
    }
    ui->lineEditA->setText(teile[0]);
    ui->comboBox->setCurrentText(teile[1]);
    ui->lineEditB->setText(teile[2]);
    berechne();
}
```
CSV mit `;` → `zeile.split(';')` · Ordner wählen: `QFileDialog::getExistingDirectory(this)`

---

## 16. 🌳 XML (tinyxml2) + QTreeWidget

```cpp
#include "tinyxml2.h"
using namespace tinyxml2;

// .h unter private:
tinyxml2::XMLDocument m_doc;
QHash<QTreeWidgetItem*, tinyxml2::XMLElement*> m_elemente;

// ---- Laden ----
if (m_doc.LoadFile(QFile::encodeName(pfad).constData()) != XML_SUCCESS) {
    QMessageBox::warning(this, "Fehler", m_doc.ErrorStr());
    return;
}
ui->treeWidget->clear();
XMLElement *wurzel = m_doc.RootElement();
QTreeWidgetItem *wItem = new QTreeWidgetItem(ui->treeWidget);
wItem->setText(0, wurzel->Name());
m_elemente[wItem] = wurzel;
fuegeKinderHinzu(wurzel, wItem);
ui->treeWidget->expandAll();

// ---- Rekursion ----
void MainWindow::fuegeKinderHinzu(XMLElement *el, QTreeWidgetItem *item) {
    for (XMLElement *k = el->FirstChildElement(); k; k = k->NextSiblingElement()) {
        QTreeWidgetItem *kItem = new QTreeWidgetItem(item);
        kItem->setText(0, k->Name());
        m_elemente[kItem] = k;
        fuegeKinderHinzu(k, kItem);          // ruft sich selbst auf
    }
}

// ---- Auswahl → Attribute + Inhalt ----
void MainWindow::on_treeWidget_currentItemChanged(QTreeWidgetItem *cur, QTreeWidgetItem *) {
    XMLElement *el = m_elemente.value(cur, nullptr);
    if (!el) return;
    QString text;
    for (const XMLAttribute *a = el->FirstAttribute(); a; a = a->Next())
        text += QString(a->Name()) + " = " + QString::fromUtf8(a->Value()) + "\n";
    if (el->GetText())                        // kann nullptr sein!
        text += "Inhalt: " + QString::fromUtf8(el->GetText());
    ui->textDetails->setPlainText(text);
}

// Attribut ändern + speichern
el->SetAttribute("name", "neuerWert");
m_doc.SaveFile(QFile::encodeName(pfad).constData());
```

---

## 17. 🎨 ZEICHNEN (QPainter)

### Einfach: auf ein Bild zeichnen → in ein QLabel (kein paintEvent nötig)
```cpp
#include <QPainter>
QPixmap bild(300, 120);
bild.fill(Qt::white);
QPainter p(&bild);
p.setRenderHint(QPainter::Antialiasing);
p.setPen(QPen(Qt::black, 2));        // Umriss
p.setBrush(QColor(74, 144, 217));    // Füllung (Qt::red, Qt::blue …)
p.drawEllipse(10, 10, 90, 90);
p.end();
ui->lblDiagramm->setPixmap(bild);
```

### „Richtig“: paintEvent überschreiben
```cpp
// .h
protected:
    void paintEvent(QPaintEvent *event) override;
private:
    double m_wert = 0;

// .cpp
void MainWindow::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.drawRect(10, 10, 100, 50);
}
// neu zeichnen lassen:  m_wert = …;  update();   ← NIE paintEvent() selbst aufrufen!
```
Ein eigenes Widget: `class Zeichenflaeche : public QWidget` mit `paintEvent`, dann im Konstruktor `ui->verticalLayout->addWidget(new Zeichenflaeche(this));`

### Formen
```cpp
p.drawLine(x1, y1, x2, y2);
p.drawRect(x, y, breite, hoehe);                       // Rechteck / Quadrat
p.drawEllipse(x, y, breite, hoehe);                    // Ellipse / Kreis
p.drawEllipse(QPointF(mx, my), rx, ry);                // über den Mittelpunkt
p.drawText(x, y, "Text");

QPolygonF poly;                                        // Dreieck, Trapez, Raute …
poly << QPointF(50, 0) << QPointF(100, 100) << QPointF(0, 100);
p.drawPolygon(poly);

// Kuchenstück: Winkel in 1/16 Grad! 0 = 3 Uhr, 90*16 = 12 Uhr, negativ = im Uhrzeigersinn
p.drawPie(x, y, b, h, 90 * 16, -(int)(anteil * 360 * 16));
```

### Regelmäßiges Polygon / Stern (sin/cos)
```cpp
#include <QtMath>
QPolygonF poly;
for (int i = 0; i < ecken; i++) {
    double w = -M_PI / 2 + i * 2 * M_PI / ecken;       // Start oben
    poly << QPointF(mx + r * qCos(w), my + r * qSin(w));
}
// Stern: 2*zacken Punkte, abwechselnd rAussen / rInnen, Schritt M_PI / zacken
for (int i = 0; i < 2 * zacken; i++) {
    double rr = (i % 2 == 0) ? rAussen : rInnen;
    double w  = -M_PI / 2 + i * M_PI / zacken;
    stern << QPointF(mx + rr * qCos(w), my + rr * qSin(w));
}
```

---

## 18. 🚨 FEHLER & LÖSUNGEN

| Fehlermeldung / Problem | Lösung |
|---|---|
| `xyz.h: No such file or directory` | `INCLUDEPATH` prüfen → **qmake ausführen** |
| `undefined reference to Klasse::methode` | `LIBS -L/-l` prüfen, Export-Makro an der Klasse, qmake |
| `undefined reference to operator==` (DLL) | Methode statt Operator (`equals`, `add` …) |
| Programm startet nicht / `-1073741515` | **DLL neben die .exe** kopieren |
| Änderung in der .pro wirkt nicht | Rechtsklick → **qmake ausführen** |
| Dateien sind nicht im Projektbaum | Rechtsklick → **Vorhandene Dateien hinzufügen** |
| Icons werden nicht angezeigt | Pfad `:/präfix/datei.png`, qmake, Klammern prüfen |
| Tabelle bleibt leer | `insertRow(row)` vergessen / `setColumnCount` fehlt |
| Spalte ist leer, obwohl Text gesetzt | `new QTableWidgetItem(char + …)` → das ist eine Zahl! QString verwenden |
| Absturz beim Auslesen der Tabelle | `item()` ist `nullptr` → `setRowCount(0)` statt `clear()` |
| Absturz bei Division | vorher auf 0 prüfen (auch `qint8(256) == 0`!) |
| Große Zahlen sind 0 | `toLong()` → `toLongLong()` |
| `file too big` / `too many sections` | `QMAKE_CXXFLAGS += -m64 -Wa,-mbig-obj` |
| Slot reagiert nicht | Name genau `on_<objectName>_<signal>`, steht unter `private slots:` |
| Enter macht nichts | Slot `on_lineEdit_returnPressed()` |
| Fenster skaliert nicht | Rechtsklick auf eine leere Stelle → Layout → Vertikal anordnen |
| Komische Fehler nach vielen Änderungen | Erstellen → **Bereinigen**, dann qmake + neu bauen |

---

## 19. 🧱 MUSTERFUNKTION „berechne“ (PA1-Stil, alles drin)

```cpp
void MainWindow::berechne(char op)
{
    QString textA = ui->lineEditA->text().trimmed();
    QString textB = ui->lineEditB->text().trimmed();
    bool okA, okB;
    qint64 a = textA.toLongLong(&okA);
    qint64 b = textB.toLongLong(&okB);
    if (!okA || !okB) { QMessageBox::warning(this, "Fehler", "Bitte zwei ganze Zahlen eingeben!"); return; }
    if (op == '/' && b == 0) { QMessageBox::warning(this, "Fehler", "Division durch 0!"); return; }

    qint8  a8 = a,  b8 = b;   qint16 a16 = a, b16 = b;   qint32 a32 = a, b32 = b;
    BigNumber bigA(textA.toStdString()), bigB(textB.toStdString());

    qint8 r8 = 0; qint16 r16 = 0; qint32 r32 = 0; BigNumber rBig(0LL);
    switch (op) {
    case '+': r8 = a8 + b8; r16 = a16 + b16; r32 = a32 + b32; rBig = bigA.add(bigB); break;
    case '-': r8 = a8 - b8; r16 = a16 - b16; r32 = a32 - b32; rBig = bigA.subtract(bigB); break;
    case '*': r8 = a8 * b8; r16 = a16 * b16; r32 = a32 * b32; rBig = bigA.multiply(bigB); break;
    case '/':
        if (b8  != 0) r8  = a8  / b8;
        if (b16 != 0) r16 = a16 / b16;
        if (b32 != 0) r32 = a32 / b32;
        rBig = bigA.divide(bigB); break;
    }

    QString s8 = QString::number(r8), s16 = QString::number(r16), s32 = QString::number(r32);
    QString sBig = QString::fromStdString(rBig.getString());

    ui->lblQint8->setText(s8);  ui->lblQint16->setText(s16);
    ui->lblQint32->setText(s32); ui->lblBigNumber->setText(sBig);

    QIcon ok(":/icons/check.png"), fehler(":/icons/alert.png");
    int row = ui->tableWidget->rowCount();
    ui->tableWidget->insertRow(row);
    ui->tableWidget->setItem(row, 0, new QTableWidgetItem(textA));
    ui->tableWidget->setItem(row, 1, new QTableWidgetItem(textB));
    ui->tableWidget->setItem(row, 2, new QTableWidgetItem(s8  == sBig ? ok : fehler, s8));
    ui->tableWidget->setItem(row, 3, new QTableWidgetItem(s16 == sBig ? ok : fehler, s16));
    ui->tableWidget->setItem(row, 4, new QTableWidgetItem(s32 == sBig ? ok : fehler, s32));
    ui->tableWidget->setItem(row, 5, new QTableWidgetItem(sBig));
    ui->tableWidget->scrollToBottom();
}
```

---

## 20. 📌 INCLUDES – ALLE AUF EINEN BLICK

```cpp
#include <QMessageBox>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QRandomGenerator>
#include <QTimer>
#include <QStack>
#include <QHash>
#include <QPainter>
#include <QPixmap>
#include <QtMath>
#include <QTableWidgetItem>
#include <QTreeWidgetItem>
#include <cmath>
#include <stdexcept>
```

**Viel Erfolg! 🍀 Lies jede Aufgabe zweimal, sichere zuerst die einfachen Punkte und bleib ruhig. Du kannst das!**
