QT += core gui widgets
CONFIG += c++17

SOURCES += main.cpp mainwindow.cpp
HEADERS += mainwindow.h
FORMS   += mainwindow.ui

# =====================================================================
# Variante A: DYNAMISCHE Bibliothek (Hauptaufgabe)
#   lib/shared enthaelt: tinyxml2.h, libtinyxml2.a, tinyxml2.dll
# =====================================================================
INCLUDEPATH += $$PWD/lib/shared
LIBS        += -L$$PWD/lib/shared -ltinyxml2
DEFINES     += TINYXML2_IMPORT          # -> TINYXML2_LIB = dllimport

# =====================================================================
# Variante B: STATISCHE Bibliothek (Erweiterung: Kopie des Projekts)
#   -> Variante A auskommentieren, diese 2 Zeilen einkommentieren
#   lib/static enthaelt: tinyxml2.h, libtinyxml2.a
# =====================================================================
#INCLUDEPATH += $$PWD/lib/static
#LIBS        += -L$$PWD/lib/static -ltinyxml2

# Nach jeder Aenderung hier: Rechtsklick aufs Projekt -> "qmake ausfuehren"
