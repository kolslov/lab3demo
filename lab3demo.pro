TEMPLATE = app
CONFIG += console
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
    main.c \
    sortmass.c

HEADERS += \
    sortmass.h

msvc {
    QMAKE_CFLAGS += /utf-8
}

mingw {
    QMAKE_CFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8
}