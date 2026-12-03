QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    mainwindow.h

FORMS += \
    mainwindow.ui

#INCLUDEPATH += $$PWD/libs/static          # wo die .h liegt
#LIBS += -L$$PWD/libs/static -lFractionB   # -L = Ordner, -l = Name ohne "lib" und ".a"

INCLUDEPATH += $$PWD/libs/shared          # wo die .h liegt
LIBS += -L$$PWD/libs/shared -lSharedFraction   # -L = Ordner, -l = Name ohne "lib" und ".a"

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc
