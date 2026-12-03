# PA1 – Musterlösung & Schritt-für-Schritt-Anleitung (Qt Creator + MinGW + qmake)

## Ordnerstruktur
```
PA1_Kuznik_Loesung/
├── BigNumber/          Aufgabe 2  – statische Bibliothek  (CONFIG += staticlib)
├── SharedBigNumber/    Aufgabe 6  – dynamische Bibliothek (BIGNUMBER_EXPORT)
└── PA1/                Aufgabe 1,3,4,5,7 – die GUI
    ├── lib/static/     <- hierher libBigNumber.a + bignumber.h KOPIEREN
    └── lib/shared/     <- hierher libSharedBigNumber.a + SharedBigNumber.dll + bignumber.h + bignumber_global.h KOPIEREN
```

---

## Aufgabe 1 – Projekt / GUI
1. Datei → Neues Projekt → **Qt Widgets Application** → Name `PA1` → Build-System **qmake** → Basisklasse `QMainWindow`.
2. `mainwindow.ui` öffnen, Widgets hineinziehen: 2× QLabel + 2× QLineEdit, 4× QPushButton, 8× QLabel, 1× **QTableWidget**.
3. **objectName** sinnvoll setzen: `lineEditA`, `lineEditB`, `btnPlus`, `btnMinus`, `btnMal`, `btnDurch`, `lblQint8`, `lblQint16`, `lblQint32`, `lblBigNumber`, `tableWidget`.
4. Layout: Die oberen Widgets markieren → *Im Raster anordnen* (Grid). Dann auf eine leere Stelle im Fenster klicken → *Vertikal anordnen*.
5. Rechtsklick auf Button → *Slot anzeigen…* → `clicked()` → erzeugt `on_btnPlus_clicked()`.

## Aufgabe 2 – Statische Bibliothek
1. Neues Projekt → **Library → C++ Library** → Name `BigNumber`.
2. ⚠️ Im Assistenten bei **Typ: „Statisch gelinkte Bibliothek“** wählen! (Fehler beim 1. Mal: es war „Shared“)
3. Die generierten Dateien (`bignumber.cpp/.h`, `BigNumber_global.h`) durch die Angabe-Dateien `bignumber.h` und `bignumber.cpp` ersetzen.
4. In der `.pro` kontrollieren: `TEMPLATE = lib` **und** `CONFIG += staticlib`.
5. Bauen (Hammer). Ergebnis: `build/.../debug/libBigNumber.a`.

## Aufgabe 3 – Rechnen
Siehe `berechne(char op)` in `mainwindow.cpp`. Der Trick: Die Eingabe wird **zuerst in den Typ umgewandelt** (`qint8 a8 = a;`) und dann wird gerechnet. So entsteht der Überlauf (111111 × 123456 → qint8 = -64).
⚠️ Fehler beim 1. Mal: Die Labels wurden nie mit `setText()` befüllt.

## Aufgabe 4 – Tabelle
```cpp
// im Konstruktor:
ui->tableWidget->setColumnCount(6);
ui->tableWidget->setHorizontalHeaderLabels({"A","B","qint8","qint16","qint32","BigNumber"});
// bei jeder Berechnung:
int row = ui->tableWidget->rowCount();
ui->tableWidget->insertRow(row);                       // Zeile anlegen!
ui->tableWidget->setItem(row, 0, new QTableWidgetItem(textA));
```
⚠️ Fehler beim 1. Mal: `setItem(row+1, …)` ohne `insertRow` → die Zeile existiert nicht und es wird nichts angezeigt. Außerdem fehlten setColumnCount und die Header.

## Aufgabe 5 – BigNumber einbinden (statisch)
1. `libBigNumber.a` (aus dem build-Ordner) und `bignumber.h` nach `PA1/lib/static/` **kopieren**.
2. In `PA1.pro`:
   ```
   INCLUDEPATH += $$PWD/lib/static
   LIBS        += -L$$PWD/lib/static -lBigNumber
   ```
3. Im Code: `#include "bignumber.h"`
   ```cpp
   BigNumber bigA(textA.toStdString());                   // Text -> BigNumber
   BigNumber r = bigA.multiply(bigB);
   QString s = QString::fromStdString(r.getString());     // BigNumber -> Text
   ```
⚠️ Fehler beim 1. Mal: Der Pfad zeigte auf den build-Ordner. Der wird vor der Abgabe gelöscht, deshalb **immer kopieren!**
⚠️ Nach jeder Änderung an der `.pro`: Rechtsklick auf das Projekt → **qmake ausführen**, dann neu bauen.

## Aufgabe 6 – Dynamische Bibliothek
1. Neues Projekt → C++ Library → Typ **„Shared Library“** → Name `SharedBigNumber`.
2. `bignumber.cpp/.h` hineinkopieren. Dazu kommt `bignumber_global.h` mit dem Export-Makro.
3. **Code ändern** (das ist die eigentliche Aufgabe):
   - `.pro`: `DEFINES += BIGNUMBER_LIBRARY`
   - `bignumber.h`: `#include "bignumber_global.h"` und `class BIGNUMBER_EXPORT BigNumber {`
4. Bauen → `SharedBigNumber.dll` + `libSharedBigNumber.a` (Import-Lib).
5. Alle 4 Dateien (dll, .a, bignumber.h, bignumber_global.h) nach `PA1/lib/shared/` kopieren.
6. In `PA1.pro` die statischen Zeilen auskommentieren und die dynamischen aktivieren → qmake ausführen → bauen.
7. ⚠️ **Zum Starten** muss `SharedBigNumber.dll` neben `PA1.exe` liegen (`PA1/build/.../debug/`). Sonst startet das Programm nicht („exited with code -1073741515“).
💡 Die Operatoren `+ - * /` sind `friend`-Funktionen und werden **nicht** mit exportiert. Darum in PA1 nur die Methoden `add / subtract / multiply / divide / getString` verwenden.

## Aufgabe 7 – Icons
1. Rechtsklick auf PA1 → Hinzufügen → **Qt → Qt Resource File** → `resources.qrc`.
2. Präfix `/icons` hinzufügen → Dateien `check.png`, `alert.png` hinzufügen (diese liegen im PA1-Ordner).
3. Im Code: `new QTableWidgetItem(QIcon(":/icons/check.png"), text)`.
4. Korrekt = der Text ist gleich wie das BigNumber-Ergebnis.

## Vor der Abgabe
- Ordner `PA1_Nachname_Vorname` mit allen 3 Projekten
- **build-Ordner löschen** (die Kopien in `lib/` bleiben!)
- zippen
