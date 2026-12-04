# 📄 XML + 🎵 MediaPlayer – alles für die PA

> Mit **Strg+F** suchen: `GRUNDLAGEN`, `LESEN`, `SCHREIBEN`, `BAUM`, `PLAYLIST`, `MEDIAPLAYER`, `VIDEO`, `SLIDER`, `FEHLER`

---

## 1. XML GRUNDLAGEN (in 1 Minute)

```xml
<?xml version="1.0" encoding="UTF-8"?>          <!-- Deklaration -->
<playlist name="Meine Musik">                   <!-- Wurzel-Element (genau EINS) -->
    <song id="1" titel="Lied A" datei="musik/a.mp3">Lieblingslied</song>
    <!--  ↑Element ↑Attribut="Wert"                  ↑Text (Inhalt) -->
    <song id="2" titel="Lied B" datei="musik/b.mp3"/>   <!-- leeres Element -->
</playlist>
```

| Begriff | Bedeutung | tinyxml2 |
|---|---|---|
| **Element** | `<song> … </song>` | `XMLElement*` |
| **Attribut** | `titel="Lied A"` (im Start-Tag) | `XMLAttribute*`, `Attribute("titel")` |
| **Text / Inhalt** | was zwischen den Tags steht | `GetText()` (kann `nullptr` sein!) |
| **Wurzel** | das äußerste Element | `doc.RootElement()` |
| **Kind** | Element innerhalb eines anderen | `FirstChildElement()` |
| **Geschwister** | Elemente auf derselben Ebene | `NextSiblingElement()` |

**Regeln:** Jedes Tag muss geschlossen werden, Groß- und Kleinschreibung zählt, es gibt genau eine Wurzel, Attributwerte stehen in `" "`, und die Tags müssen richtig verschachtelt sein.

---

## 2. TINYXML2 EINBINDEN

### Als Bibliothek (wie BigNumber!)
- **Dynamisch:** Library-Projekt (Shared) → `tinyxml2.h/.cpp` hinein → `.pro`:
  ```
  TEMPLATE = lib
  TARGET = tinyxml2
  DEFINES += TINYXML2_EXPORT        # Export-Makro ist in tinyxml2 schon eingebaut!
  SOURCES += tinyxml2.cpp
  HEADERS += tinyxml2.h
  ```
- **Statisch:** dasselbe, aber mit `CONFIG += staticlib` und **ohne** `DEFINES`
- **Im GUI-Projekt** (.pro), nachdem du die Dateien nach `lib/…` kopiert hast:
  ```
  INCLUDEPATH += $$PWD/lib/shared
  LIBS        += -L$$PWD/lib/shared -ltinyxml2
  DEFINES     += TINYXML2_IMPORT     # nur bei dynamisch!
  ```
  Die `tinyxml2.dll` muss neben die `.exe`!

### Schnell-Variante (wenn keine Bibliothek verlangt ist)
`tinyxml2.h` + `tinyxml2.cpp` einfach ins GUI-Projekt → Rechtsklick → **Vorhandene Dateien hinzufügen**. Fertig.

```cpp
#include "tinyxml2.h"
using namespace tinyxml2;      // nur in der .cpp!  In der .h: tinyxml2::XMLDocument
```

---

## 3. 📖 XML LESEN

```cpp
// .h unter private:
tinyxml2::XMLDocument m_doc;      // Dokument bleibt offen (zum Ändern/Speichern)
QString m_pfad;

// ---- Datei öffnen ----
QString pfad = QFileDialog::getOpenFileName(this, "XML öffnen", "", "XML-Dateien (*.xml)");
if (pfad.isEmpty()) return;

if (m_doc.LoadFile(QFile::encodeName(pfad).constData()) != XML_SUCCESS) {
    QMessageBox::warning(this, "Fehler", QString("XML-Fehler:\n") + m_doc.ErrorStr());
    return;
}
m_pfad = pfad;
XMLElement *wurzel = m_doc.RootElement();
if (!wurzel) return;
```

### Werte holen
```cpp
const char *name = el->Name();                    // "song"
const char *titel = el->Attribute("titel");        // nullptr, wenn es das nicht gibt!
QString t = titel ? QString::fromUtf8(titel) : "";

int id      = el->IntAttribute("id");              // 0, wenn es fehlt
int id2     = el->IntAttribute("id", -1);          // mit Standardwert
double d    = el->DoubleAttribute("preis");
bool b      = el->BoolAttribute("favorit");

const char *text = el->GetText();                  // Inhalt, kann nullptr sein!
if (text) ui->label->setText(QString::fromUtf8(text));

// bestimmtes Kind nach Name
XMLElement *titelEl = el->FirstChildElement("titel");
if (titelEl && titelEl->GetText()) { ... }
```

### Alle Kinder durchgehen (Schleife)
```cpp
for (XMLElement *song = wurzel->FirstChildElement("song");    // nur <song>-Kinder
     song != nullptr;
     song = song->NextSiblingElement("song"))
{
    QString titel = QString::fromUtf8(song->Attribute("titel"));
    ...
}
// ohne Namen ("song") weglassen → ALLE Kinder-Elemente
```

### Alle Attribute eines Elements
```cpp
for (const XMLAttribute *a = el->FirstAttribute(); a != nullptr; a = a->Next()) {
    QString name = a->Name();
    QString wert = QString::fromUtf8(a->Value());
}
```

---

## 4. 🌳 XML IN EINEN BAUM (QTreeWidget) – REKURSION

```cpp
// .h unter private:
QHash<QTreeWidgetItem*, tinyxml2::XMLElement*> m_elemente;   // Eintrag ↔ Element
void fuegeKinderHinzu(tinyxml2::XMLElement *el, QTreeWidgetItem *item);

// ---- nach dem Laden ----
ui->treeWidget->clear();
m_elemente.clear();
ui->treeWidget->setHeaderLabel("XML");

QTreeWidgetItem *wItem = new QTreeWidgetItem(ui->treeWidget);  // oberste Ebene
wItem->setText(0, wurzel->Name());
m_elemente[wItem] = wurzel;
fuegeKinderHinzu(wurzel, wItem);
ui->treeWidget->expandAll();

// ---- Rekursion: ruft sich für jedes Kind selbst auf ----
void MainWindow::fuegeKinderHinzu(XMLElement *el, QTreeWidgetItem *item)
{
    for (XMLElement *k = el->FirstChildElement(); k; k = k->NextSiblingElement()) {
        QTreeWidgetItem *kItem = new QTreeWidgetItem(item);    // item = Eltern
        kItem->setText(0, k->Name());
        m_elemente[kItem] = k;
        fuegeKinderHinzu(k, kItem);
    }
}
```

### Mehrere Spalten im Baum (Name | Attribute | Text)
```cpp
ui->treeWidget->setColumnCount(3);
ui->treeWidget->setHeaderLabels({"Element", "Attribute", "Inhalt"});
kItem->setText(0, k->Name());
kItem->setText(1, attributeAlsText(k));   // eigene Funktion: "id=1, titel=A"
kItem->setText(2, k->GetText() ? QString::fromUtf8(k->GetText()) : "");
```

### Auswahl im Baum → Details anzeigen
Rechtsklick auf treeWidget → Slot anzeigen → **currentItemChanged**
```cpp
void MainWindow::on_treeWidget_currentItemChanged(QTreeWidgetItem *current, QTreeWidgetItem *)
{
    XMLElement *el = m_elemente.value(current, nullptr);
    if (!el) return;

    QString text = "Element: " + QString(el->Name()) + "\n\nAttribute:\n";
    for (const XMLAttribute *a = el->FirstAttribute(); a; a = a->Next())
        text += "  " + QString(a->Name()) + " = " + QString::fromUtf8(a->Value()) + "\n";
    if (el->GetText())
        text += "\nInhalt: " + QString::fromUtf8(el->GetText());
    ui->plainTextEdit->setPlainText(text);

    // Attribute in die ComboBox (zum Ändern)
    ui->comboBox->clear();
    for (const XMLAttribute *a = el->FirstAttribute(); a; a = a->Next())
        ui->comboBox->addItem(a->Name());
}
```
Alternative ohne QHash: `item->setData(0, Qt::UserRole, QVariant::fromValue((void*)el));` und zurück mit `(XMLElement*) item->data(0, Qt::UserRole).value<void*>()`

---

## 5. ✏️ XML ÄNDERN / SCHREIBEN / SPEICHERN

```cpp
// Attribut ändern oder neu setzen
el->SetAttribute("titel", ui->lineEdit->text().toUtf8().constData());
el->SetAttribute("id", 5);                 // geht auch mit int/double/bool

// Text ändern
el->SetText("neuer Inhalt");

// Attribut löschen
el->DeleteAttribute("titel");

// Element löschen
el->Parent()->DeleteChild(el);             // danach el NICHT mehr benutzen!

// Neues Element anhängen
XMLElement *neu = m_doc.NewElement("song");
neu->SetAttribute("titel", "Neues Lied");
neu->SetAttribute("datei", "musik/c.mp3");
wurzel->InsertEndChild(neu);

// Speichern
if (m_doc.SaveFile(QFile::encodeName(m_pfad).constData()) != XML_SUCCESS)
    QMessageBox::warning(this, "Fehler", "Speichern fehlgeschlagen!");
```

### Komplett NEUES XML erzeugen (z. B. die Tabelle als XML speichern)
```cpp
XMLDocument doc;
doc.InsertEndChild(doc.NewDeclaration());           // <?xml version="1.0" …?>
XMLElement *wurzel = doc.NewElement("ergebnisse");
doc.InsertEndChild(wurzel);

for (int row = 0; row < ui->tableWidget->rowCount(); row++) {
    XMLElement *zeile = doc.NewElement("rechnung");
    zeile->SetAttribute("a",  ui->tableWidget->item(row, 0)->text().toUtf8().constData());
    zeile->SetAttribute("op", ui->tableWidget->item(row, 1)->text().toUtf8().constData());
    zeile->SetAttribute("b",  ui->tableWidget->item(row, 2)->text().toUtf8().constData());
    wurzel->InsertEndChild(zeile);
}
QString pfad = QFileDialog::getSaveFileName(this, "Als XML speichern", "", "*.xml");
if (!pfad.isEmpty()) doc.SaveFile(QFile::encodeName(pfad).constData());
```

---

## 6. 🎵 MEDIAPLAYER (Qt 6)

### ⚠️ Vorher prüfen: Ist das Modul installiert?
`QT += multimedia` → Fehler „Unknown module“? Dann: **Qt Maintenance Tool** → Komponenten hinzufügen → deine Qt-Version → **Additional Libraries → Qt Multimedia** anhaken.

### .pro
```
QT += core gui widgets multimedia multimediawidgets   # multimediawidgets nur für Video
```

### Grundgerüst
```cpp
// .h
#include <QMediaPlayer>
#include <QAudioOutput>
private:
    QMediaPlayer *m_player;
    QAudioOutput *m_audio;

// .cpp  Konstruktor (nach setupUi)
m_player = new QMediaPlayer(this);
m_audio  = new QAudioOutput(this);
m_player->setAudioOutput(m_audio);      // Qt6: OHNE das hörst du NICHTS!
m_audio->setVolume(0.5);                // 0.0 … 1.0 (Qt6: float, nicht 0–100!)
```

### Abspielen / Pause / Stop
```cpp
// Datei wählen + abspielen
void MainWindow::on_btnOeffnen_clicked() {
    QString pfad = QFileDialog::getOpenFileName(this, "Datei wählen", "",
                       "Medien (*.mp3 *.wav *.mp4 *.avi);;Alle (*)");
    if (pfad.isEmpty()) return;
    m_player->setSource(QUrl::fromLocalFile(pfad));   // ⚠️ QUrl::fromLocalFile!
    m_player->play();
    ui->lblTitel->setText(QFileInfo(pfad).fileName());
}

void MainWindow::on_btnPlay_clicked()  { m_player->play();  }
void MainWindow::on_btnPause_clicked() { m_player->pause(); }
void MainWindow::on_btnStop_clicked()  { m_player->stop();  }

// Ein Button für Play/Pause
void MainWindow::on_btnPlayPause_clicked() {
    if (m_player->playbackState() == QMediaPlayer::PlayingState) {
        m_player->pause();
        ui->btnPlayPause->setText("▶");
    } else {
        m_player->play();
        ui->btnPlayPause->setText("⏸");
    }
}
```

### 🔊 Lautstärke-Slider (QSlider 0–100)
```cpp
// Konstruktor
ui->sliderVolume->setRange(0, 100);
ui->sliderVolume->setValue(50);

// Slot: Rechtsklick auf den Slider → Slot anzeigen → valueChanged(int)
void MainWindow::on_sliderVolume_valueChanged(int wert) {
    m_audio->setVolume(wert / 100.0);           // 100.0 (double), sonst 0!
}
// Stumm
m_audio->setMuted(!m_audio->isMuted());
```

### ⏩ Positions-Slider + Zeitanzeige
```cpp
#include <QTime>

// Konstruktor
connect(m_player, &QMediaPlayer::durationChanged, this, [=](qint64 dauer) {
    ui->sliderPosition->setRange(0, dauer);                  // Länge in ms
    ui->lblDauer->setText(QTime(0, 0).addMSecs(dauer).toString("mm:ss"));
});
connect(m_player, &QMediaPlayer::positionChanged, this, [=](qint64 pos) {
    if (!ui->sliderPosition->isSliderDown())                 // nicht beim Ziehen springen
        ui->sliderPosition->setValue(pos);
    ui->lblZeit->setText(QTime(0, 0).addMSecs(pos).toString("mm:ss"));
});
// Slider ziehen → Position setzen
connect(ui->sliderPosition, &QSlider::sliderMoved, m_player, &QMediaPlayer::setPosition);
```

### Lied zu Ende → nächstes / Fehler
```cpp
connect(m_player, &QMediaPlayer::mediaStatusChanged, this, [=](QMediaPlayer::MediaStatus s) {
    if (s == QMediaPlayer::EndOfMedia)
        naechstesLied();
});
connect(m_player, &QMediaPlayer::errorOccurred, this,
        [=](QMediaPlayer::Error, const QString &meldung) {
    QMessageBox::warning(this, "Fehler", "Kann nicht abgespielt werden:\n" + meldung);
});
```

### 🎬 VIDEO
```cpp
#include <QVideoWidget>
// Variante 1: im Code erzeugen und ins Layout
QVideoWidget *video = new QVideoWidget(this);
ui->verticalLayout->addWidget(video, 1);
m_player->setVideoOutput(video);

// Variante 2: Designer → leeres "Widget" → Rechtsklick → Promote to…
//   Klasse: QVideoWidget, Header: QVideoWidget → Hinzufügen → Promote
m_player->setVideoOutput(ui->videoWidget);
```

### Nützliches
| Was | Code |
|---|---|
| Läuft gerade? | `m_player->playbackState() == QMediaPlayer::PlayingState` |
| Position (ms) | `m_player->position()`, `setPosition(ms)` |
| Länge (ms) | `m_player->duration()` |
| 10 s vor | `m_player->setPosition(m_player->position() + 10000);` |
| Geschwindigkeit | `m_player->setPlaybackRate(1.5);` |
| ms → „03:45“ | `QTime(0,0).addMSecs(ms).toString("mm:ss")` |
| Dateiname aus Pfad | `QFileInfo(pfad).fileName()` / `.baseName()` |
| Ordner der Datei | `QFileInfo(pfad).absolutePath()` |

---

## 7. 🎶 KOMBINATION: PLAYLIST AUS XML (sehr wahrscheinlich!)

### playlist.xml
```xml
<?xml version="1.0" encoding="UTF-8"?>
<playlist name="Meine Musik">
    <song titel="Lied A" interpret="Band X" datei="musik/a.mp3"/>
    <song titel="Lied B" interpret="Band Y" datei="musik/b.mp3"/>
    <song titel="Video C" interpret="Z" datei="C:/Videos/c.mp4"/>
</playlist>
```

### Laden → Tabelle (Titel | Interpret), Pfad versteckt mitspeichern
```cpp
void MainWindow::on_btnPlaylistLaden_clicked()
{
    QString xmlPfad = QFileDialog::getOpenFileName(this, "Playlist öffnen", "", "*.xml");
    if (xmlPfad.isEmpty()) return;

    tinyxml2::XMLDocument doc;
    if (doc.LoadFile(QFile::encodeName(xmlPfad).constData()) != XML_SUCCESS) {
        QMessageBox::warning(this, "Fehler", doc.ErrorStr());
        return;
    }
    XMLElement *wurzel = doc.RootElement();
    if (!wurzel) return;

    QString ordner = QFileInfo(xmlPfad).absolutePath();   // für relative Pfade

    ui->tableWidget->setRowCount(0);
    ui->tableWidget->setColumnCount(2);
    ui->tableWidget->setHorizontalHeaderLabels({"Titel", "Interpret"});
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);

    for (XMLElement *s = wurzel->FirstChildElement("song"); s; s = s->NextSiblingElement("song")) {
        const char *t = s->Attribute("titel");
        const char *i = s->Attribute("interpret");
        const char *d = s->Attribute("datei");
        if (!d) continue;                                  // ohne Datei sinnlos

        QString datei = QString::fromUtf8(d);
        if (QFileInfo(datei).isRelative())                 // "musik/a.mp3" → voller Pfad
            datei = ordner + "/" + datei;

        int row = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(row);
        QTableWidgetItem *titelItem = new QTableWidgetItem(t ? QString::fromUtf8(t) : "?");
        titelItem->setData(Qt::UserRole, datei);           // Pfad unsichtbar merken!
        ui->tableWidget->setItem(row, 0, titelItem);
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem(i ? QString::fromUtf8(i) : ""));
    }
}
```

### Doppelklick → abspielen
Rechtsklick auf tableWidget → Slot anzeigen → **cellDoubleClicked(int,int)**
```cpp
void MainWindow::on_tableWidget_cellDoubleClicked(int row, int)
{
    spieleZeile(row);
}

void MainWindow::spieleZeile(int row)                 // .h unter private:
{
    if (row < 0 || row >= ui->tableWidget->rowCount()) return;
    QString datei = ui->tableWidget->item(row, 0)->data(Qt::UserRole).toString();
    if (!QFile::exists(datei)) {
        QMessageBox::warning(this, "Fehler", "Datei nicht gefunden:\n" + datei);
        return;
    }
    ui->tableWidget->selectRow(row);
    m_player->setSource(QUrl::fromLocalFile(datei));
    m_player->play();
    ui->lblTitel->setText(ui->tableWidget->item(row, 0)->text());
}

// Weiter / Zurück / Zufall
void MainWindow::naechstesLied() {
    int row = ui->tableWidget->currentRow() + 1;
    if (row >= ui->tableWidget->rowCount()) row = 0;          // wieder von vorne
    spieleZeile(row);
}
void MainWindow::on_btnWeiter_clicked()  { naechstesLied(); }
void MainWindow::on_btnZurueck_clicked() { spieleZeile(qMax(0, ui->tableWidget->currentRow() - 1)); }
void MainWindow::on_btnZufall_clicked()  {
    if (ui->tableWidget->rowCount() == 0) return;
    spieleZeile(QRandomGenerator::global()->bounded(ui->tableWidget->rowCount()));
}
```

### Playlist als XML SPEICHERN (Lied hinzufügen + speichern)
```cpp
void MainWindow::on_btnHinzufuegen_clicked() {
    QStringList dateien = QFileDialog::getOpenFileNames(this, "Lieder", "", "*.mp3 *.wav *.mp4");
    for (const QString &d : dateien) {
        int row = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(row);
        QTableWidgetItem *it = new QTableWidgetItem(QFileInfo(d).baseName());
        it->setData(Qt::UserRole, d);
        ui->tableWidget->setItem(row, 0, it);
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem("unbekannt"));
    }
}

void MainWindow::on_btnPlaylistSpeichern_clicked() {
    QString pfad = QFileDialog::getSaveFileName(this, "Playlist speichern", "", "*.xml");
    if (pfad.isEmpty()) return;

    tinyxml2::XMLDocument doc;
    doc.InsertEndChild(doc.NewDeclaration());
    XMLElement *wurzel = doc.NewElement("playlist");
    doc.InsertEndChild(wurzel);

    for (int r = 0; r < ui->tableWidget->rowCount(); r++) {
        XMLElement *s = doc.NewElement("song");
        s->SetAttribute("titel",     ui->tableWidget->item(r, 0)->text().toUtf8().constData());
        s->SetAttribute("interpret", ui->tableWidget->item(r, 1)->text().toUtf8().constData());
        s->SetAttribute("datei",     ui->tableWidget->item(r, 0)->data(Qt::UserRole)
                                         .toString().toUtf8().constData());
        wurzel->InsertEndChild(s);
    }
    if (doc.SaveFile(QFile::encodeName(pfad).constData()) != XML_SUCCESS)
        QMessageBox::warning(this, "Fehler", "Speichern fehlgeschlagen!");
}
```

### Mit QListWidget statt Tabelle (einfacher)
```cpp
QListWidgetItem *it = new QListWidgetItem(titel, ui->listWidget);
it->setData(Qt::UserRole, datei);
// Doppelklick-Slot: on_listWidget_itemDoubleClicked(QListWidgetItem *item)
QString datei = item->data(Qt::UserRole).toString();
```

---

## 8. ALTERNATIVE OHNE tinyxml2: Qt-eigenes XML (falls verlangt)

### QXmlStreamReader (in QtCore, nichts extra in der .pro)
```cpp
#include <QXmlStreamReader>
QFile f(pfad);
if (!f.open(QIODevice::ReadOnly)) return;
QXmlStreamReader xml(&f);
while (!xml.atEnd()) {
    xml.readNext();
    if (xml.isStartElement() && xml.name() == QLatin1String("song")) {
        QString titel = xml.attributes().value("titel").toString();
        QString datei = xml.attributes().value("datei").toString();
        // ...
    }
}
if (xml.hasError()) QMessageBox::warning(this, "Fehler", xml.errorString());
```

### QXmlStreamWriter (schreiben)
```cpp
#include <QXmlStreamWriter>
QFile f(pfad);
if (!f.open(QIODevice::WriteOnly)) return;
QXmlStreamWriter w(&f);
w.setAutoFormatting(true);
w.writeStartDocument();
w.writeStartElement("playlist");
    w.writeStartElement("song");
    w.writeAttribute("titel", "Lied A");
    w.writeAttribute("datei", "a.mp3");
    w.writeEndElement();          // </song>
w.writeEndElement();              // </playlist>
w.writeEndDocument();
```

---

## 9. 🚨 FEHLER & LÖSUNGEN

| Problem | Lösung |
|---|---|
| Absturz beim Lesen eines Attributs | `Attribute()`/`GetText()` gibt `nullptr` zurück → **immer prüfen** |
| `LoadFile` schlägt fehl | Pfad mit `QFile::encodeName(pfad).constData()`, Fehler mit `doc.ErrorStr()` anzeigen |
| `XMLDocument` ist mehrdeutig | in der .h immer `tinyxml2::XMLDocument` schreiben |
| Baum ist leer | `RootElement()` prüfen, `expandAll()`, `new QTreeWidgetItem(ui->treeWidget)` für die oberste Ebene |
| `Unknown module(s) in QT: multimedia` | Qt Maintenance Tool → Qt Multimedia installieren |
| Kein Ton | `setAudioOutput(m_audio)` vergessen / Volume 0 / `wert / 100` statt `wert / 100.0` |
| Datei spielt nicht | `QUrl::fromLocalFile(pfad)` statt `QUrl(pfad)`; existiert die Datei? `errorOccurred` verbinden |
| Video schwarz / nicht da | `multimediawidgets` in der .pro, `setVideoOutput(...)`, Widget im Layout |
| Slider springt beim Ziehen | `if (!slider->isSliderDown())` in positionChanged |
| Relativer Pfad aus XML geht nicht | `QFileInfo(xmlPfad).absolutePath() + "/" + datei` |
| Umlaute kaputt | `QString::fromUtf8(...)` und `.toUtf8().constData()` |

---

## 10. INCLUDES

```cpp
#include "tinyxml2.h"
#include <QFileDialog>
#include <QFile>
#include <QFileInfo>
#include <QMessageBox>
#include <QHash>
#include <QTreeWidgetItem>
#include <QTableWidgetItem>
#include <QListWidgetItem>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QVideoWidget>
#include <QUrl>
#include <QTime>
#include <QRandomGenerator>
```

**Viel Erfolg heute! 🍀**
