# Aufgabe 6: DYNAMISCHE Bibliothek (.dll)
QT -= gui

TEMPLATE = lib                    # KEIN staticlib -> dynamisch
DEFINES += BIGNUMBER_LIBRARY      # -> BIGNUMBER_EXPORT = Q_DECL_EXPORT
CONFIG += c++17

SOURCES += bignumber.cpp
HEADERS += bignumber_global.h bignumber.h
