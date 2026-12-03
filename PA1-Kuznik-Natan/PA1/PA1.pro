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

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../BigNumber/build/Desktop_Qt_6_11_2_MinGW_64_bit_Debug/release/ -lBigNumber
else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../BigNumber/build/Desktop_Qt_6_11_2_MinGW_64_bit_Debug/debug/ -lBigNumber
else:unix: LIBS += -L$$PWD/../../BigNumber/build/Desktop_Qt_6_11_2_MinGW_64_bit_Debug/ -lBigNumber

INCLUDEPATH += $$PWD/../../BigNumber/build/Desktop_Qt_6_11_2_MinGW_64_bit_Debug/debug
DEPENDPATH += $$PWD/../../BigNumber/build/Desktop_Qt_6_11_2_MinGW_64_bit_Debug/debug

win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$PWD/../../BigNumber/build/Desktop_Qt_6_11_2_MinGW_64_bit_Debug/release/libBigNumber.a
else:win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$PWD/../../BigNumber/build/Desktop_Qt_6_11_2_MinGW_64_bit_Debug/debug/libBigNumber.a
else:win32:!win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$PWD/../../BigNumber/build/Desktop_Qt_6_11_2_MinGW_64_bit_Debug/release/BigNumber.lib
else:win32:!win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$PWD/../../BigNumber/build/Desktop_Qt_6_11_2_MinGW_64_bit_Debug/debug/BigNumber.lib
else:unix: PRE_TARGETDEPS += $$PWD/../../BigNumber/build/Desktop_Qt_6_11_2_MinGW_64_bit_Debug/libBigNumber.a

win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../SharedBigNumbers/build/Desktop_Qt_6_11_2_MinGW_64_bit_Debug/release/ -lSharedBigNumbers
else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../SharedBigNumbers/build/Desktop_Qt_6_11_2_MinGW_64_bit_Debug/debug/ -lSharedBigNumbers
else:unix: LIBS += -L$$PWD/../../SharedBigNumbers/build/Desktop_Qt_6_11_2_MinGW_64_bit_Debug/ -lSharedBigNumbers

INCLUDEPATH += $$PWD/''
DEPENDPATH += $$PWD/''

DISTFILES += \
    alert.png \
    check.png
