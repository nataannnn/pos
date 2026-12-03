# Aufgabe 2: STATISCHE Bibliothek
QT -= gui

TEMPLATE = lib
CONFIG += staticlib      # <-- DAS ist der Unterschied zur dynamischen Bibliothek!
CONFIG += c++17

SOURCES += bignumber.cpp
HEADERS += bignumber.h
