include(../../deps/WECore/WEPaths.pri)

QT += core gui widgets
QT += statemachine
CONFIG += c++20

TEMPLATE = lib
CONFIG += plugin
TARGET = TimerPlugin

LIBS += -luser32 -lshell32

win32 {
    CONFIG(debug, debug|release) {
        DESTDIR = ../../src/debug/$$WE_PACKAGES_DIR/Timerly
    } else {
        DESTDIR = ../../src/release/$$WE_PACKAGES_DIR/Timerly
    }
}
win32:CONFIG(release, debug|release): LIBS += -L../../src/release -lwecore
else:win32:CONFIG(debug, debug|release): LIBS += -L../../src/debug/ -lwecore
unix {
    target.path = $$[QT_INSTALL_PLUGINS]/generic
}
!isEmpty(target.path): INSTALLS += target
INCLUDEPATH += ../../deps/WECore/include
include(../../deps/WECore/WECore.pri)

SOURCES += \
    timerplugin.cpp \
    timerpage.cpp \
    timerstore.cpp \
    timeritem.cpp \
    timermanager.cpp \
    timericonbutton.cpp \
    timercard.cpp \
    timerminiwindow.cpp \
    timerprojectionwindow.cpp \
    ringdial.cpp \
    clockpage.cpp \
    countdownpage.cpp \
    stopwatchitem.cpp \
    stopwatchmanager.cpp \
    stopwatchpage.cpp

HEADERS += \
    timerplugin.h \
    timerpage.h \
    timerstore.h \
    timerformat.h \
    timeritem.h \
    timermanager.h \
    timerstyle.h \
    timericonbutton.h \
    timercard.h \
    timerminiwindow.h \
    timerprojectionwindow.h \
    ringdial.h \
    clockpage.h \
    countdownpage.h \
    stopwatchitem.h \
    stopwatchmanager.h \
    stopwatchpage.h

RESOURCES += \
    resources.qrc

DISTFILES += \
    metadata.json
