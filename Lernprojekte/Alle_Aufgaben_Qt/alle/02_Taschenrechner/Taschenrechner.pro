QT += core gui widgets
CONFIG += c++17

SOURCES += main.cpp mainwindow.cpp
HEADERS += mainwindow.h
# exprtk.hpp liegt im Projektordner, wird nur per #include benutzt (Header-only)
FORMS   += mainwindow.ui

# exprtk ist RIESIG -> die .o-Datei hat zu viele "Sections" -> Spezial-Flag noetig
# MinGW (dein Qt Creator Kit "MinGW 64-bit"):
win32-g++: QMAKE_CXXFLAGS += -m64 -Wa,-mbig-obj
# Visual Studio / MSVC:
win32-msvc*: QMAKE_CXXFLAGS += -bigobj
