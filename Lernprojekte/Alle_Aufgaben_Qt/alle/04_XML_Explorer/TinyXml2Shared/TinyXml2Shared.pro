# ===== DYNAMISCHE Bibliothek (.dll) =====
# Neues Projekt -> Library -> C++ Library -> Typ "Shared Library" -> qmake
# Danach die generierten Dateien loeschen und tinyxml2.h/.cpp hineinkopieren.
QT -= gui core
TEMPLATE = lib            # lib OHNE staticlib -> dynamisch
TARGET = tinyxml2
CONFIG += c++17

# tinyxml2 hat das Export-Makro schon eingebaut (tinyxml2.h, ca. Zeile 54):
#   #ifdef TINYXML2_EXPORT  -> TINYXML2_LIB = __declspec(dllexport)
#   #elif TINYXML2_IMPORT   -> TINYXML2_LIB = __declspec(dllimport)
# und alle Klassen sind schon mit "class TINYXML2_LIB XMLDocument" markiert.
# -> beim Bauen der DLL muessen wir nur EXPORT definieren:
DEFINES += TINYXML2_EXPORT

SOURCES += tinyxml2.cpp
HEADERS += tinyxml2.h

# Ergebnis nach dem Bauen (build/.../debug/):
#   tinyxml2.dll      -> muss spaeter neben die .exe
#   libtinyxml2.a     -> Import-Bibliothek zum Linken
