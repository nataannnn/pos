QT += core gui widgets
CONFIG += c++17

SOURCES += main.cpp mainwindow.cpp
HEADERS += mainwindow.h
FORMS   += mainwindow.ui

# Aufgabe 7: Ressourcendatei mit den Icons
RESOURCES += resources.qrc

# ------------------------------------------------------------------
# Aufgabe 5: STATISCHE Bibliothek
#   libBigNumber.a + bignumber.h wurden nach PA1/lib/static KOPIERT
#   (NICHT auf build-Ordner zeigen - die werden vor der Abgabe geloescht!)
# ------------------------------------------------------------------
#INCLUDEPATH += $$PWD/lib/static
#LIBS        += -L$$PWD/lib/static -lBigNumber

# ------------------------------------------------------------------
# Aufgabe 6: DYNAMISCHE Bibliothek (statt der statischen)
#   libSharedBigNumber.a + SharedBigNumber.dll + bignumber.h + bignumber_global.h
#   wurden nach PA1/lib/shared KOPIERT
#   Zum Ausfuehren muss SharedBigNumber.dll neben der PA1.exe liegen!
# ------------------------------------------------------------------
INCLUDEPATH += $$PWD/lib/shared
LIBS        += -L$$PWD/lib/shared -lSharedBigNumber
