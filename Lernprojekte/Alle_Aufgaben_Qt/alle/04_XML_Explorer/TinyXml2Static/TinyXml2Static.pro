# ===== STATISCHE Bibliothek (.a) =====
# Neues Projekt -> Library -> C++ Library -> Typ "Statically Linked Library" -> qmake
QT -= gui core
TEMPLATE = lib
CONFIG += staticlib       # <-- DAS macht sie statisch
TARGET = tinyxml2
CONFIG += c++17

# Kein EXPORT/IMPORT noetig -> TINYXML2_LIB bleibt leer
SOURCES += tinyxml2.cpp
HEADERS += tinyxml2.h

# Ergebnis nach dem Bauen (build/.../debug/):
#   libtinyxml2.a     -> wird in die .exe hineinkopiert
